#include "prime.h"

int is_prime(int n){
  // Return 1 if n is a prime, and 0 if it is not
  int i;

  
  // check if number entered is 1
        if (n == 1) {
           return 0;
           }

  for (i = 2; i <= n/2; i++){
        // check divisor i
	// if n mod(i) = 0, number is not prime
	if (n % i == 0) {
	   return 0;
	   }
        }
  return 1;
}

