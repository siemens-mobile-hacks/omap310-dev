package Sie::CpuMetadata;

use warnings;
use strict;
use File::Basename;
use Storable qw(dclone);
use List::Util qw(max);
use Sie::Utils;

sub new {
	my ($class, $cpu) = @_;

	my $self = bless {
		modules => {},
		available_modules => [],
	} => $class;

	$self->loadCPU($cpu);

	return $self;
}

sub getCpus {
	my $path = getDataDir();
	opendir my $fp, $path or die "opendir($path): $!";
	my @files = readdir $fp;
	closedir $fp;

	my $cpus = [];
	for my $file (sort @files) {
		next if !-f $path."/".$file;
		next if $file !~ /^omap.*?\.cfg$/i;
		$file =~ s/\.cfg$//gi;
		push @$cpus, $file;
	}
	return $cpus;
}

sub getModuleNames {
	my ($self) = @_;
	return [sort { $self->{modules}->{$a}->{base} <=> $self->{modules}->{$b}->{base} } keys %{$self->{modules}}];
}

sub loadCPU {
	my ($self, $cpu) = @_;

	my $file = getDataDir().'/'.$cpu.'.cfg';

	open my $fp, "<$file" or die("open($file): $!");
	while (my $line = <$fp>) {
		next if $line =~ /^\s*(\/\/|#)/;

		$line =~ s/[\t]+/\t/g;
		$line =~ s/^\s+|\s+$//g;

		next if !length($line);

		my ($name, $addr, $definition, $irqs) = split("\t", $line);
		die "Invalid module: '$line'" if !defined($definition) || $name !~ /^[A-Z][A-Za-z0-9_]*$/;

		my $irq_map = {};
		for my $irq (split(/\s*,\s*/, $irqs // "")) {
			next if $irq eq "-";
			die "Invalid IRQ: '$line'" if $irq !~ /^(?:([A-Z][A-Z0-9_]*)=)?L([12]):(\d+)$/ || $3 > 31;
			my $irq_name = $1 // "";
			die "Duplicate IRQ name: '$line'" if exists $irq_map->{$irq_name};
			$irq_map->{$irq_name} = { level => int($2), line => int($3) };
		}

		push @{$self->{available_modules}}, {
			name		=> $name,
			base		=> parseAnyInt($addr),
			definition	=> $definition,
			irqs		=> $irq_map,
		};
	}
	close $fp;

	$self->loadModules();
}

sub loadModules {
	my ($self) = @_;

	my $path = getDataDir().'/modules';
	opendir my $fp, $path or die "opendir($path): $!";
	my @files = readdir $fp;
	closedir $fp;

	my $definitions = {};
	for my $file (sort @files) {
		next if !-f "$path/$file" || $file !~ /\.cfg$/;

		my $module = $self->parseModule("$path/$file");
		die "Module $file has no .name" if !$module->{name};
		die "Module $module->{name} already defined" if exists $definitions->{$module->{name}};
		$definitions->{$module->{name}} = $module;
	}

	for my $def (@{$self->{available_modules}}) {
		die "Duplicate module: $def->{name}" if exists $self->{modules}->{$def->{name}};

		my $module;
		if ($def->{definition} eq "-") {
			$module = { name => $def->{name}, descr => undef, multi => 0, regs => {}, size => 0 };
		} else {
			my $definition = $definitions->{$def->{definition}};
			die "Unknown module definition: $def->{definition}" if !$definition;
			$module = dclone($definition);
		}
		$module->{base_name} = $module->{name};
		$module->{base} = $def->{base};
		$module->{name} = $def->{name};
		$module->{irqs} = $def->{irqs};

		$self->{modules}->{$def->{name}} = $module;
	}
}

sub parseModule {
	my ($self, $file) = @_;

	my $module = {
		name		=> undef,
		descr		=> undef,
		multi		=> 0,
		regs		=> {},
		size		=> 0,
	};

	my $current_field;
	my $current_reg;
	my $current_width;

	open my $fp, "<$file" or die("open($file): $!");
	while (my $line = <$fp>) {
		next if $line =~ /^\s*(\/\/|#)/;

		my $level = -1;
		$level = length($1) if ($line =~ /^([\t]*)/);

		$line =~ s/[\t]+/\t/g;
		$line =~ s/^\s+|\s+$//g;

		next if !length($line);

		if ($level == 0) {
			if ($line =~ /^\.([\w\d_-]+)\s*(.*?)?$/i) {
				my $key = $1;
				my $value = $2;

				if ($key eq 'width') {
					die "Invalid width: '$line' in $file" if $value !~ /^(8|16|32)$/;
					$current_width = $value / 8;
				} elsif ($key eq 'name' || $key eq 'descr') {
					$module->{$key} = $value;
				} elsif ($key eq 'multi') {
					$module->{multi} = parseAnyInt($value);
				} else {
					die("Invalid: '$line' in $file");
				}
			} else {
				my ($name, $addr, $step, $descr) = split("\t", $line);
				die "Invalid register: '$line' in $file" if !defined($addr);
				my ($start, $end) = split("-", $addr);

				die "Invalid register name: '$line' in $file" if $name !~ /^[A-Z][A-Za-z0-9_]*$/;
				die "Duplicate register: '$line' in $file" if exists $module->{regs}->{$name};
				die "Register before .width: '$line' in $file" if !$current_width;

				if (!$end) {
					$descr = $step;
					$step = undef;
				}

				$current_reg = {
					name			=> $name,
					width			=> $current_width,
					start			=> parseAnyInt($start),
					end				=> parseAnyInt($end || $start),
					step			=> $end ? parseAnyInt($step || $current_width) : 0,
					descr			=> $descr,
					fields			=> {},
				};

				die "Unaligned register: '$line' in $file" if ($current_reg->{start} % $current_width) != 0;
				die "Array step smaller than width: '$line' in $file" if $end && $current_reg->{step} < $current_width;

				$module->{size} = max($module->{size}, $current_reg->{end} + $current_width);
				$module->{regs}->{$name} = $current_reg;
				$current_field = undef;
			}
		} elsif ($level == 1) {
			my ($name, $start, $size, $descr) = split("\t", $line);

			die("Field outside register: '$line' in $file") if !$current_reg;
			die("Invalid field: '$line' in $file") if !defined($size) || $name !~ /^[A-Za-z0-9][A-Za-z0-9_]*$/;
			die("Duplicate field: '$line' in $file") if exists $current_reg->{fields}->{$name};

			$current_field = {
				name		=> $name,
				start		=> parseAnyInt($start),
				size		=> parseAnyInt($size),
				descr		=> $descr || "",
				values		=> {},
			};

			die("Field outside register width: '$line' in $file")
				if $current_field->{size} < 1 || $current_field->{start} + $current_field->{size} > $current_reg->{width} * 8;

			$current_reg->{fields}->{$name} = $current_field;
		} elsif ($level == 2) {
			my ($enum, $descr) = split("\t", $line);
			my ($name, $value) = split("=", $enum);

			die("Value outside field: '$line' in $file") if !$current_field;
			die("Invalid value: '$line' in $file") if !defined($value) || $name !~ /^[A-Za-z0-9][A-Za-z0-9_]*$/;
			die("Duplicate value: '$line' in $file") if exists $current_field->{values}->{$name};
			die("Value too wide: '$line' in $file") if parseAnyInt($value) >= (1 << $current_field->{size});

			$current_field->{values}->{$name} = parseAnyInt($value);
		} else {
			die("Invalid: '$line' [level=$level] in $file");
		}
	}
	close $fp;

	return $module;
}

1;
