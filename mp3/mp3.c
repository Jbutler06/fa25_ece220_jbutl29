;jbutl29, amart441, mg42
#include <stdio.h>
#include <stdlib.h>

int main()
{
  int row;

  printf("Enter a row index: ");
  scanf("%d",&row);

  // Write your code here
  /* This code prompts a the user to enter in a row index for Pascal's triangle. The code then uses a nested 
  for-loop to iterate over the "columns" of the indexed row for Pascal's triangle.
  After finishing computation for the current column, the program prints out the corresponding coefficient before 
  moving on to the next. For the 0th column, there is a check to manually prepare a 1 for printing to avoid
  a divide by zero  error. */

  int i;
  int k;
  unsigned long product;


  for (k = 0; k  <= row; k++) {
	product = 1;
  	for (i = 0; i <= k; i++) {
	    if (i == 0) {
		product = 1;
		}
	     else {
	     	product *= (row + 1 - i);
		product /= i; 
		}
	     }
	printf("%lu", product);
	if (k != row) {
	     printf(" ");
	     }
	}

  return 0;
}
