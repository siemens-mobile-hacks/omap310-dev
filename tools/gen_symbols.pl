#!/usr/bin/env perl
use warnings;
use strict;
use File::Basename;
use lib dirname(__FILE__).'/lib';
use JSON::PP;
use Sie::CpuMetadata;

my %C_TYPES = (1 => "unsigned char", 2 => "unsigned short", 4 => "unsigned int");

my $out_dir = $ARGV[0] or die "usage: $0 OUT_DIR\n";

my $index = [];
for my $cpu (@{Sie::CpuMetadata::getCpus()}) {
	my $cpu_meta = Sie::CpuMetadata->new($cpu);
	my $name = uc($cpu);
	my $symbols = getSymbols($cpu_meta);

	my $idc = "#include <idc.idc>\nstatic main() {\n";
	my $txt = "";
	for my $addr (sort { $a <=> $b } keys %$symbols) {
		my $symbol = $symbols->{$addr};
		$idc .= sprintf("\tMakeName(0x%08X, \"%s\"); SetType(0x%08X, \"volatile %s\");\n", $addr, $symbol->{name}, $addr, $symbol->{type});
		$txt .= sprintf("D\t%08X\t%s\t%s\n", $addr, $symbol->{name}, $symbol->{type});
	}
	$idc .= "}\n";

	writeFile("$out_dir/cpu-$name.idc", $idc);
	writeFile("$out_dir/cpu-$name.txt", $txt);
	push @$index, { name => $name, cpu => $cpu, ida => "cpu-$name.idc", ghidra => "cpu-$name.txt" };
}
writeFile("$out_dir/index.json", JSON::PP->new->canonical->encode($index));

sub getSymbols {
	my ($cpu_meta) = @_;

	my %module_names;
	my %reg_names;
	my %widths;
	for my $module (values %{$cpu_meta->{modules}}) {
		for my $reg (values %{$module->{regs}}) {
			my $count = $reg->{step} ? ($reg->{end} - $reg->{start}) / $reg->{step} + 1 : 1;
			for my $i (0..$count - 1) {
				my $addr = $module->{base} + $reg->{start} + $i * $reg->{step};
				$module_names{$addr} = $module->{name};
				push @{$reg_names{$addr}}, $reg->{name}.($reg->{step} ? $i : "");
				$widths{$addr} = $reg->{width} if !$widths{$addr} || $reg->{width} > $widths{$addr};
			}
		}
	}

	my %symbols;
	for my $addr (keys %reg_names) {
		$symbols{$addr} = {
			name	=> $module_names{$addr}."_".join("_", sort @{$reg_names{$addr}}),
			type	=> $C_TYPES{$widths{$addr}},
		};
	}
	return \%symbols;
}

sub writeFile {
	my ($file, $data) = @_;
	open(my $fp, ">", $file) or die "open($file): $!";
	print $fp $data;
	close $fp;
}
