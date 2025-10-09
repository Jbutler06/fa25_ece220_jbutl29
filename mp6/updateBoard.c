/* In this program, I implemented three functions: countLiveNeighbor, updateBoard, and aliveStable. For the countLiveNeighbor function, I checked the surrounding elements
 * (neighbors) by taking the current cell's coordinates as input. With this, I checked if the neighboring element was in-bounds and then checked if that neighbor was alive. 
 * If so, incremented the counter and returned after checking the last neighbor. For the updateBoard function, I created a copy of the board, checked (and updated) each cell
 * in accordance to the game rules and using the original board for the countLiveNeighbor function before copying the copy of the board back into the original. For the 
 * aliveStable project, I initialized a copy of the board, updated the board with the updateBoard function and checked if the board was equal to the copy. If so, I returned a 
 * 1. Otherwise, return a 0.
 *
 *
 *
 *
*/





/*
 * countLiveNeighbor
 * Inputs:
 * board: 1-D array of the current game board. 1 represents a live cell.
 * 0 represents a dead cell
 * boardRowSize: the number of rows on the game board.
 * boardColSize: the number of cols on the game board.
 * row: the row of the cell that needs to count alive neighbors.
 * col: the col of the cell that needs to count alive neighbors.
 * Output:
 * return the number of alive neighbors. There are at most eight neighbors.
 * Pay attention for the edge and corner cells, they have less neighbors.
 */

int countLiveNeighbor(int* board, int boardRowSize, int boardColSize, int row, int col){
    int liveNeighbors = 0;
    int i;
    int j;
//Neighbors are at most (i+-1, j+-1) where i+-1 and j +-1 < 0
//Iterate over the rows of current cell
    for (i = row - 1; i < row + 2; i++) {
//Check if current row indexed is within range
	if (i < 0 || i > boardRowSize - 1) {
	   continue;
	}
//Iterate over columns of current cell (beginning at element (i-1,j-1)
	for (j = col - 1; j < col + 2; j++) {
//Check if current column indexed is within range
	    if (j < 0 || j > boardColSize - 1) {
               continue;
	    }
//Check if cell being counted is not the current cell
	    if (i == row && j == col) {
	       continue;
	    }
//Check if cell is alive
	    if (*(board + i*(boardColSize) + j) == 1) {
	       liveNeighbors++;
	    }
	}
    }
    return liveNeighbors;

}




/*
 * Update the game board to the next step.
 * Input: 
 * board: 1-D array of the current game board. 1 represents a live cell.
 * 0 represents a dead cell
 * boardRowSize: the number of rows on the game board.
 * boardColSize: the number of cols on the game board.
 * Output: board is updated with new values for next step.
 */
    
void updateBoard(int* board, int boardRowSize, int boardColSize) {

    int copy_board[boardRowSize*boardColSize];
    int i;
//Create copy for the board to reference
    for (i = 0; i < (boardRowSize*boardColSize); i++) {
	copy_board[i] = board[i];
    }
//Iterate through each cell, checking conditions
    int row;
    int col;
    int liveNeighborCount;

    for (row = 0; row < boardRowSize; row++) {
	for (col = 0; col < boardColSize; col++) {

	    liveNeighborCount = 0;
	    liveNeighborCount = countLiveNeighbor(board, boardRowSize, boardColSize, row, col);
//Invoke conditions

//If a live cell has two or three alive neighbors, it stays alive
           if (copy_board[row*boardColSize + col] == 1) {
	   // Cell is alive
	      if (1 < liveNeighborCount && liveNeighborCount < 4) {
	         continue;
	      }
	      else {
	         copy_board[row*boardColSize + col] = 0;
	      }
	   }

	   else {
	   //Cell is dead
	      if (liveNeighborCount == 3) {
  	         copy_board[row*boardColSize + col] = 1;
	      }
	   }
	}
    }
//Store updated board into copy_board
    for (i = 0; i < (boardRowSize*boardColSize); i++) {
        board[i] = copy_board[i];
    }

}
/*
 * aliveStable
 * Checks if the alive cells stay the same for next step
 * board: 1-D array of the current game board. 1 represents a live cell.
 * 0 represents a dead cell
 * boardRowSize: the number of rows on the game board.
 * boardColSize: the number of cols on the game board.
 * Output: return 1 if the alive cells for next step is exactly the same
 * as the current step.
 * return 0 if the alive cells change for the next step.
 */ 
int aliveStable(int* board, int boardRowSize, int boardColSize) {
    int i;
    int next_board[boardRowSize * boardColSize];
//Update copy of board
    for (i = 0; i < (boardRowSize*boardColSize); i++) {
        next_board[i] = board[i];
    }
    updateBoard(next_board, boardRowSize, boardColSize);
    for (i = 0; i < (boardRowSize * boardColSize); i++) {
        if (board[i] != next_board[i]) { 
           return 0;
	}
    }
    return 1;
}

				
				
			

