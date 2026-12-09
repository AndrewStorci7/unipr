#!/bin/sh

for a in opt dummy fifo lru
do
    gcc -g -std=c18 -W -Wall -DVERBOSE=1 -DNUM_FRAMES=3 -DNUM_PAGES=8 bookmain.c util.c pra_${a}.c -o bookpra_${a}
done
