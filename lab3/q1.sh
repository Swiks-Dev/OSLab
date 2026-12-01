#!/bin/bash

echo -n "Enter 1st number: "
read a

echo -n "Enter 2nd number: "
read b

sum=$((a + b)) # sum=`expr $a + $b` also works

echo "Sum = $sum"
