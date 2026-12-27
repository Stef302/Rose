#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 10000;
my @q = ();
for my $i (1 .. $n) { push @q, $i; }
for my $i (1 .. $n) { shift @q; }
my $f = Time::HiRes::time;
print "RESULT:done\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";