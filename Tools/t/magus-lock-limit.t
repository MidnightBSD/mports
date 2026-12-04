use strict;
use warnings;
use FindBin;
use lib "$FindBin::Bin/../lib";
use Test::More;

BEGIN { %Magus::Config = (DBName => 'test', DBHost => 'localhost') }
use Magus::Lock;

{
  package LockTestMachine;
  sub id { 42 }
  package LockTestDB;
  sub do {
    my ($self, $sql, undef, @args) = @_;
    push @{$self->{calls}}, [lock => @args];
    die "lock failed\n" if $self->{fail_lock};
    return 1;
  }
  sub selectrow_array {
    my ($self, $sql, undef, @args) = @_;
    if ($sql =~ /COUNT/) {
      push @{$self->{calls}}, [count => @args];
      die "count failed\n" if $self->{fail_count};
      return $self->{count};
    }
    push @{$self->{calls}}, [unlock => @args];
    return $self->{unlock} // 1;
  }
}

my $db = bless {count => 3, calls => []}, 'LockTestDB';
local $Magus::Machine = bless {}, 'LockTestMachine';
my $claims = 0;
{
  no warnings 'redefine';
  local *Magus::Lock::db_Main = sub { $db };
  local *Magus::Lock::_get_ready_lock = sub { ++$claims; return 'claimed' };

  is(Magus::Lock->get_ready_lock('run', 4), 'claimed', 'claims below the limit');
  is_deeply([map { $_->[0] } @{$db->{calls}}], [qw(lock count unlock)],
    'serializes count and claim by machine');
  is($db->{calls}[0][2], 42, 'uses machine id for advisory lock');

  $db->{count} = 4;
  $db->{calls} = [];
  ok(!defined Magus::Lock->get_ready_lock('run', 4), 'does not claim at limit');
  is($claims, 1, 'does not request a port at limit');
  is($db->{calls}[-1][0], 'unlock', 'releases advisory lock at limit');

  $db->{fail_count} = 1;
  $db->{calls} = [];
  eval { Magus::Lock->get_ready_lock('run', 4) };
  like($@, qr/count failed/, 'propagates database failure');
  is($db->{calls}[-1][0], 'unlock', 'releases advisory lock after failure');
  delete $db->{fail_count};
  $db->{unlock} = 'f';
  eval { Magus::Lock->get_ready_lock('run', 4) };
  like($@, qr/Failed to release/, 'rejects a false PostgreSQL unlock result');
  eval { Magus::Lock->get_ready_lock('run', 0) };
  like($@, qr/positive integer/, 'rejects invalid limits');
}

done_testing();
