#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 5000;
my $s = 0;
for my $i (1 .. $n) {
    for my $j ($i .. $n) { $s++; }
}
my $f = Time::HiRes::time;
print "RESULT:$s\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";