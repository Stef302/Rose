#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 40000;
my $a = 0; my $b = 1;
for my $i (1 .. $n) { ($a, $b) = ($b, $a + $b); }
my $f = Time::HiRes::time;
print "RESULT:$a\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";