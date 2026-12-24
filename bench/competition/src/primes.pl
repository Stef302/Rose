#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my $s = 0;
for my $i (2..1000000) { my $p = 1; my $d = 2;
  while ($d*$d <= $i) { if ($i % $d == 0) { $p = 0; last; } $d++; }
  $s += $p; }
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
