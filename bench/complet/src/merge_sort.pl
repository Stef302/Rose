#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my @arr = map { int(rand(100000)) } (1..10000);
my $f = Time::HiRes::time;
@arr = merge_sort(\@arr);
$f = Time::HiRes::time;
print "RESULT:sorted\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";
sub merge_sort {
    my ($arr) = @_;
    return $arr if @$arr <= 1;
    my $mid = int(@$arr / 2);
    my @left = merge_sort([@$arr[0..$mid-1]]]);
    my @right = merge_sort([@$arr[$mid..$#$arr]]);
    return merge(\@left, \@right);
}
sub merge {
    my ($left, $right) = @_;
    my @result;
    my ($i, $j) = (0, 0);
    while ($i < @$left && $j < @$right) {
        if ($left->[$i] <= $right->[$j]) { push @result, $left->[$i++]; }
        else { push @result, $right->[$j++]; }
    }
    push @result, @$left[$i..$#$left];
    push @result, @$right[$j..$#$right];
    return @result;
}