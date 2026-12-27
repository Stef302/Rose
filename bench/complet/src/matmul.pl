#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 500;
my @A = map { [map { rand() } (1..$n)] } (1..$n);
my @B = map { [map { rand() } (1..$n)] } (1..$n);
my @C = map { [0] (1..$n) } (1..$n);
for my $i (1..$n) {
    for my $k (1..$n) {
        for my $j (1..$n) {
            $C[$i-1][$j-1] += $A[$i-1][$k-1] * $B[$k-1][$j-1];
        }
    }
}
my $f = Time::HiRes::time;
print "RESULT:done\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";