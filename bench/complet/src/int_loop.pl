#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $s = 0;
my $n = 1_000_000;
for my $i (1 .. $n) {
    $s += $i;
}
my $f = Time::HiRes::time;
my $result = $s;
print "RESULT:$result\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";