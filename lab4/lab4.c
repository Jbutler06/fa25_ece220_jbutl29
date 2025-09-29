#include <stdio.h>
#include "prime.h"

int main(){
  // Write the code to take a number n from user and print all the prime numbers between 1 and n
  // Prompt user for input
  int n;
  int i;
  
  printf("Enter a number: ");
  scanf("%d", &n);

  //Use number as input for print loop
  printf("Printing primes less than or equal to %d\n", n);

  for (i = 1; i <= n; i++) {
          if (is_prime(i)) {
	      printf("%d ", i);
	      }
	}


  return 0;
}

