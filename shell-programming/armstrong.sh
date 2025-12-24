#!/bin/bash

read -p "Enter a number" number

n=$number
sum=0

while ((n > 0))
do
    dig=$((n % 10))
    sum=$((sum + dig * dig * dig))
    n=$((n/10))
done

if(( sum == number )); then
    echo "$number is armstrong"
else
    echo "$number is not armstrong"
fi