/*
 * ============================================================================
 * File Name    : Q5.c
 * Author       : Rameez Ahmed
 * Date Created : 11/25/2026
 * Course       : Programming Fundamentals Theory (CS1002)
 * Lab / Task   : Assignment 3
 * ============================================================================
 */

#include <stdio.h>

int main() {
    int n, r, s, i;
    int totalWidth, outerSpaces, innerSpaces, centerGap, legGap, bottomGap;

    //Prompting the user to enter odd integers
    printf("Enter an odd value of N (N >= 3): ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) {
        printf("Invalid input. Please enter an odd integer >= 3.\n");
        return 1;
    }

    //Calculating total horizontal width of star pattern
    totalWidth = 4*n-3;
    
    //Upper Section
    for (r = 1; r <= n - 1; r++) {
        // Print leading outer spaces
        outerSpaces = 2 * n - 1 - r;
        for (s = 0; s < outerSpaces; s++) {
            printf(" ");
        }

        //prints first star at left edge
        printf("*");

        //printing inner spaces and second star after the first row
        if (r > 1) {
            innerSpaces = 2 * r - 3;
            for (s = 0; s < innerSpaces; s++) {
                printf(" ");
            }
            printf("*");
        }

        printf("\n");
    }

    //Middle Section
    for (r = 1; r <= n; r++) {
        if (r == 1) {
            /* First row prints N stars, (2N - 3) inner spaces, then N stars */
            for (i = 0; i < n; i++) {
                printf("*");
            }
            for (s = 0; s < 2 * n - 3; s++) {
                printf(" ");
            }
            for (i = 0; i < n; i++) {
                printf("*");
            }
        } else {
            /* Subsequent (N - 1) rows indent outer spaces linearly (1, 2, ..., N - 1) */
            outerSpaces = r - 1;
            innerSpaces = totalWidth - (2 * outerSpaces) - 2;

            for (s = 0; s < outerSpaces; s++) {
                printf(" ");
            }
            printf("*");

            for (s = 0; s < innerSpaces; s++) {
                printf(" ");
            }
            printf("*");
        }

        printf("\n");
    }

    //Lower Section
    for (r = 1; r <= n - 1; r++) {
        // printing leading outer spaces
        outerSpaces = n - 1 - r;
        for (s = 0; s < outerSpaces; s++) {
            printf(" ");
        }

        if (r < n - 1) {
            // legGap decreases by 1 each row till 1, centerGap increases by 4
            legGap = n - 1 - r;
            centerGap = 4 * r - 3;

            //left leg outer star
            printf("*");
            for (s = 0; s < legGap; s++) {
                printf(" ");
            }

            //left leg inner star
            printf("*");

            //center gap b/w two legs
            for (s = 0; s < centerGap; s++) {
                printf(" ");
            }

            //right leg inner star
            printf("*");
            for (s = 0; s < legGap; s++) {
                printf(" ");
            }

            //right leg outer star
            printf("*");
        } else {
            //final row printing the edge stars
            bottomGap = totalWidth - 2;

            printf("*");
            for (s = 0; s < bottomGap; s++) {
                printf(" ");
            }
            printf("*");
        }

        printf("\n");
    }
    return 0;
}
