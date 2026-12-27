#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 10000;
my $s = "";
for my $i (1 .. $n) { $s .= $i; }
my $f = Time::HiRes::time;
print "RESULT:" . length($s) . "\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";