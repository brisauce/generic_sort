#! /usr/bin/sh

PROGRAM_NAME="generic_sort"



run_gdb() {
  gdb --q --args ./$PROGRAM_NAME $ITERATIONS
}


cd build

if [ -e $PROGRAM_NAME ]; then
  run_gdb
else
  echo "$PROGRAM_NAME not found. please run configure.sh then build.sh"
fi
