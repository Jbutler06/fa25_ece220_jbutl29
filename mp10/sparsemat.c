// partmers: amart441, mgt42, jbutl29

/* In this program, we implemented several functions regarding the loading, saving, destruction, and handling of sparse matrices through tuples and linked lists.
 * The load and save functions take input a particular file from/to which it is iterated over and loaded/saved. The set_tuple function uses a multitude of helper functions
 * to insert tuples into a sorted linked list (the sparse matrix), delete tuples, overwrite tuples, etc. The gv_tuples function gives the value of a tuple corresponding to its value in the
 * sparse matrix. The destroy_tuple function goes through and frees all memory associated with the tuple linked list as well as the matrix data structure. 
 * add_tuples takes two matrices as inputs and adds them according to their nonzero elements to avoid extraneous and unnecessary computation with memory accesses for problems such as 0 + 0.
 *
 *
 *
*/
#include "sparsemat.h"

#include <stdio.h>
#include <stdlib.h>





sp_tuples * load_tuples(char* input_file)
{
    int ret_val, rows, cols, i, j;
    double val;
    // Read dimensions of file
    FILE *infile = fopen(input_file, "r");
    if (!infile) { return NULL; }

    ret_val = fscanf(infile, "%d %d", &rows, &cols);
    if (ret_val != 2) {
	fclose(infile);
	return NULL;
    }

    // Allocate memory for matrix
    sp_tuples * mat_t = (sp_tuples *) malloc(sizeof(sp_tuples));

    // Initialize size of matrix
    mat_t->m = rows;
    mat_t->n = cols;
    mat_t->nz = 0;
    mat_t->tuples_head = NULL;

    // Iterate through file
    while ((ret_val = fscanf(infile, "%d %d %lf", &i, &j, &val)) != EOF) {
	set_tuples(mat_t, i, j, val);
    }

    fclose(infile);
    return mat_t;
}



double gv_tuples(sp_tuples * mat_t,int row,int col) {
    sp_tuples_node * temp = mat_t->tuples_head;

    // Locate it and return its value
    while (row != temp->row && col != temp->col) {
	temp = temp->next;
     }

     return temp->value;
}

// Helper functions for set_tuples

sp_tuples_node * create_tuple(int row, int col, double value) {
    sp_tuples_node * new_tuple = (sp_tuples_node* ) malloc(sizeof(sp_tuples_node));

    new_tuple->value = value;
    new_tuple->row = row;
    new_tuple->col = col;
    new_tuple->next = NULL;

    return new_tuple;
}

// Given a specific row and column of a matrix, finds that row and column and deletes it from memory
void del_tuple(sp_tuples_node ** cursor, int row, int col) {
    // Do nothing if list is empty
    if (*cursor == NULL) {
	return;
    }

    // List is not empty
    sp_tuples_node * curr = *cursor;
    sp_tuples_node * prev = NULL;

    // Case for if only 1 item in list
    if (curr->row == row && curr->col == col && curr->next == NULL) {
	*cursor = curr->next;
	free(curr);

	return;
    }

    // Proceed to next element until item is found or reach end of list
    do {
        // More than one item in list
        // Initialize prev to current node and curr to next node
        prev = curr;
        curr = curr->next;
;
	// If the end of the list, then item is not in list;
        if (curr == NULL) {
	    return;
	}

	// If indexed tuple is found
	if (curr->row == row && curr->col == col) {
	    prev->next = curr->next;
	    free(curr);
	    return;
	}

    } while (curr->row != row || curr->col != col);

}
// Searches for tuple of indicated indices
// Returns 0 if not found and 1 if found
int search_tuple(sp_tuples_node * cursor, int row, int col) {
    if (cursor == NULL) {
	// List is empty
	return 0;
    }
    if (cursor->row == row && cursor->col == col) {
	return 1;
    }

    // Recursively search through list
    if (cursor->next != NULL) {
    	return search_tuple(cursor->next, row, col);
    }
    else { return 0; }
}

void insert_tuple(sp_tuples_node ** cursor, sp_tuples_node * new_tuple) {
    /* Recursive algorithm:
     * Check if end of list
     * Check if current index IS current cursor index => overwrite with new value
     * Check if current index is before current cursor index
     * If none of these are true, then recurse
     *
    */

    // Assumes node to be added is already initialized with create_tuple function

    if (*cursor == NULL) {	// End of list
	*cursor = new_tuple;
	new_tuple->next = NULL;
	return;
    }

    // An element is before another if it is in a previous row OR same row AND previous column
    if (new_tuple->row < (*cursor)->row || (new_tuple->row == (*cursor)->row && new_tuple->col < (*cursor)->col)) {
        new_tuple->next = *cursor;
	*cursor = new_tuple;
	return;
    }
    if (new_tuple->row == (*cursor)->row && new_tuple->col == (*cursor)->col) {
	// Overwrite existing element with new value
        (*cursor)->value = new_tuple->value;
        return;
    }
    // Current element is not before current cursor
    // Recurse
    insert_tuple(&(*cursor)->next, new_tuple);
}



