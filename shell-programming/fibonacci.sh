#!/bin/bash

read -p "Enter a last number:" num

a=0
b=1

for(( i=0; i<num; i++ ))
do  
    echo -n "$a "
    fn=$(( a + b ))
    a=$b
    b=$fn
done
