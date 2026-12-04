/*
 * ============================================================================
 * File Name    : Q6.c
 * Author       : Rameez Ahmed
 * Date Created : 11/25/2026
 * Course       : Programming Fundamentals Theory (CS1002)
 * Lab / Task   : Assignment 3
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned long long sum;
    unsigned long long a;
    unsigned long long b;
} Pair;

//comparison function for sorting in ascending order
int comparePairs(const void *p1, const void *p2) {
    Pair *pair1 = (Pair *)p1;
    Pair *pair2 = (Pair *)p2;

    if (pair1->sum < pair2->sum) return -1;
    if (pair1->sum > pair2->sum) return 1;
    if (pair1->a < pair2->a) return -1;
    if (pair1->a > pair2->a) return 1;
    return 0;
}

int main(int argc, char *argv[]) {
    int n, found, count, cap, i, dup;
    unsigned long long limit, a, b, s, maxSum;
    Pair *arr;
    Pair *temp;

    //validation
    if (argc != 2) {
        printf("Error: Please pass N as a command-line argument.\n");
        return 1;
    }

    n = atoi(argv[1]);
    if (n < 1) {
        printf("Error: N must be at least 1.\n");
        return 1;
    }
    limit = 15;
    found = 0;

    while (found < n) {
        found = 0;
        count = 0;
        cap = 50;
        maxSum = limit * limit * limit;

        arr = (Pair *)malloc(cap * sizeof(Pair));
        if (arr == NULL) {
            printf("Error: Memory allocation failed.\n");
            return 1;
        }

        // generating pairs
        for (a = 1; a <= limit; a++) {
            for (b = a; b <= limit; b++) {
                s = (a * a * a) + (b * b * b);
                if (s > maxSum) {
                    break;
                }

                //reallocating memory if it is full
                if (count == cap) {
                    cap = cap * 2;
                    temp = (Pair *)realloc(arr, cap * sizeof(Pair));
                    if (temp == NULL) {
                        printf("Error: Memory reallocation failed.\n");
                        free(arr);
                        return 1;
                    }
                    arr = temp;
                }

                arr[count].sum = s;
                arr[count].a = a;
                arr[count].b = b;
                count++;
            }
        }
        qsort(arr, count, sizeof(Pair), comparePairs);

        dup = 0;
        for (i = 0; i < count - 1; i++) {
            if (arr[i].sum == arr[i + 1].sum) {
                if (dup == 0) {
                    found++;
                    dup = 1;
                    printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                           found, arr[i].sum, arr[i].a, arr[i].b,
                           arr[i + 1].a, arr[i + 1].b);
                    if (found == n) {
                        break;
                    }
                }
            } else {
                dup = 0;
            }
        }
        free(arr);

        // double the search limit if not found
        if (found < n) {
            limit = limit * 2;
        }
    }
    return 0;
}
