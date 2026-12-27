#!/usr/bin/perl
use strict;
use warnings;
use Time::HiRes qw(time);
my $t0 = time();
my $M = 1000000007; my @a; my $x = 12345;
for (1..100000) { $x = ($x * 1103515245 + 12345) & 0x7fffffff; push @a, $x % $M; }
@a = sort { $a <=> $b } @a;
my $s = 0; for my $i (0..$#a) { $s = ($s + $a[$i]*($i+1)) % $M; }
print "RESULT:$s
";
my $ns = int((time() - $t0) * 1000000000);
print "INTERNAL_NS:$ns\n";