void set_tuples(sp_tuples * mat_t, int row, int col, double value)
{
    // Check if value to add is not 0
    if (value != 0) {
	// If list is empty
        if (mat_t->tuples_head == NULL) {
	    // Create new_tuple and set as head

	    mat_t->tuples_head = create_tuple(row, col, value);
	    mat_t->tuples_head->next = NULL;
	    mat_t->nz++;	// Increment nonzero count by 1

	    return;
        }
        // If current tuple is before head tuple
        sp_tuples_node * head = mat_t->tuples_head;		// Done for readability
        if (row < head->row || (row == head->row && col < head->col)) {
	    sp_tuples_node * new_tuple = create_tuple(row, col, value);
	    new_tuple->next = mat_t->tuples_head;
	    mat_t->tuples_head = new_tuple;
	    mat_t->nz++;        // Increment nonzero count by 1
	    return;
        }
	else {
	    sp_tuples_node * new_tuple = create_tuple(row, col, value);
	    insert_tuple(&(mat_t->tuples_head), new_tuple);
	    mat_t->nz++;
	}

    // If value is nonzero, then set tuple
    }
    else {	// Value to add is 0
	// If tuple exists, delete it and decrement nonzero count by 1
        if (search_tuple(mat_t->tuples_head, row, col)) {
            del_tuple(&(mat_t->tuples_head), row, col);
            mat_t->nz--;
        }
    }



    return;
}



void save_tuples(char * file_name, sp_tuples * mat_t)
{
    // Create temporary node to prepare for iteration through tuples
    int ret_val;
    sp_tuples_node * temp = mat_t->tuples_head;

    // Open file to write in
    FILE* outfile = fopen(file_name, "w");
    if (outfile == NULL) {
	fclose(outfile);
	return;
    }

    // Write the dimensions of the matrix into file
    ret_val = fprintf(outfile, "%d %d\n", mat_t->m, mat_t->n);
    if (ret_val < 0) {
	fclose(outfile);
	return;
    }

    // Iterate through the list to write each tuple to the file
    while (temp != NULL) {
	ret_val = fprintf(outfile, "%d %d %lf\n", temp->row, temp->col, temp->value);
	if (ret_val < 0) {
	    fclose(outfile);
	    return;
	}

	// Go to next tuple
	temp = temp->next;
    }

    fclose(outfile);
    return;
}


// Function to determine which number is the greatest between two numbers


// Inserts tuple into the tail of list


sp_tuples * add_tuples(sp_tuples * matA, sp_tuples * matB){

    // Check if addition between matA and matB is possible
    if (matA->m != matB->m || matA->n != matB->n){
	return NULL;
    }

    sp_tuples * retmat = (sp_tuples *) malloc(sizeof(sp_tuples));
    retmat->m = matA->m;
    retmat->n = matA->n;
    retmat->nz = 0;
    retmat->tuples_head = NULL;

    int i;
    double tmp_val;
    sp_tuples_node * temp = retmat->tuples_head;

    // Iterate through the nonzero entries of A
    sp_tuples_node * A_cursor = matA->tuples_head;
    sp_tuples_node * B_cursor = matB->tuples_head;

    for (i = 0; i < matA->nz; i++) {
	if (!search_tuple(matB->tuples_head, A_cursor->row, A_cursor->col)) {		// Check if element is nonzero in B
	    // Copy tuple from matrix A
	    temp = create_tuple(A_cursor->row, A_cursor->col, A_cursor->value);
	    //temp = temp->next;
	    insert_tuple(&(retmat->tuples_head), temp);
	    retmat->nz++;
	}
	A_cursor = A_cursor->next;
    }

    // Iterate through the nonzero entries of B

    // Reset temp to point to headptr to prep for next iteration
    temp = retmat->tuples_head;

    for (i = 0; i < matB->nz; i++) {
        if (!search_tuple(matA->tuples_head, B_cursor->row, B_cursor->col)) {          // Check if element is nonzero in A
            // Copy tuple from matrix A
            set_tuples(retmat, B_cursor->row, B_cursor->col, B_cursor->value);

	    retmat->nz++;
	}
	else {		// Matrix A has a corresponding element => Add value in C to A
	    // Iterate through temp until you reach value

	    tmp_val = gv_tuples(matA, B_cursor->row, B_cursor->col) + gv_tuples(matB, B_cursor->row, B_cursor->col);
	    temp = create_tuple(B_cursor->row, B_cursor->col, tmp_val);
	    insert_tuple(&(retmat->tuples_head), temp);

	    retmat->nz++;
	}

	B_cursor = B_cursor->next;
    }


    return retmat;
}



sp_tuples * mult_tuples(sp_tuples * matA, sp_tuples * matB){
    sp_tuples * retmat = NULL;
    return retmat;

}


	
void destroy_tuples(sp_tuples * mat_t){
	sp_tuples_node * next = NULL;
	while (mat_t->tuples_head != NULL) {
	    next = mat_t->tuples_head->next;
	    free(mat_t->tuples_head);
	    mat_t->tuples_head = next;
	}
	free(mat_t);
        return;
}






