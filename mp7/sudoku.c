#include "sudoku.h"
/* Intro Paragraph
* This code defines a multitude of functions, including a solve_sudoku function and a number of helper functions. The first three helper functions are 
* is_val_in_row, is_val_in_col, and is_val_in_3x3_zone. Each takes as argument the sudoku board and the value to be checked, as well as the row and/or column.
* The 3x3 zone checker uses integer division to convert the given row and column into the first element in that zone. With that, it performs a nested for-loop to
* check for the value in the zone. Each function returns 1 if value is found and 0 otherwise. 
*
* The other helper functions are check_sudoku_filled and find_indices. Check_sudoku_filled takes the sudoku board as input and checks if there is a 0 in the board.
* It returns 1 if there is not and 0 otherwise. The find_indices function takes as input the sudoku board and a 2 element integer array. It searches for the cell
* that is not filled and stores the indices in the array. 
*
* The helper functions are integrated into the recursive function solve_sudoku that takes as input the sudoku board to solve the board with backtracking for
* incorrect guesses.
*
*
*/
//-------------------------------------------------------------------------------------------------
// Start here to work on your MP7
//-------------------------------------------------------------------------------------------------

// You are free to declare any private functions if needed.

// Function: is_val_in_row
// Return true if "val" already existed in ith row of array sudoku.
int is_val_in_row(const int val, const int i, const int sudoku[9][9]) {

  assert(i>=0 && i<9);

  // BEG TODO
  // Need to iterate row by column
  int col;
  for (col = 0; col < 9; col++) {

      if (sudoku[i][col] == val) {
	return 1;
      }
  }

  return 0;
  // END TODO
}

// Function: is_val_in_col
// Return true if "val" already existed in jth column of array sudoku.
int is_val_in_col(const int val, const int j, const int sudoku[9][9]) {

  assert(j>=0 && j<9);

  // BEG TODO
  int row;
  for (row = 0; row < 9; row++) {
      if (sudoku[row][j] == val) {
        return 1;
      }
  }
  return 0;
  // END TODO
}

// Function: is_val_in_3x3_zone
// Return true if val already existed in the 3x3 zone corresponding to (i, j)
int is_val_in_3x3_zone(const int val, const int i, const int j, const int sudoku[9][9]) {
   
  assert(i>=0 && i<9);
  
  // BEG TODO
  // Find which zone the indexed element is
  int k = i/3;
  int l = j/3;
  int row, col;

  row = k * 3;
  col = l * 3;

  // row and col have starting coordinates of zone for the full 9x9 grid

  // Use k and l to search 3x3 zone for val with converted 9x9 coordinates

  for (k = row; k < row + 3; k++) {
      for (l = col; l < col + 3; l++) {
	  if (sudoku[k][l] == val) {
	     return 1;
	  }
      }
  }
  return 0;
  // END TODO
}

// Function: is_val_valid
// Return true if the val is can be filled in the given entry.
int is_val_valid(const int val, const int i, const int j, const int sudoku[9][9]) {

  assert(i>=0 && i<9 && j>=0 && j<9);

  // BEG TODO
  if (is_val_in_row(val, i, sudoku) || is_val_in_col(val, j, sudoku) || is_val_in_3x3_zone(val, i, j, sudoku)) {
     return 0;
  }

  return 1;
  // END TODO
}

// checks if sudoku is filled
int check_sudoku_filled(const int sudoku[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0) {
               return 0;
            }
        }
    }
    return 1;
}

// finds indices of an empty cell
void find_indices(int indices[2], int sudoku[9][9]) {
    int i, j;
    indices[0] == -1;
    indices[1] == -1;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0) {
               indices[0] = i;
	       indices[1] = j;
	       return;
            }
        }
    }

}
// Procedure: solve_sudoku
// Solve the given sudoku instance.
int solve_sudoku(int sudoku[9][9]) {

  // BEG TODO.
  int i, j; 
  if (check_sudoku_filled(sudoku)) {
     return 1;
  }
  else {
     int empty_cell[2];
     find_indices(empty_cell, sudoku);
     i = empty_cell[0];
     j = empty_cell[1];
  }
  for (int num = 1; num <= 9; num++) {
      if (is_val_valid(num, i, j, sudoku)) {
	 sudoku[i][j] = num;
         if (solve_sudoku(sudoku)) {
	    return 1;
	 }
      
         else {
         // Backtracking in case of incorrect solution 
	      sudoku[i][j] = 0;
         }
      }
  }
  // solution could not be found
  return 0;
  // END TODO.
}

// Procedure: print_sudoku
void print_sudoku(int sudoku[9][9])
{
  int i, j;
  for(i=0; i<9; i++) {
    for(j=0; j<9; j++) {
      printf("%2d", sudoku[i][j]);
    }
    printf("\n");
  }
}

// Procedure: parse_sudoku
void parse_sudoku(const char fpath[], int sudoku[9][9]) {
  FILE *reader = fopen(fpath, "r");
  assert(reader != NULL);
  int i, j;
  for(i=0; i<9; i++) {
    for(j=0; j<9; j++) {
      fscanf(reader, "%d", &sudoku[i][j]);
    }
  }
  fclose(reader);
}





