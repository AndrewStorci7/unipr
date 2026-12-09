#!/bin/bash

for f in client server
do
    gcc -g -W -Wall "${f}.c" -o "${f}"
done

