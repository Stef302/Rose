#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my ($a, $b, $s) = (0, 1, 0);
for my $i (1..10000000) { $s = ($s + $a) % 1000000007; my $t = ($a + $b) % 1000000007; $a = $b; $b = $t; }
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
