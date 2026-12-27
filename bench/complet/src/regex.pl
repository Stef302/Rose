#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $text = "hello world hello julia";
my $f = Time::HiRes::time;
my $count = () = $text =~ /hello/g;
print "RESULT:$count\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";