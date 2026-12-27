#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 35;
my $result = 1;
for my $i (1 .. $n) {
    if ($i <= 2) { $result = 1; }
    else { $result = $result + $result; }  # simplified fib
}
my $f = Time::HiRes::time;
print "RESULT:$result\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";