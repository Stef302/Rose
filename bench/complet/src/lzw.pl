#!/usr/bin/perl
use Time::HiRes;
my $d = Time::HiRes::time;
my $data = "TOBEORNOTTOBEORTOBEORNOT";
my %dict;
for my $i (0..255) { $dict{chr($i)} = $i; }
my $w = substr($data, 0, 1);
my $k = 256;
my @result;
for my $i (1 .. length($data) - 1) {
    my $c = substr($data, $i, 1);
    my $wc = $w . $c;
    if (exists $dict{$wc}) { $w = $wc; }
    else {
        push @result, $dict{$w};
        $dict{$wc} = $k++;
        $w = $c;
    }
}
if (length($w) > 0) { push @result, $dict{$w}; }
my $f = Time::HiRes::time;
print "RESULT:compressed\n";
print "INTERNAL_NS:" . int(($f - $d) * 1000000) . "\n";