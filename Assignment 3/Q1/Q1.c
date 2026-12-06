/*
 * ============================================================================
 * File Name    : Q1.c
 * Author       : Rameez Ahmed
 * Date Created : 11/26/2026
 * Course       : Programming Fundamentals Theory (CS1002)
 * Lab / Task   : Assignment 3
 * ============================================================================
 */
 
#include <stdio.h>
#include <stdlib.h>

//qllocates N x N 2D integer array 
int **allocateGrid(int n) {
    int **grid;
    int i, j;

    grid = (int **)malloc(n * sizeof(int *));
    if (grid == NULL) {
        return NULL;
    }

    for (i = 0; i < n; i++) {
        grid[i] = (int *)malloc(n * sizeof(int));
        if (grid[i] == NULL) {
            for (j = 0; j < i; j++) {
                free(grid[j]);
            }
            free(grid);
            return NULL;
        }
    }

    return grid;
}

// function for freeing all rows and pointers
void freeGrid(int **grid, int n) {
    int i;
    if (grid == NULL) {
        return;
    }
    for (i = 0; i < n; i++) {
        free(grid[i]);
    }
    free(grid);
}
// function for counting live cells in neighbourhood
int countLiveNeighbors(int **grid, int n, int r, int c) {
    int count, dr, dc, nr, nc;
    count = 0;

    for (dr = -1; dr <= 1; dr++) {
        for (dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            nr = r + dr;
            nc = c + dc;
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                if (grid[nr][nc] == 1) {
                    count++;
                }
            }
        }
    }

    return count;
}

//function to print the grid
void printGrid(int **grid, int n, int gen) {
    int r, c;
    printf("Generation %d:\n", gen);
    for (r = 0; r < n; r++) {
        for (c = 0; c < n; c++) {
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    FILE *fp;
    int n, g, r, c, gen, neighbors;
    int **curr_grid;
    int **next_grid;
    int **temp;

    //validation
    if (argc != 2) {
        printf("Error: Please provide the input filename as a commandline argument.\n");
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    if (fscanf(fp, "%d %d", &n, &g) != 2 || n <= 0 || g < 0) {
        printf("Error: Invalid grid dimensions or generation count.\n");
        fclose(fp);
        return 1;
    }

    curr_grid = allocateGrid(n);
    next_grid = allocateGrid(n);
    if (curr_grid == NULL || next_grid == NULL) {
        printf("Error: Memory allocation failed.\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }

    //reading initial grid
    for (r = 0; r < n; r++) {
        for (c = 0; c < n; c++) {
            if (fscanf(fp, "%d", &curr_grid[r][c]) != 1) {
                printf("Error: Failed to read grid data.\n");
                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);
	//initial grid printed
    printGrid(curr_grid, n, 0);

    for (gen = 1; gen <= g; gen++) {
        for (r = 0; r < n; r++) {
            for (c = 0; c < n; c++) {
                neighbors = countLiveNeighbors(curr_grid, n, r, c);

                if (curr_grid[r][c] == 1) {
                    if (neighbors == 2 || neighbors == 3) {
                        next_grid[r][c] = 1;
                    } else {
                        next_grid[r][c] = 0;
                    }
                } else {
                    if (neighbors == 3) {
                        next_grid[r][c] = 1;
                    } else {
                        next_grid[r][c] = 0;
                    }
                }
            }
        }

        // swapping next grid with current grid for new generation
        temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printGrid(curr_grid, n, gen);
    }

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
