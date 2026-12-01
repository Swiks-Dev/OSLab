#!/bin/bash

echo -n "Enter a path: "
read fname

if [ -e "$fname" ]; then
    echo "File name      : $fname"
    echo "Size (bytes)   : $(stat -c %s "$fname")"
    echo "Permissions    : $(stat -c %A "$fname")"
    echo "Owner          : $(stat -c %U "$fname")"
    echo "Last Modified  : $(stat -c %y "$fname")"
else
    echo "File doesn't exist"
fi