#---------------------------------------------------------------------
# @file   run_illegal_empty_sequence_test.pl
# @author Johnny Willemsen
#
# @copyright Copyright (c) Remedy IT Expertise BV
#---------------------------------------------------------------------
eval '(exit $?0)' && eval 'exec perl -S $0 ${1+"$@"}'
     & eval 'exec perl -S $0 $argv:q'
     if 0;

use lib "$ENV{ACE_ROOT}/bin";

my $ridl = "$ENV{X11_BASE_ROOT}/bin/ridlc";
my $input_file = 'sequence_empty_struct.idl';
my $output_file = 'sequence_empty_struct.output';

unless (-e $ridl) {
  die "ERROR: Cannot find $ridl\n";
}

open OLDOUT, '>&STDOUT';
open STDOUT, '>', $output_file;
open OLDERR, '>&STDERR';
open STDERR, '>&STDOUT';

system ("$ridl", '--idl-version=4', $input_file);
my $ridl_status = $?;

open STDOUT, '>&OLDOUT';
open STDERR, '>&OLDERR';

if ($ridl_status == 0) {
  unlink $output_file;
  print STDERR "ERROR: ridlc accepted an unsupported sequence of empty structs.\n";
  exit 1;
}

open FILE, '<', $output_file or die "ERROR: Cannot read $output_file: $!\n";
my $found = 0;
while (my $line = <FILE>) {
  if ($line =~ 'zero-size element type') {
    $found = 1;
    last;
  }
}
close FILE;
unlink $output_file;

exit 0 if $found;

print STDERR "ERROR: Unable to detect the expected ridlc error.\n";
exit 1;
