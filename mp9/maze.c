/* In this code, four functions are implemented: createMaze, destroyMaze, printMaze, and solveMazeDFS.
 * createMaze opens the file and parses through it, reading its contents while also allocating memory for and initializing the maze structure.
 * destroyMaze frees the memory allocated for the maze structure and its cells.
 * printMaze prints the cells row by row, implementing a new line character at the end of each row.
 * solveMazeDFS is a recursive function that takes a pointer to the maze struct and the current row and column as input. It uses a number of base cases to ensure valid spaces
 * and no repetition of spaces. Spaces that are a part of the solution path are marked with '*' and spaces that were visited but not a part of the path are marked as '~'.
 *
 *
 *
 */


#include <stdio.h>
#include <stdlib.h>
#include "maze.h"



/*
 * createMaze -- Creates and fills a maze structure from the given file
 * INPUTS:       fileName - character array containing the name of the maze file
 * OUTPUTS:      None 
 * RETURN:       A filled maze structure that represents the contents of the input file
 * SIDE EFFECTS: None
 */
maze_t * createMaze(char * fileName)
{
    int i, j, ret_val;
    char temp;
    char ** cells;
    FILE *infile = fopen(fileName, "r");
    if (!infile) {
	return NULL;
    }
    maze_t * maze_ptr = (maze_t *) malloc(sizeof(maze_t));
    // Read dimension of maze
    ret_val = fscanf(infile, "%d%d", &maze_ptr->width, &maze_ptr->height);
    if (ret_val == EOF) {
        return NULL;
    }

    // For loop for creating allocating space for rows and columns
    cells = (char **) malloc(maze_ptr->height*sizeof(char*));
    for (i = 0; i < maze_ptr->height; i++) {
	cells[i] = (char *) malloc(maze_ptr->width*sizeof(char));
    }
    maze_ptr->cells = cells;

    // Initialize maze cells with indicated characters from file
    for (i = 0; i < maze_ptr->height; i++) {
	for (j = 0; j < maze_ptr->width; ) {
	    fscanf(infile, "%c", &temp);
	    // Skip newline characters
            if (temp == '\n') { continue; }
	    else {
		maze_ptr->cells[i][j] = temp;
		if (maze_ptr->cells[i][j] == 'S') {
               	   maze_ptr->startColumn = j;
                   maze_ptr->startRow = i;
                }
            // If current element is end of maze, store indices in maze
                if (maze_ptr->cells[i][j] == 'E') {
                   maze_ptr->endColumn = j;
                   maze_ptr->endRow = i;
                }
		// Move onto next column
		j++;
	    }
	    // If current element is start, store indices in maze
	}
    }



    fclose(infile);

    return maze_ptr;
}

/*
 * destroyMaze -- Frees all memory associated with the maze structure, including the structure itself
 * INPUTS:        maze -- pointer to maze structure that contains all necessary information 
 * OUTPUTS:       None
 * RETURN:        None
 * SIDE EFFECTS:  All memory that has been allocated for the maze is freed
 */
void destroyMaze(maze_t * maze)
{
    int i;
    // Free memory allocated for cells
    for (i = 0; i < maze->height; i++) {
        free(maze->cells[i]);
    }
    free(maze->cells);
    free(maze);
}

/*
 * printMaze --  Prints out the maze in a human readable format (should look like examples)
 * INPUTS:       maze -- pointer to maze structure that contains all necessary information 
 *               width -- width of the maze
 *               height -- height of the maze
 * OUTPUTS:      None
 * RETURN:       None
 * SIDE EFFECTS: Prints the maze to the console
 */
void printMaze(maze_t * maze)
{
    int i, j;
    for (i = 0; i < maze->height; i++) {
	for (j = 0; j < maze->width; j++) {
	    printf("%c", maze->cells[i][j]);
	}
	// At the end of each row, print out a new line
	printf("\n");
    }
}

/*
 * solveMazeManhattanDFS -- recursively solves the maze using depth first search,
 * INPUTS:               maze -- pointer to maze structure with all necessary maze information
 *                       col -- the column of the cell currently beinging visited within the maze
 *                       row -- the row of the cell currently being visited within the maze
 * OUTPUTS:              None
 * RETURNS:              0 if the maze is unsolvable, 1 if it is solved
 * SIDE EFFECTS:         Marks maze cells as visited or part of the solution path
 */
int solveMazeDFS(maze_t * maze, int col, int row)
{
    // The provided gold files recursively visit neighbors in the order
    // left, up, right, down. It is okay to deviate from this if you'd 
    // like, but your outputs will be different.

    // Base cases
    // Check if out of bounds
    // startCheck checks if this is the first pass of start. Simply for handling case of starting on start space.
    // If startCheck is 0, then this is the first time seeing start. Otherwise, it is not and can be treated as already visited.
    static int startCheck = 0;

    if (row < 0 || col < 0 || row >= maze->height || col >= maze->width) {
	return 0;
    }
          // Check if current element is the exit
    if (row == maze->endRow && col == maze->endColumn) {
        return 1;
    }

    // Check if current element is not an empty cell
    if (maze->cells[row][col] != ' ' && startCheck != 0) {
        return 0;
    }
    startCheck++;


    // Assume current row and col is part of solution path, only update if not 'S'
    if (maze->cells[row][col] != 'S') {
        maze->cells[row][col] = '*';
    }
    // Attempt to go in the four directions, if incorrect, back

    // Go left
    if (solveMazeDFS(maze, col-1, row)) {
        return 1;
    }
     // Go up
    if (solveMazeDFS(maze, col, row+1)) {
        return 1;
    }
     // Go right
    if (solveMazeDFS(maze, col+1, row)) {
        return 1;
    }
     // Go down
    if (solveMazeDFS(maze, col, row-1)) {
        return 1;
    }
    // If no pathway is available from current cell, then current cell is not a part of solution path.
    // Need to backtrack and mark as visited if not starting point, only update if not 'S'
    if (maze->cells[row][col] != 'S') {
        maze->cells[row][col] = '~';
    }
    return 0;
}
