#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my %memo = (1 => 1);
my $max_len = 0;
my $max_num = 0;
for my $i (1 .. 100000) {
    my $len = collatz_len($i, \%memo);
    if ($len > $max_len) { $max_len = $len; $max_num = $i; }
}
my $f = Time::HiRes::time;
print "RESULT:$max_num\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";
sub collatz_len {
    my ($n, $memo) = @_;
    return $memo->{$n} if exists $memo->{$n};
    my $len = 1 + ($n % 2 == 0 ? collatz_len(int($n / 2), $memo) : collatz_len(3 * $n + 1, $memo));
    $memo->{$n} = $len;
    return $len;
}