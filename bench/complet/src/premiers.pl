#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 100000;
my @sieve = (0) x ($n + 1);
for my $i (2 .. $n) { $sieve[$i] = 1; }
$sieve[1] = 0;
for my $i (2 .. int(sqrt($n))) {
    if ($sieve[$i]) {
        for my $j (grep { $_ % $i == 0 } ($i*2 .. $n)) { $sieve[$j] = 0; }
    }
}
my $count = grep { $sieve[$_] } (2 .. $n);
my $f = Time::HiRes::time;
print "RESULT:$count\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";