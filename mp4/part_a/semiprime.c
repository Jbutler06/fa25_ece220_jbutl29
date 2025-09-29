#include <stdlib.h>
#include <stdio.h>

/*The errors in semiprime.c consisted of 4 bugs, 1 of which being a missing semicolon.
 * The other three bugs were tied to functional implementation of the code.
 * One of these were the return values in the is_prime function not corresponding to
 * to their intended outputs, resulting in every number in range a <= number <= b
 * being printed. The next bug was the assigment of k = i%j and not k  = i/j, 
 * which caused for every number to be counted as prime as this value would simply be 0.
 * The final bug was with the loop not breaking after finding the prime factors,
 * resulting in numbers whose factors were not the same number being printed twice
 * as the loop would increment to that number and do the semiprime check in reverse.
 */
/*
 * is_prime: determines whether the provided number is prime or not
 * Input    : a number
 * Return   : 0 if the number is not prime, else 1
 */
int is_prime(int number)
{
    int i;
    if (number == 1) {return 0;}
    for (i = 2; i < number; i++) { //for each number smaller than it
        if (number % i == 0) { //check if the remainder is 0
            return 0;
        }
    }
    return 1;
}


/*
 * print_semiprimes: prints all semiprimes in [a,b] (including a, b).
 * Input   : a, b (a should be smaller than or equal to b)
 * Return  : 0 if there is no semiprime in [a,b], else 1
 */
int print_semiprimes(int a, int b)
{
    int i, j, k;
    int ret = 0;
    for (i = a; i <=b; i++) { //for each item in interval
        //check if semiprime
        for (j = 2; j < i; j++) {
            if (i%j == 0) {
                if (is_prime(j)) {
                    k = i/j;
		      if (is_prime(k)) {
                         printf("%d ", i);
			 break;
			 printf("Breaking.");
                    }
                }
            }
        }

    }
    printf("\n");
    return ret;

}
