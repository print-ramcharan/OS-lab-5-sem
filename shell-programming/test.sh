#!/bin/bash

echo "Hello shell"

echo "Enter a value:"

read n

is_prime(){
    local n=$1

    if (( n <= 1)); then
        return 1;
    fi
    if (( n <= 3)); then 
        return 0;
    fi
    if  (( n % 2 == 0 || n % 3 == 0)); then 
        return 1;
    fi
    for (( i = 5; i*i <= n; i=i + 6 ))
    do
        if (( n % i -eq 0 or (( n % ((i + 2)) -eq 0 )))); then
            return 1;
        fi
    done

    return 0;
}

if is_prime "$n"; then
    echo "$n is prime"
else
    echo "$n is not prime"
fi