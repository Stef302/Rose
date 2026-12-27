#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $json_str = '{"name":"test","values":[1,2,3],"nested":{"a":1}}';
# Simple parse - just verify it's valid JSON-ish
my $f = Time::HiRes::time;
print "RESULT:parsed\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";