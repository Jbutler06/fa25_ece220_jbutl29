#include "game.h"
<<<<<<< HEAD
/* netid: jbutl29, amart441, mgt42
 * Implemented the gameplay functionality with the move functions and legal_move_check, as well as the gameplay setup with make game, remake game, get_cell and legal_move_check
 * make_game initializes the board to -1, score to 0, and stores the input values of rows and columns into the game struct. remake_game initializes the board to -1, and replaces
 * the game struct dimensions with new rows and new columns. The move functions each use a nested for-loop that slides the top most element to the top of the indicated direction
 * (cells at the border of their indicated directional movement are not moved). The legal_move_check attempts to perform all of the 4 moves on a copy of the board. If no move
 * can be done, then there are no legal moves.
 *
 *
 *
 *
 */
=======

>>>>>>> release/main

game * make_game(int rows, int cols)
/*! Create an instance of a game structure with the given number of rows
    and columns, initializing elements to -1 and return a pointer
    to it. (See game.h for the specification for the game data structure) 
    The needed memory should be dynamically allocated with the malloc family
    of functions.
*/
{
    //Dynamically allocate memory for game and cells (DO NOT modify this)
    game * mygame = malloc(sizeof(game));
    mygame->cells = malloc(rows*cols*sizeof(cell));

    //YOUR CODE STARTS HERE:  Initialize all other variables in game struct
<<<<<<< HEAD
     mygame->rows = rows;
     mygame->cols = cols;

   //Initialize each cell to -1
    int i;
    for (i = 0; i < rows*cols; i++) {
        mygame->cells[i] = -1;
    }

    mygame->score = 0;
=======
>>>>>>> release/main


    return mygame;
}

void remake_game(game ** _cur_game_ptr,int new_rows,int new_cols)
/*! Given a game structure that is passed by reference, change the
	game structure to have the given number of rows and columns. Initialize
	the score and all elements in the cells to -1. Make sure that any 
	memory previously allocated is not lost in this function.	
*/
{
	/*Frees dynamically allocated memory used by cells in previous game,
	 then dynamically allocates memory for cells in new game.  DO NOT MODIFY.*/
	free((*_cur_game_ptr)->cells);
	(*_cur_game_ptr)->cells = malloc(new_rows*new_cols*sizeof(cell));

	 //YOUR CODE STARTS HERE:  Re-initialize all other variables in game struct
<<<<<<< HEAD
	(*_cur_game_ptr)->rows = new_rows;
        (*_cur_game_ptr)->cols = new_cols;

	//Initialize each cell to -1
        int i;
        for (i = 0; i < new_rows*new_cols; i++) {
            (*_cur_game_ptr)->cells[i] = -1;
        }

        (*_cur_game_ptr)->score = 0;
=======
>>>>>>> release/main

	return;	
}

void destroy_game(game * cur_game)
/*! Deallocate any memory acquired with malloc associated with the given game instance.
    This includes any substructures the game data structure contains. Do not modify this function.*/
{
    free(cur_game->cells);
    free(cur_game);
    cur_game = NULL;
    return;
}

cell * get_cell(game * cur_game, int row, int col)
/*! Given a game, a row, and a column, return a pointer to the corresponding
    cell on the game. (See game.h for game data structure specification)
    This function should be handy for accessing game cells. Return NULL
	if the row and col coordinates do not exist.
*/
{
    //YOUR CODE STARTS HERE
<<<<<<< HEAD
    // Check if row and col exist
    cell * cell_ptr;
    if (row >= 0 && row < cur_game->rows && col >= 0 && col < cur_game->cols) {
       cell_ptr = cur_game->cells + row*cur_game->cols + col;
       return cell_ptr;
    }
    else
    return NULL;
}


=======

    return NULL;
}

