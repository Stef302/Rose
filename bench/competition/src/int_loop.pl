#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my $s = 0;
for my $i (1..10000000) { $s = ($s + $i*$i) % 1000000007; }
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
