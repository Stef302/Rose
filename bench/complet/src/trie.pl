#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my @words = ("hello", "world", "algorithm", "sort", "benchmark", "julia", "languages", "testing", "example", "data");
my %trie;
for my $word (@words) {
    my $node = \%trie;
    for my $c (split //, $word) {
        unless (exists $node->{$c}) { $node->{$c} = {}; }
        $node = $node->{$c};
    }
    $node->{'#'} = true;
}
my $f = Time::HiRes::time;
print "RESULT:trie_built\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";