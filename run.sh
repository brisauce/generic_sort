#! /usr/bin/sh

PROGRAM_NAME="generic_sort"


run_program () {
  ./$PROGRAM_NAME int32 1000
}

if [ ! -d build ]; then
  echo "Build directory not found. Please run configure.sh to generate build files."
  # general error code when exiting shell script, according to stack overflow
  exit 1
fi

cd build

for file in *_dump.txt; do 
 [ -e "$file" ] || continue
 echo "[run.sh] removing $file"
 rm -- "$file"
done
if [ -e $PROGRAM_NAME ]; then
  run_program
else
  echo "$PROGRAM_NAME not found. Please run build.sh."
fi

