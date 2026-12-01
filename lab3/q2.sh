#!/bin/bash

echo -n "Enter 1st string: "
read str1
echo -n "Enter 2nd string: "
read str2 

# if [ $str1 == $str2 ] also works but only compares the first word 
if [ "$str1" == "$str2" ]; then
    echo "The strings are same"
else
    echo "The strings are different"
fi
