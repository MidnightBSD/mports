package Magus::Lock;
#
# Copyright (c) 2007,2008 Chris Reinhardt. All rights reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are
# met:
#
# 1. Redistributions of source code must retain the above copyright notice
#    this list of conditions and the following disclaimer.
#
# 2. Redistributions in binary form must reproduce the above copyright
#    notice, this list of conditions and the following disclaimer in the
#    documentation and/or other materials provided with the distribution.
#
# THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
# INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY
# AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
# COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
# INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
# NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
# DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
# THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
# THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#

# 
# MAINTAINER=   ctriv@MidnightBSD.org
#


use base qw(Magus::DBI);
use strict;
use warnings;
use Magus::Phase ();

__PACKAGE__->table('locks');
__PACKAGE__->columns(Essential => qw(id port phase machine));
__PACKAGE__->sequence('locks_id_seq');

__PACKAGE__->has_a(machine => "Magus::Machine");
__PACKAGE__->has_a(port    => "Magus::Port");

__PACKAGE__->set_sql(by_run => <<'END_OF_SQL');
SELECT locks.* FROM locks,ports WHERE port=ports.id AND ports.run=?
END_OF_SQL

__PACKAGE__->set_sql(by_run_and_phase => <<'END_OF_SQL');
SELECT locks.* FROM locks,ports WHERE port=ports.id AND ports.run=? AND locks.phase=?
END_OF_SQL

sub get_ready_lock {
  my ($class, $run, $limit) = @_;

  die "Lock limit must be a positive integer\n"
    unless defined($limit) && $limit =~ /\A[1-9][0-9]*\z/;

  # Serialize the count and claim for this machine across builder processes.
  # Session locks do not leave the transaction aborted when _get_lock retries
  # a duplicate port claim. PostgreSQL releases them if the connection dies.
  my $dbh = $class->db_Main;
  my $machine_id = $Magus::Machine->id;
  $dbh->do('SELECT pg_advisory_lock(?, ?)', undef, 1296123731, $machine_id);
  my ($lock, $error);
  eval {
    my ($count) = $dbh->selectrow_array(
      'SELECT COUNT(*) FROM locks WHERE machine = ?', undef, $machine_id,
    );
    $lock = $class->_get_ready_lock($run) if $count < $limit;
    1;
  } or $error = $@ || "Unknown error while claiming a lock\n";
  my $released = eval {
    my ($ok) = $dbh->selectrow_array(
      'SELECT pg_advisory_unlock(?, ?)', undef, 1296123731, $machine_id,
    );
    die "Failed to release machine lock\n"
      unless defined($ok) && ($ok eq '1' || $ok eq 't');
    1;
  };
  my $release_error = $@ unless $released;
  die $error if defined $error;
  die $release_error unless $released;
  return $lock;
}

sub _get_ready_lock {
  my ($class, $run) = @_;

  my @phases = $class->_worker_phases;

  my $lock;
  
  while (!defined $lock) {
    my ($port, $phase);

    foreach my $candidate_phase (@phases) {
      $port = Magus::Port->get_ready_port($run, $candidate_phase);
      if ($port) {
        $phase = $candidate_phase;
        last;
      }
    }
   
    if (!$port) { # we ran thru all the ports...
      return;
    }
    
    $lock = $class->_get_lock($port, $phase);
  }
  
  return $lock;
}


sub _get_lock {
  my ($class, $port, $phase) = @_;
  my $lock;
  $phase ||= 'build';
  
  eval {
    $lock = $class->insert({
      port    => $port,
      phase   => $phase,
      machine => $Magus::Machine,
    });
  };
  
  if ($@) {
    if ($@ =~ m/duplicate/i) {
      return;
    } else {
      die $@;
    }
  }
  
  return $lock;
}

sub _worker_phases {
  my ($class) = @_;

  my $configured = $Magus::Config{WorkerPhases};
  my @phases;

  if (ref($configured) eq 'ARRAY') {
    @phases = @$configured;
  } elsif (defined $configured && length $configured) {
    @phases = split(/\s*,\s*|\s+/, $configured);
  } else {
    @phases = Magus::Phase->default_worker_order;
  }

  @phases = grep { Magus::Phase->is_valid($_) } @phases;
  return @phases ? @phases : qw(build);
}

#
# depreacted method
#
use Carp qw(cluck);
sub arch {
  my ($self) = @_;
  cluck("Use of deprecated method: " . ref $self . "->arch. Use ->machine->arch instead.");
  return $self->machine->arch;
}

1;
__END__
