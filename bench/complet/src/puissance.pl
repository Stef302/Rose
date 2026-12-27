#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my ($base, $exp, $result) = (2, 30, 1);
for my $i (1 .. $exp) { $result *= $base; }
my $f = Time::HiRes::time;
print "RESULT:$result\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";