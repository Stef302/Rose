#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my @l = ();
for my $i (1 .. 100000) { push @l, $i; }
my $f = Time::HiRes::time;
print "RESULT:" . scalar(@l) . "\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";