>>>>>>> release/main
int move_w(game * cur_game)
/*!Slides all of the tiles in cur_game upwards. If a tile matches with the 
   one above it, the tiles are merged by adding their values together. When
   tiles merge, increase the score by the value of the new tile. A tile can 
   not merge twice in one turn. If sliding the tiles up does not cause any 
   cell to change value, w is an invalid move and return 0. Otherwise, return 1. 
*/
{
<<<<<<< HEAD

    //Check if cell can move
    /* full is 0 when there are no filled cells between target cell and current cell; otherwise, full is 1
    *  index points to the highest cell that has not been combined
    *  move checks if any cell moved during move_w; 1 if yes, 0 otherwise
    */
    int i, j, t, k, full, move, index, rows, cols;
    rows = cur_game->rows;
    cols = cur_game->cols;
    move = 0;

    cell * cur_cell_ptr;
    cell * target_ptr;
    cell * temp_ptr;

    //Iterate over every column
    for (j = 0; j < cols; j++) {
        index = 0;
    //Iterate from top to bottom of column
	for (i = 1; i < rows; i++) {
	    //Get cell of current element
	    cur_cell_ptr = get_cell(cur_game, i, j);

	    //If cell is not empty, check for above target row
	    if (*cur_cell_ptr != -1) {
	       for (t = index; t < i; t++) {
		   full = 0;
		   target_ptr = get_cell(cur_game, t, j);

		   //Check if target cell is empty
		   if (*target_ptr != -1)  {

		      //Check if target cell is the same value as current cell
		      if (*target_ptr == *cur_cell_ptr) {

			 //Check to see if there are filled cells with current cell
			 //and target cell

			 for (k = t + 1; k < i; k++) {
			     temp_ptr = get_cell(cur_game, k, j);
			     if (*temp_ptr != -1 && k != i) {
				full = 1;	//There is a cell between current cell and target cell
				break;
			     }

			 } //End of for loop

			 if (full) {
			    continue;
			 }

			 else {
			    *target_ptr *= 2;
                            *cur_cell_ptr = -1;

                            //Increment score by new value
                            cur_game->score += *target_ptr;

                            //Increment index to next highest cell and update move status
                            index++;
                            move = 1;
			 }


		      } //End of check to see if target cell and current cell are equal
		   }
		   //Target cell is empty
		   else {
		      *target_ptr = *cur_cell_ptr;
		      *cur_cell_ptr = -1;
		      //No merge
		      //Set move status, increment index as next cell would be "looking up" at current cell
		      move = 1;
		      break;
		   }
	       }
	    }
	}
    }
    if (move) {
       return 1;
    }
    else {

    return 0;
    }
}
=======
    //YOUR CODE STARTS HERE

    return 1;
};
>>>>>>> release/main

int move_s(game * cur_game) //slide down
{
    //YOUR CODE STARTS HERE
<<<<<<< HEAD
    //Check if cell can move
    /* full is 0 when there are no filled cells between target cell and current cell; otherwise, full is 1
    *  index points to the highest cell that has not been combined
    *  move checks if any cell moved during move_w; 1 if yes, 0 otherwise
    */
    int i, j, t, k, full, move, index, rows, cols;
    rows = cur_game->rows;
    cols = cur_game->cols;
    move = 0;

    cell * cur_cell_ptr;
    cell * target_ptr;
    cell * temp_ptr;

    //Iterate over every column
    for (j = 0; j < cols; j++) {
        index = rows - 1;
    //Iterate from bottom to top of column
        for (i = rows - 2; i >= 0; i--) {
            //Get cell of current element
            cur_cell_ptr = get_cell(cur_game, i, j);

            //If cell is not empty, check for above target row
            if (*cur_cell_ptr != -1) {
               for (t = index; t > i; t--) {
                   full = 0;
                   target_ptr = get_cell(cur_game, t, j);

                   //Check if target cell is empty
                   if (*target_ptr != -1)  {

                      //Check if target cell is the same value as current cell
                      if (*target_ptr == *cur_cell_ptr) {

                         //Check to see if there are filled cells with current cell
                         //and cell to be merged

                         for (k = t - 1; k > i; k--) {
                             temp_ptr = get_cell(cur_game, k, j);
                             if (*temp_ptr != -1 && k != i) {
                                full = 1;       //There is a cell between current cell and target cell
                                break;
                             }

                         } //End of for loop

                         if (full) {
                            continue;
                         }

                         else {
                            *target_ptr *= 2;
                            *cur_cell_ptr = -1;

                            //Increment score by new value
                            cur_game->score += *target_ptr;

                            //Increment index to next highest cell and update move status
                            index--;
                            move = 1;
                         }


                      } //End of check to see if target cell and current cell are equal
                   }
                   //Target cell is empty
                   else {
                      *target_ptr = *cur_cell_ptr;
                      *cur_cell_ptr = -1;
                      //No merge
                      //Set move status, increment index as next cell would be "looking up" at current cell
                      move = 1;
                      break;
                   }
               }
            }
        }
    }
    if (move) {
       return 1;
    }
    else {

    return 0;
    }
=======

    return 1;
>>>>>>> release/main
};

