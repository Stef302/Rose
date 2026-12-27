#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my $M = 1000000007; my $n = 120; my @B;
for my $i (0..$n-1) { for my $j (0..$n-1) { $B[$i][$j] = ($i*$j) % 89; } }
my $s = 0;
for my $i (0..$n-1) { for my $j (0..$n-1) {
  my $v = 0; for my $k (0..$n-1) { $v += (($i+$k) % 97) * $B[$k][$j]; }
  $s = ($s + $v) % $M; } }
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
