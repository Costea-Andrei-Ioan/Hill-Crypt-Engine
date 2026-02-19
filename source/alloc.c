#include <stdio.h>
#include <stdlib.h>
#include "alloc.h"

// dynamically alloc an int matrix (0, n - 1) (0, n - 1)
int **malloc_int_matrix_0(int n)
{
	int **mat = (int **)malloc(n * sizeof(int *));
	if (!mat) {
		fprintf(stderr, "Malloc failed!!\n");
		return NULL;
	}

	for (int i = 0; i < n; i++) {
		mat[i] = (int *)calloc(n, sizeof(int));
		if (!mat[i]) {
			fprintf(stderr, "Malloc failed!!\n");
			for (int j = 0; j < i; j++) {
				free(mat[i]);
			}
			free(mat);
			return NULL;
		}
	}

	return mat;
}

void free_matrix_0(int **mat, int n)
{
	for (int i = 0; i < n; i++) {
		free(mat[i]);
	}
	free(mat);
}
