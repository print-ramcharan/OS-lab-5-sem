#!/bin/bash

read -p "Enter a number or string:" data
rev=$(echo "$data" | rev)

if (( data == rev )); then
    echo "Palindrome"
else
    echo "Not a Palindrome"
fi