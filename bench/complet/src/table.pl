#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my %t = ();
for my $i (1 .. 10000) { $t{$i} = $i * $i; }
my $f = Time::HiRes::time;
print "RESULT:keys:" . scalar(keys %t) . "\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";