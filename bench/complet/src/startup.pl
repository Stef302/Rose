#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $f = Time::HiRes::time;
print "RESULT:0\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";