/*
 * ============================================================================
 * File Name    : Q2.c
 * Author       : Rameez Ahmed
 * Date Created : 11/26/2026
 * Course       : Programming Fundamentals Theory (CS1002)
 * Lab / Task   : Assignment 3
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    float *data;
    float **rows;
    float ***sheets;
    int n;
} Volume3D;

Volume3D allocateVolume(int n) {
    Volume3D vol;
    int z, y;

    vol.n = n;
    vol.data = (float *)calloc((size_t)n * n * n, sizeof(float));
    vol.rows = (float **)malloc((size_t)n * n * sizeof(float *));
    vol.sheets = (float ***)malloc((size_t)n * sizeof(float **));

    if (vol.data == NULL || vol.rows == NULL || vol.sheets == NULL) {
        free(vol.data);
        free(vol.rows);
        free(vol.sheets);
        vol.data = NULL;
        vol.rows = NULL;
        vol.sheets = NULL;
        return vol;
    }

    for (z = 0; z < n; z++) {
        vol.sheets[z] = &vol.rows[z * n];
        for (y = 0; y < n; y++) {
            vol.rows[z * n + y] = &vol.data[(z * n + y) * n];
        }
    }

    return vol;
}

//function frees all mapped pointers and 1d blocks of 3d volume
void freeVolume(Volume3D *vol) {
    if (vol == NULL) {
        return;
    }
    free(vol->sheets);
    free(vol->rows);
    free(vol->data);
    vol->sheets = NULL;
    vol->rows = NULL;
    vol->data = NULL;
}

void fft1D(float *real, float *imag, int n) {
    int i, j, k, step, halfStep, m;
    float tempRe, tempIm, angle, wRe, wIm, uRe, uIm, tRe, tIm;
    float *outRe, *outIm;

    // Check if n is a power of 2. if not, compute exact 1D DFT directly
    if ((n & (n - 1)) != 0) {
        outRe = (float *)calloc(n, sizeof(float));
        outIm = (float *)calloc(n, sizeof(float));
        if (outRe == NULL || outIm == NULL) {
            free(outRe);
            free(outIm);
            return;
        }
        for (k = 0; k < n; k++) {
            for (m = 0; m < n; m++) {
                angle = (float)(-2.0 * M_PI * k * m / n);
                wRe = (float)cos(angle);
                wIm = (float)sin(angle);
                outRe[k] += real[m] * wRe - imag[m] * wIm;
                outIm[k] += real[m] * wIm + imag[m] * wRe;
            }
        }
        for (k = 0; k < n; k++) {
            real[k] = outRe[k];
            imag[k] = outIm[k];
        }
        free(outRe);
        free(outIm);
        return;
    }
    //bit reversal permutation
    j = 0;
    for (i = 0; i < n; i++) {
        if (i < j) {
            tempRe = real[i];
            real[i] = real[j];
            real[j] = tempRe;

            tempIm = imag[i];
            imag[i] = imag[j];
            imag[j] = tempIm;
        }
        m = n >> 1;
        while (m >= 1 && j >= m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }

    for (step = 2; step <= n; step <<= 1) {
        halfStep = step >> 1;
        for (m = 0; m < halfStep; m++) {
            angle = (float)(-2.0 * M_PI * m / step);
            wRe = (float)cos(angle);
            wIm = (float)sin(angle);

            for (i = m; i < n; i += step) {
                j = i + halfStep;
                tRe = wRe * real[j] - wIm * imag[j];
                tIm = wRe * imag[j] + wIm * real[j];

                uRe = real[i];
                uIm = imag[i];

                real[i] = uRe + tRe;
                imag[i] = uIm + tIm;
                real[j] = uRe - tRe;
                imag[j] = uIm - tIm;
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int n) {
    int i, j;
    float *col_real;
    float *col_imag;

   
    for (i = 0; i < n; i++) {
        fft1D(real_sheet[i], imag_sheet[i], n);
    }

    col_real = (float *)malloc(n * sizeof(float));
    col_imag = (float *)malloc(n * sizeof(float));
    if (col_real == NULL || col_imag == NULL) {
        free(col_real);
        free(col_imag);
        return;
    }

    for (j = 0; j < n; j++) {
        for (i = 0; i < n; i++) {
            col_real[i] = real_sheet[i][j];
            col_imag[i] = imag_sheet[i][j];
        }

        fft1D(col_real, col_imag, n);

        for (i = 0; i < n; i++) {
            real_sheet[i][j] = col_real[i];
            imag_sheet[i][j] = col_imag[i];
        }
    }

    free(col_real);
    free(col_imag);
}

int main() {
    FILE *fp;
    int n, x, y, z;
    float mag;
    Volume3D origReal, origImag;
    Volume3D transReal, transImag;

    fp = fopen("grid3d.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open grid3d.txt\n");
        return 1;
    }

    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        printf("Error: Invalid dimension N in grid3d.txt\n");
        fclose(fp);
        return 1;
    }

    //Allocate original 3D volume
    origReal = allocateVolume(n);
    origImag = allocateVolume(n);
    if (origReal.data == NULL || origImag.data == NULL) {
        printf("Error: Memory allocation failed.\n");
        freeVolume(&origReal);
        freeVolume(&origImag);
        fclose(fp);
        return 1;
    }

    //read N^3 floatingpoint values into the spatial grid
    for (z = 0; z < n; z++) {
        for (y = 0; y < n; y++) {
            for (x = 0; x < n; x++) {
                if (fscanf(fp, "%f", &origReal.sheets[z][y][x]) != 1) {
                    printf("Error: Failed reading grid data.\n");
                    freeVolume(&origReal);
                    freeVolume(&origImag);
                    fclose(fp);
                    return 1;
                }
                origImag.sheets[z][y][x] = 0.0f;
            }
        }
    }
    fclose(fp);

    for (z = 0; z < n; z++) {
        fft2D(origReal.sheets[z], origImag.sheets[z], n);
    }

    transReal = allocateVolume(n);
    transImag = allocateVolume(n);
    if (transReal.data == NULL || transImag.data == NULL) {
        printf("Error: Memory allocation failed for transposed volume.\n");
        freeVolume(&origReal);
        freeVolume(&origImag);
        freeVolume(&transReal);
        freeVolume(&transImag);
        return 1;
    }

    for (z = 0; z < n; z++) {
        for (y = 0; y < n; y++) {
            for (x = 0; x < n; x++) {
                transReal.sheets[z][y][x] = origReal.sheets[x][y][z];
                transImag.sheets[z][y][x] = origImag.sheets[x][y][z];
            }
        }
    }

    for (z = 0; z < n; z++) {
        for (y = 0; y < n; y++) {
            fft1D(transReal.sheets[z][y], transImag.sheets[z][y], n);
        }
    }

    // print magnitude of the final transformed frequency spectrum slice
    printf("Final 3D-FFT Magnitude Spectrum Slice (z = 0):\n");
    for (y = 0; y < n; y++) {
        for (x = 0; x < n; x++) {
            mag = (float)sqrt((transReal.sheets[0][y][x] * transReal.sheets[0][y][x]) +
                              (transImag.sheets[0][y][x] * transImag.sheets[0][y][x]));
            printf("%8.4f ", mag);
        }
        printf("\n");
    }

    freeVolume(&origReal);
    freeVolume(&origImag);
    freeVolume(&transReal);
    freeVolume(&transImag);

    return 0;
}
