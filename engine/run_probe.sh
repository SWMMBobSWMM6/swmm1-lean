#!/bin/sh
# usage: run_probe.sh deck.dat out_prefix   -> out_prefix.prt, out_prefix.probe ; also checks probe == stock printout
here=$(dirname "$0")
"$here/swmm1_probe" "$1" "$2.prt" 2> "$2.probe"
"$here/swmm1_stock" "$1" "$2.stock.prt" 2> /dev/null
cmp -s "$2.prt" "$2.stock.prt" || { echo "PROBE BUILD CHANGED THE PRINTOUT for $1" >&2; exit 1; }
rm -f "$2.stock.prt"
