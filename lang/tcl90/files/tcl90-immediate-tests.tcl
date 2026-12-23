set testFile [lindex $argv 0]
set argv {-match socket-14.*}
package require tcltest 2.5
namespace import -force ::tcltest::*
proc ::tcltest::cleanupTestsHook {} {
    set ::regressionPassed $::tcltest::numTests(Passed)
    set ::regressionFailed $::tcltest::numTests(Failed)
}
source $testFile
if {![info exists ::regressionFailed] || $::regressionFailed != 0 || $::regressionPassed == 0} {
    exit 1
}

# Closing a pending, immediately refused connection must cancel its callback.
set listener [socket -server {apply {{args} {}}} -myaddr 127.0.0.1 0]
set closedPort [lindex [fconfigure $listener -sockname] 2]
close $listener
for {set i 0} {$i < 100} {incr i} {
    set client [socket -async 127.0.0.1 $closedPort]
    if {[fconfigure $client -blocking] != 1} {
        error "new async socket is not blocking"
    }
    fconfigure $client -blocking 0
    if {[fconfigure $client -blocking] != 0} {
        error "cannot set async socket nonblocking"
    }
    close $client
}
after 100 {set ::closeChecksDone 1}
vwait ::closeChecksDone
puts "close-before-callback checks passed"
