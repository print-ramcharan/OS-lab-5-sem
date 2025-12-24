#!/bin/bash

echo "Enter a Number:"
read n

is_prime(){

    if (( n <= 1)); then
        return 1;
    fi

    if (( n <=3 )); then
        return 0;
    fi

    if(( n % 2 == 0 || n % 3 == 0 )); then
        return 1;
    fi

    for(( i = 5; i*i <= n; i = i+6 ))
    do
        if(( n % i == 0 || n % i+2 == 0)); then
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