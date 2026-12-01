#!/bin/bash

echo -n "Enter a file path: "
read path

if [ -f "$path" ]; then
    lines=$(wc -l < "$path")
    words=$(wc -w < "$path")
    echo "Total Lines: $lines"
    echo "Total Lines: $words"
else
    echo "File doesn't exist"
fi