int move_a(game * cur_game) //slide left
{
    //YOUR CODE STARTS HERE
<<<<<<< HEAD
    //Check if cell can move
    /* full is 0 when there are no filled cells between target cell and current cell; otherwise, full is 1
    *  index points to the highest cell that has not been combined
    *  move checks if any cell moved during move_w; 1 if yes, 0 otherwise
    */
    int i, j, t, k, full, move, index, rows, cols;
    rows = cur_game->rows;
    cols = cur_game->cols;
    move = 0;

    cell * cur_cell_ptr;
    cell * target_ptr;
    cell * temp_ptr;

    //Iterate over every row
    for (i = 0; i < rows; i++) {
        index = 0;
    //Iterate from left to right of current row
        for (j = 1; j < cols; j++) {
            //Get cell of current element
            cur_cell_ptr = get_cell(cur_game, i, j);

            //If cell is not empty, check for above target row
            if (*cur_cell_ptr != -1) {
               for (t = index; t < j; t++) {
                   full = 0;
                   target_ptr = get_cell(cur_game, i, t);

                   //Check if target cell is empty
                   if (*target_ptr != -1)  {

                      //Check if target cell is the same value as current cell
                      if (*target_ptr == *cur_cell_ptr) {

                         //Check to see if there are filled cells with current cell
                         //and cell to be merged

                         for (k = t + 1; k < j; k++) {
                             temp_ptr = get_cell(cur_game, i, k);
                             if (*temp_ptr != -1 && k != j) {
                                full = 1;       //There is a cell between current cell and target cell
                                break;
                             }

                         } //End of for loop

                         if (full) {
                            continue;
                         }

                         else {	//No cell between current cell and target cell
                            *target_ptr *= 2;
                            *cur_cell_ptr = -1;

                            //Increment score by new value
                            cur_game->score += *target_ptr;

                            //Increment index to next highest cell and update move status
                            index++;
                            move = 1;
                         }


                      } //End of check to see if target cell and current cell are equal
                   }
                   //Target cell is empty
                   else {
                      *target_ptr = *cur_cell_ptr;
                      *cur_cell_ptr = -1;
                      //No merge
                      //Set move status, increment index as next cell would be "looking up" at current cell
                      move = 1;
                      break;
                   }
               }
            }
        }
    }
    if (move) {
       return 1;
    }
    else {

    return 0;
    }

=======

    return 1;
>>>>>>> release/main
};

