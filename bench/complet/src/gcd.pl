#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my ($a, $b) = (1989, 867);
while ($b) { ($a, $b) = ($b, $a % $b); }
my $f = Time::HiRes::time;
print "RESULT:$a\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";