#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 10000;
my @s = ();
for my $i (1 .. $n) { push @s, $i; }
for my $i (1 .. $n) { pop @s; }
my $f = Time::HiRes::time;
print "RESULT:done\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";