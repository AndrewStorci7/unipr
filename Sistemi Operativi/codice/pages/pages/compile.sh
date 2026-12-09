#!/bin/sh

for a in opt dummy fifo lru clock
do
    gcc -g -std=c18 -W -Wall $@ main.c util.c pra_${a}.c -o pra_${a}
done
