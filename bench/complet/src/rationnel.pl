#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 1000;
my $s = 0;
for my $i (1 .. $n) { $s += 1; }  # simplified rational sum
my $f = Time::HiRes::time;
print "RESULT:$s\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";