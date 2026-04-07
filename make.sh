#!/bin/zsh

# Run make in each ex* subdirectory, passing all arguments through.
# Usage: ./make.sh [make targets or options]

for d in ex*; do
  if [ -d "$d" ]; then
    echo "=== $d ==="
    make -C "$d" "$@"
    ret=$?
    if [ $ret -ne 0 ]; then
      echo "make failed in $d with exit code $ret" >&2
      exit $ret
    fi
  fi
done

exit 0
