#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my $n = 12; my (@c, @d1, @d2); my $s = 0;
sub rec { my ($r) = @_;
  if ($r == $n) { $s++; return; }
  for my $i (0..$n-1) {
    if (!$c[$i] && !$d1[$r+$i] && !$d2[$r-$i+$n-1]) {
      $c[$i]=$d1[$r+$i]=$d2[$r-$i+$n-1]=1; rec($r+1);
      $c[$i]=$d1[$r+$i]=$d2[$r-$i+$n-1]=0;
    } } }
rec(0);
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