int move_d(game * cur_game){ //slide to the right
    //YOUR CODE STARTS HERE
<<<<<<< HEAD
    //Check if cell can move
    /* full is 0 when there are no filled cells between target cell and current cell; otherwise, full is 1
    *  index points to the highest cell that has not been combined
    *  move checks if any cell moved during move_w; 1 if yes, 0 otherwise
    */
    int i, j, t, k, full, move, index, rows, cols;
    rows = cur_game->rows;
    cols = cur_game->cols;
    move = 0;

    cell * cur_cell_ptr;
    cell * target_ptr;
    cell * temp_ptr;

    //Iterate over every row
    for (i = 0; i < rows; i++) {
        index = cols - 1;
    //Iterate from right to left of current row
        for (j = cols - 2; j >= 0; j--) {
            //Get cell of current element
            cur_cell_ptr = get_cell(cur_game, i, j);

            //If cell is not empty, check for above target row
            if (*cur_cell_ptr != -1) {
               for (t = index; t > j; t--) {
                   full = 0;
                   target_ptr = get_cell(cur_game, i, t);

                   //Check if target cell is empty
                   if (*target_ptr != -1)  {

                      //Check if target cell is the same value as current cell
                      if (*target_ptr == *cur_cell_ptr) {

                         //Check to see if there are filled cells with current cell
                         //and cell to be merged

                         for (k = t - 1; k > j; k--) {
                             temp_ptr = get_cell(cur_game, i, k);
                             if (*temp_ptr != -1 && k != j) {
                                full = 1;       //There is a cell between current cell and target cell
                                break;
                             }

                         } //End of for loop

                         if (full) {
                            continue;
                         }

                         else {
                            *target_ptr *= 2;
                            *cur_cell_ptr = -1;

                            //Increment score by new value
                            cur_game->score += *target_ptr;

                            //Increment index to next highest cell and update move status
                            index--;
                            move = 1;
                         }


                      } //End of check to see if target cell and current cell are equal
                   }
                   //Target cell is empty
                   else {
                      *target_ptr = *cur_cell_ptr;
                      *cur_cell_ptr = -1;
                      //No merge
                      //Set move status, increment index as next cell would be "looking up" at current cell
                      move = 1;
                      break;
                   }
               }
            }
        }
    }
    if (move) {
       return 1;
    }
    else {

    return 0;
    }
=======

    return 1;
>>>>>>> release/main
};

int legal_move_check(game * cur_game)
/*! Given the current game check if there are any legal moves on the board. There are
    no legal moves if sliding in any direction will not cause the game to change.
	Return 1 if there are possible legal moves, 0 if there are none.
 */
{
    //YOUR CODE STARTS HERE
<<<<<<< HEAD
    //Check if cell can move
    /* merge_st checks if there was a merge in a cell in a previous row
    *  move checks if any cell moved during move_w; 1 if yes, 0 otherwise
    */
    int k, rows, cols;
    rows = cur_game->rows;
    cols = cur_game->cols;

    game * copy_game = make_game(rows, cols);
    for (k = 0; k < rows*cols; k++) {
        copy_game->cells[k] = cur_game->cells[k];
    }
    if (move_w(copy_game) || move_s(copy_game) || move_a(copy_game) || move_w(copy_game))
       return 1;

    else
       return 0;

=======

    return 1;
>>>>>>> release/main
}


/*! code below is provided and should not be changed */

void rand_new_tile(game * cur_game)
/*! insert a new tile into a random empty cell. First call rand()%(rows*cols) to get a random value between 0 and (rows*cols)-1.
*/
{
	
	cell * cell_ptr;
    cell_ptr = 	cur_game->cells;
	
    if (cell_ptr == NULL){ 	
        printf("Bad Cell Pointer.\n");
        exit(0);
    }
	
	
	//check for an empty cell
	int emptycheck = 0;
	int i;
	
	for(i = 0; i < ((cur_game->rows)*(cur_game->cols)); i++){
		if ((*cell_ptr) == -1){
				emptycheck = 1;
				break;
		}		
        cell_ptr += 1;
	}
	if (emptycheck == 0){
		printf("Error: Trying to insert into no a board with no empty cell. The function rand_new_tile() should only be called after tiles have succesfully moved, meaning there should be at least 1 open spot.\n");
		exit(0);
	}
	
    int ind,row,col;
	int num;
    do{
		ind = rand()%((cur_game->rows)*(cur_game->cols));
		col = ind%(cur_game->cols);
		row = ind/cur_game->cols;
    } while ( *get_cell(cur_game, row, col) != -1);
        //*get_cell(cur_game, row, col) = 2;
	num = rand()%20;
	if(num <= 1){
		*get_cell(cur_game, row, col) = 4; // 1/10th chance
	}
	else{
		*get_cell(cur_game, row, col) = 2;// 9/10th chance
	}
}

