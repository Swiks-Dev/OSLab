#!/bin/bash

echo -n "Enter a character: "
read char

case $char in
    [aeiouAEIOU]) # a|e|i|o|u|A|E|I|O|U) both works
        echo "$char is a vowel"
        ;;
    [a-zA-Z])
        echo "$char is a consonant"
        ;;
    *)
        echo "Enter a valid alphabet"
        ;;
esac

