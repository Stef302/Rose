#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 100000;
my @arr = (0 .. $n - 1);
my $target = int($n / 2);
my $f = Time::HiRes::time;
my $result = -1;
my ($lo, $hi) = (0, $n - 1);
while ($lo <= $hi) {
    my $mid = int(($lo + $hi) / 2);
    if ($arr[$mid] == $target) { $result = $mid; last; }
    elsif ($arr[$mid] < $target) { $lo = $mid + 1; }
    else { $hi = $mid - 1; }
}
$f = Time::HiRes::time;
print "RESULT:$result\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";