#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my @words = ("hello", "world", "algorithm", "sort", "benchmark", "julia", "languages", "testing", "example", "data");
my $f = Time::HiRes::time;
my @sorted = sort @words;
$f = Time::HiRes::time;
print "RESULT:" . scalar(@sorted) . "\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";