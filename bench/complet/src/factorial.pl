#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 20000;
my $f = 1;
for my $i (2 .. $n) { $f *= $i; }
my $f2 = Time::HiRes::time;
print "RESULT:$f\n";
print "INTERNAL_NS:" . int(($f2 - $d) * 1000000) . "\n";