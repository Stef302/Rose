#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $n = 8;
my @board = (-1) x $n;
my $found = 0;
sub is_safe {
    my ($row, $col) = @_;
    for my $r (0 .. $row - 1) {
        my $c = $board[$r];
        return 0 if $c == $col || abs($c - $col) == $row - $r;
    }
    return 1;
}
sub solve {
    my $row = shift;
    return 1 if $row >= $n;
    for my $col (0 .. $n - 1) {
        if (is_safe($row, $col)) {
            $board[$row] = $col;
            if (solve($row + 1)) { $found = 1; return 1; }
            $board[$row] = -1;
        }
    }
    return 0;
}
my $f = Time::HiRes::time;
solve(0);
print "RESULT:" . ($found ? 1 : 0) . "\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";