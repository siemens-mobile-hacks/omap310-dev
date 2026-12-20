package Sie::Utils;

use warnings;
use strict;
use File::Basename;
use base 'Exporter';
use List::Util qw(min max);
use POSIX qw(ceil);

our @EXPORT = qw|getDataDir parseAnyInt getSortedKeys printTable|;

sub getDataDir {
	return dirname(__FILE__).'/../../../data';
}

sub parseAnyInt {
	if ($_[0] =~ /^0b[01]+$/i) {
		return eval(lc($_[0]));
	} elsif ($_[0] =~ /^0x[A-F0-9]+$/i) {
		return hex($_[0]);
	}
	return int($_[0]);
}

sub getSortedKeys {
	my ($hash, $key) = @_;
	if (defined $key) {
		return sort { $hash->{$a}->{$key} <=> $hash->{$b}->{$key} || $a cmp $b } keys %$hash;
	} else {
		return sort { $hash->{$a} <=> $hash->{$b} || $a cmp $b } keys %$hash;
	}
}

sub countSymbols {
	my ($str) = @_;
	$str = "$str";
	$str =~ s/\t/..../g;
	return length($str);
}

sub printTable {
	my ($table, $before, $after) = @_;

	my $out = '';

	my $max_col_width = {};

	for my $row (@$table) {
		if (ref($row) eq 'ARRAY') {
			for (my $col_n = 0; $col_n < scalar(@$row); $col_n++) {
				my $col = $row->[$col_n];
				$col = ($before || "").$col if $col_n == 0;
				$col = $col.($after || "") if $col_n == scalar(@$row) - 1;
				$max_col_width->{$col_n} = max($max_col_width->{$col_n} || 0, countSymbols($col));
				$row->[$col_n] = $col;
			}
		}
	}

	my $tab_size = 4;

	for my $row (@$table) {
		my $col_n = 0;
		if (ref($row) eq 'ARRAY') {
			for my $col (@$row) {
				my $max_width = ceil(($max_col_width->{$col_n} + 1) / $tab_size);
				my $cur_width = ceil(countSymbols($col) / $tab_size);

				my $need_tabs = ($max_width - $cur_width);
				$need_tabs++ if (countSymbols($col) % $tab_size != 0);

				$out .= $col.("\t" x $need_tabs);

				$col_n++;
			}
		} else {
			$out .= $row;
		}
		$out .= "\n";
	}

	$out =~ s/[ \t]+$//gm;

	return $out;
}

1;
