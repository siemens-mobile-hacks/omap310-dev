#!/usr/bin/env perl
use warnings;
use strict;
use File::Basename;
use lib dirname(__FILE__).'/lib';
use Sie::CpuMetadata;
use Sie::Utils;

my $private = "// IWYU pragma: private, include <omap.h>";
my $gen_dir = dirname(__FILE__).'/../include/gen';

my $cpu_str = "#pragma once\n$private\n\n";

for my $cpu (@{Sie::CpuMetadata::getCpus()}) {
	my $cpu_meta = Sie::CpuMetadata->new($cpu);

	my $str = "#pragma once\n$private\n";
	$str .= "#include <omap.h>\n\n";

	$str .= "// IRQ numbers\n";
	$str .= getIrqsHeader($cpu_meta);
	$str .= "\n";

	my $emitted_multi = {};
	for my $id (@{$cpu_meta->getModuleNames()}) {
		my $module = $cpu_meta->{modules}->{$id};
		if ($module->{multi}) {
			next if $emitted_multi->{$module->{base_name}}++;
		}
		$str .= genModuleHeader($cpu_meta, $module);
	}
	$str =~ s/\s+\z/\n/;

	my %defined;
	for my $macro ($str =~ /^#define\t+(\w+)/mg) {
		die "Duplicate macro $macro in $cpu" if $defined{$macro}++;
	}

	my $file = "$gen_dir/${cpu}_regs.h";
	open(F, ">$file") or die "open($file): $!";
	print F $str;
	close F;

	$cpu_str .= "#ifdef ".uc($cpu)."\n";
	$cpu_str .= "#include \"".$cpu."_regs.h\" // IWYU pragma: export\n";
	$cpu_str .= "#endif\n\n";
}

$cpu_str =~ s/\s+\z/\n/;
open(F, ">$gen_dir/cpu.h") or die "open($gen_dir/cpu.h): $!";
print F $cpu_str;
close F;

sub getIrqsHeader {
	my ($cpu_meta) = @_;

	my @irqs;
	for my $module (values %{$cpu_meta->{modules}}) {
		for my $irq_name (keys %{$module->{irqs}}) {
			my $irq = $module->{irqs}->{$irq_name};
			push @irqs, {
				name	=> $module->{name}.($irq_name ? "_".$irq_name : "")."_IRQ",
				level	=> $irq->{level},
				line	=> $irq->{line},
			};
		}
	}

	my @header;
	for my $irq (sort { $a->{level} <=> $b->{level} || $a->{line} <=> $b->{line} || $a->{name} cmp $b->{name} } @irqs) {
		push @header, ["#define", $irq->{name}, "IRQ_L".$irq->{level}."(".$irq->{line}.")"];
	}
	return printTable(\@header);
}

sub genModuleHeader {
	my ($cpu_meta, $module) = @_;

	my @header;

	my $name = $module->{name};
	my $prefix = $name."_";

	if ($module->{multi}) {
		$prefix = $module->{base_name}."_";
		for my $neighbor_id (@{$cpu_meta->getModuleNames()}) {
			my $neighbor = $cpu_meta->{modules}->{$neighbor_id};
			next if $neighbor->{base_name} ne $module->{base_name};
			push @header, ["#define", $neighbor->{name}."_BASE", sprintf("0x%08X", $neighbor->{base})];
			push @header, ["#define", $neighbor->{name}, sprintf("0x%08X", $neighbor->{base})];
			push @header, [];
		}
	} else {
		push @header, ["#define", $name."_BASE", sprintf("0x%08X", $module->{base})];
		push @header, [];
	}

	for my $reg_name (getSortedKeys($module->{regs}, 'start')) {
		my $reg = $module->{regs}->{$reg_name};
		my $mmio = "MMIO".($reg->{width} * 8);

		push @header, "/* ".$reg->{descr}." */" if $reg->{descr};

		if ($reg->{start} != $reg->{end}) {
			if ($module->{multi}) {
				push @header, ["#define", $prefix.$reg_name."(base, n)", sprintf("%s((base) + 0x%02X + ((n) * 0x%X))", $mmio, $reg->{start}, $reg->{step})];
			} else {
				push @header, ["#define", $prefix.$reg_name."(n)", sprintf("%s(%s_BASE + 0x%02X + ((n) * 0x%X))", $mmio, $name, $reg->{start}, $reg->{step})];
			}
		} else {
			if ($module->{multi}) {
				push @header, ["#define", $prefix.$reg_name."(base)", sprintf("%s((base) + 0x%02X)", $mmio, $reg->{start})];
			} else {
				push @header, ["#define", $prefix.$reg_name, sprintf("%s(%s_BASE + 0x%02X)", $mmio, $name, $reg->{start})];
			}
		}

		for my $field_name (getSortedKeys($reg->{fields}, 'start')) {
			my $field = $reg->{fields}->{$field_name};

			my $field_macro = $reg_name."_".$field_name;
			my $descr = $field->{descr} ? "// ".$field->{descr} : "";

			if ($field->{size} > 1) {
				push @header, ["#define", $prefix.$field_macro, "GENMASK(".($field->{start} + $field->{size} - 1).", ".$field->{start}.")", $descr];
				push @header, ["#define", $prefix.$field_macro."_SHIFT", $field->{start}];
			} else {
				push @header, ["#define", $prefix.$field_macro, "BIT(".$field->{start}.")", $descr];
			}

			for my $val_name (getSortedKeys($field->{values})) {
				push @header, ["#define", $prefix.$field_macro."_".$val_name, sprintf("0x%X", $field->{values}->{$val_name} << $field->{start})];
			}
		}
		push @header, [];
	}

	my $title = $module->{multi} ? $module->{base_name} : $name;
	my $module_descr = "// $title\n";
	$module_descr .= "// ".$module->{descr}."\n" if $module->{descr};

	pop @header while @header && ref($header[-1]) eq 'ARRAY' && !@{$header[-1]};
	return $module_descr.printTable(\@header)."\n";
}