int print_game(game * cur_game) 
{
    cell * cell_ptr;
    cell_ptr = 	cur_game->cells;

    int rows = cur_game->rows;
    int cols = cur_game->cols;
    int i,j;
	
	printf("\n\n\nscore:%d\n",cur_game->score); 
	
	
	printf("\u2554"); // topleft box char
	for(i = 0; i < cols*5;i++)
		printf("\u2550"); // top box char
	printf("\u2557\n"); //top right char 
	
	
    for(i = 0; i < rows; i++){
		printf("\u2551"); // side box char
        for(j = 0; j < cols; j++){
            if ((*cell_ptr) == -1 ) { //print asterisks
                printf(" **  "); 
            }
            else {
                switch( *cell_ptr ){ //print colored text
                    case 2:
                        printf("\x1b[1;31m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 4:
                        printf("\x1b[1;32m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 8:
                        printf("\x1b[1;33m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 16:
                        printf("\x1b[1;34m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 32:
                        printf("\x1b[1;35m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 64:
                        printf("\x1b[1;36m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 128:
                        printf("\x1b[31m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 256:
                        printf("\x1b[32m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 512:
                        printf("\x1b[33m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 1024:
                        printf("\x1b[34m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 2048:
                        printf("\x1b[35m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 4096:
                        printf("\x1b[36m%04d\x1b[0m ",(*cell_ptr));
                        break;
                    case 8192:
                        printf("\x1b[31m%04d\x1b[0m ",(*cell_ptr));
                        break;
					default:
						printf("  X  ");

                }

            }
            cell_ptr++;
        }
	printf("\u2551\n"); //print right wall and newline
    }
	
	printf("\u255A"); // print bottom left char
	for(i = 0; i < cols*5;i++)
		printf("\u2550"); // bottom char
	printf("\u255D\n"); //bottom right char
	
    return 0;
}

int process_turn(const char input_char, game* cur_game) //returns 1 if legal move is possible after input is processed
{ 
	int rows,cols;
	char buf[200];
	char garbage[2];
    int move_success = 0;
	
    switch ( input_char ) {
    case 'w':
        move_success = move_w(cur_game);
        break;
    case 'a':
        move_success = move_a(cur_game);
        break;
    case 's':
        move_success = move_s(cur_game);
        break;
    case 'd':
        move_success = move_d(cur_game);
        break;
    case 'q':
        destroy_game(cur_game);
        printf("\nQuitting..\n");
        return 0;
        break;
	case 'n':
		//get row and col input for new game
		dim_prompt: printf("NEW GAME: Enter dimensions (rows columns):");
		while (NULL == fgets(buf,200,stdin)) {
			printf("\nProgram Terminated.\n");
			return 0;
		}
		
		if (2 != sscanf(buf,"%d%d%1s",&rows,&cols,garbage) ||
		rows < 0 || cols < 0){
			printf("Invalid dimensions.\n");
			goto dim_prompt;
		} 
		
		remake_game(&cur_game,rows,cols);
		
		move_success = 1;
		
    default: //any other input
        printf("Invalid Input. Valid inputs are: w, a, s, d, q, n.\n");
    }

	
	
	
    if(move_success == 1){ //if movement happened, insert new tile and print the game.
         rand_new_tile(cur_game); 
		 print_game(cur_game);
    } 

    if( legal_move_check(cur_game) == 0){  //check if the newly spawned tile results in game over.
        printf("Game Over!\n");
        return 0;
    }
    return 1;
}
