#!/bin/bash

# You can modify variables bin to create dumps of each of the coherence binaries
# Similarly uncomment lines with 64 or 128 to create dumps of block sizes 64 or 128, respectively

dirnames="fluidanimate bodytrack blackscholes"
cachesz="16384 32768"
bin=C1
for myD in $dirnames
do
	echo $myD
	for cS in $cachesz
	do
		./binaries/${bin} MESI ${myD}/${myD} $cS 8 64 > cache_dumps/${bin}_${myD}_${cS}_8_64
		./binaries/${bin} MESI ${myD}/${myD} $cS 8 128 > cache_dumps/${bin}_${myD}_${cS}_8_128
	done
done	
