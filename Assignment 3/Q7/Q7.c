/*
 * ============================================================================
 * File Name    : Q7.c
 * Author       : Rameez Ahmed
 * Date Created : 11/25/2026
 * Course       : Programming Fundamentals Theory (CS1002)
 * Lab / Task   : Assignment 3
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PROP_AREA 0
#define PROP_PERIMETER 1
#define PROP_DISTANCE 2

typedef struct {
    int type; 
    double x;
    double y;
} Dot;

typedef struct {
    int type; 
    double x1, y1;
    double x2, y2;
} Line;

double calculateProperty(void *shapePtr, int propertyType) {
    int type;
    Dot *d;
    Line *l;
    double dx, dy;

    if (shapePtr == NULL) {
        return 0.0;
    }

    type = *(int *)shapePtr;

    if (type == 0) {
        d = (Dot *)shapePtr;
        if (propertyType == PROP_DISTANCE) {
            return sqrt((d->x * d->x) + (d->y * d->y));
        }
        return 0.0;
    } else if (type == 1) {
        l = (Line *)shapePtr;
        if (propertyType == PROP_PERIMETER) {
            dx = l->x2 - l->x1;
            dy = l->y2 - l->y1;
            return sqrt((dx * dx) + (dy * dy));
        } else if (propertyType == PROP_DISTANCE) {
            return sqrt((l->x1 * l->x1) + (l->y1 * l->y1));
        }
        return 0.0;
    }

    return 0.0;
}

// > 0 means counterclockwise turn, < 0 means clockwise, 0 means collinear
double crossProduct(Dot p, Dot q, Dot r) {
    return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);
}

//helper function to pick farther point if points are collinear
double distSq(Dot p, Dot q) {
    double dx = q.x - p.x;
    double dy = q.y - p.y;
    return (dx * dx) + (dy * dy);
}

// Computes convex hull edges using gift wrappign
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    int leftmost, p, q, i, k, nextIdx;
    double val;
    Dot *hullVerts;
    Line *edges;

    if (n < 3) {
        *hullEdgeCount = 0;
        return NULL;
    }

    //find left most point
    leftmost = 0;
    for (i = 1; i < n; i++) {
        if (points[i].x < points[leftmost].x ||
           (points[i].x == points[leftmost].x && points[i].y < points[leftmost].y)) {
            leftmost = i;
        }
    }

    hullVerts = (Dot *)malloc(n * sizeof(Dot));
    if (hullVerts == NULL) {
        *hullEdgeCount = 0;
        return NULL;
    }

    p = leftmost;
    k = 0;
    //wraps around the outer boundary until returning to leftmost point
    do {
        hullVerts[k] = points[p];
        k++;

        q = (p + 1) % n;
        for (i = 0; i < n; i++) {
            val = crossProduct(points[p], points[i], points[q]);
            if (val > 0 || (val == 0 && distSq(points[p], points[i]) > distSq(points[p], points[q]))) {
                q = i;
            }
        }

        p = q;
    } while (p != leftmost && k < n);

    // Build dynamic array of line structs
    edges = (Line *)malloc(k * sizeof(Line));
    if (edges == NULL) {
        free(hullVerts);
        *hullEdgeCount = 0;
        return NULL;
    }

    for (i = 0; i < k; i++) {
        nextIdx = (i + 1) % k;
        edges[i].type = 1;
        edges[i].x1 = hullVerts[i].x;
        edges[i].y1 = hullVerts[i].y;
        edges[i].x2 = hullVerts[nextIdx].x;
        edges[i].y2 = hullVerts[nextIdx].y;
    }

    free(hullVerts);
    *hullEdgeCount = k;
    return edges;
}

int main() {
    FILE *fp;
    int n, i, hullEdgeCount;
    Dot *points;
    Line *hullEdges;
    double edgeLen, totalPerimeter;


    fp = fopen("points.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open points.txt\n");
        return 1;
    }
    //read number of points
    if (fscanf(fp, "%d", &n) != 1 || n < 3) {
        printf("Error: Invalid number of points in points.txt\n");
        fclose(fp);
        return 1;
    }

    // Dynamically allocate array of dot structs
    points = (Dot *)malloc(n * sizeof(Dot));
    if (points == NULL) {
        printf("Error: Memory allocation failed.\n");
        fclose(fp);
        return 1;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y) != 2) {
            printf("Error: Failed to read coordinates at line %d\n", i + 2);
            free(points);
            fclose(fp);
            return 1;
        }
        points[i].type = 0;
    }
    fclose(fp);

    //computing convex hull edges
    hullEdges = computeConvexHull(points, n, &hullEdgeCount);
    if (hullEdges == NULL || hullEdgeCount == 0) {
        printf("Error: Could not compute convex hull.\n");
        free(points);
        return 1;
    }

    //prints each edge and perimeter
    totalPerimeter = 0.0;
    printf("Convex Hull Edges (%d edges):\n", hullEdgeCount);
    for (i = 0; i < hullEdgeCount; i++) {
        edgeLen = calculateProperty(&hullEdges[i], PROP_PERIMETER);
        totalPerimeter += edgeLen;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f) | Length = %.4f\n",
               i + 1, hullEdges[i].x1, hullEdges[i].y1,
               hullEdges[i].x2, hullEdges[i].y2, edgeLen);
    }

    printf("Total Convex Hull Perimeter: %.4f\n", totalPerimeter);

	//cleaning dynamic memory
    free(hullEdges);
    free(points);

    return 0;
}
