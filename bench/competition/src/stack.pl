#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my $M = 1000000007; my @st = (1..1000000); my $s = 0;
while (@st) { $s = ($s + pop @st) % $M; }
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
