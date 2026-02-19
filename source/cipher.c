#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "cipher.h"

#define MOD 71

// read the key for Hill Cipher. Malloc because key len is unknown
char *read_key(void)
{
	int n = 10;
	int len = 0;
	char *key = (char *)malloc(n * sizeof(char));
	if (!key) {
		fprintf(stderr, "Malloc failed!!\n");
		exit(1);
	}

	char c;
	scanf(" %c", &c);

	while (1) {
		if (len >= n - 1) {
			n *= 2;
			char *temp = (char *)realloc(key, n * sizeof(char));
			if (!temp) {
				free(key);
				exit(1);
			}
			key = temp;
		}
		key[len++] = c;

		if (scanf("%c", &c) != 1) {
			break;
		}
		if (c == ' ' || c == '\n' || c == '\t') {
			break;
		}
	}
	key[len] = '\0';

	char *f_key = (char *)realloc(key, len + 1);
	if (!f_key) {
		free(key);
		exit(1);
	}
	key = f_key;

	return key;
}

int char_to_int(char c) {
	if (isdigit(c)) return c - '0';
	if (isupper(c)) return c - 'A' + 10;
	if (islower(c)) return c - 'a' + 36;
	if (c == ' ')  return 62;
	if (c == '.')  return 63;
	if (c == ',')  return 64;
	if (c == '!')  return 65;
	if (c == '?')  return 66;
	if (c == '\n') return 67;
	if (c == '-')  return 68;
	if (c == '(')  return 69;
	if (c == ')')  return 70;
	return 62;
}

char int_to_char(int v) {
	v = safe_mod(v);
	if (v <= 9) return v + '0';
	if (v <= 35) return v - 10 + 'A';
	if (v <= 61) return v - 36 + 'a';
	if (v == 62) return ' ';
	if (v == 63) return '.';
	if (v == 64) return ',';
	if (v == 65) return '!';
	if (v == 66) return '?';
	if (v == 67) return '\n';
	if (v == 68) return '-';
	if (v == 69) return '(';
	if (v == 70) return ')';
	return ' ';
}

// solves the problem with neagtive numbers
int safe_mod(int x)
{
	return (x % MOD + MOD) % MOD;
}

// inversul modular
int inv_mod(int n)
{
	n = safe_mod(n);
	for (int i = 1; i < MOD; i++) {
		if ((n * i) % MOD == 1) {
			return i;
		}
	}

	return 0;
}

// eliminates line p and col q
void get_submat(int **mat, int **temp, int p, int q, int n)
{
	int l = 0, c = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (i != p && j != q) {
				temp[l][c++] = mat[i][j];
				if (c == n - 1) {
					c = 0;
					l++;
				}
			}
		}
	}
}

// recursive calculation of determinant
int det_mat(int **mat, int n)
{
	if (n == 1) {
		return mat[0][0];
	}

	int det = 0;
	int sign = 1;

	int **temp = malloc_int_matrix_0(n);
	if (!temp) {
		exit(1);
	}

	for (int i = 0; i < n; i++) {
		get_submat(mat, temp, 0, i, n);

		// det += semn * element * det(submat)
		int term = (sign * mat[0][i] * det_mat(temp, n - 1));
		det = safe_mod(det + term);

		sign = -sign;
	}

	for (int i = 0; i < n; i++) {
		free(temp[i]);
	}
	free(temp);

	return det;
}

// get the inverse matrix
void mat_inv(int **mat, int **inv, int n)
{
	int det = det_mat(mat, n);

	int inv_det = inv_mod(det);

	int **temp = malloc_int_matrix_0(n);
	if (!temp) {
		exit(1);
	}

	int sign;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			get_submat(mat, temp, i, j, n);

			// sign = + if (2k), - if (2k + 1)
			sign = ((i + j) % 2 == 0) ? 1 : -1;

			int val = safe_mod(sign * det_mat(temp, n - 1));

			inv[j][i] = safe_mod(val * inv_det);
		}
	}

	for (int i = 0; i < n; i++) {
		free(temp[i]);
	}
	free(temp);
}

// multiply a matrix with a vector
void multiply_mat_vec(int **mat, int *vec, int *res, int n)
{
	for (int i = 0; i < n; i++) {
		res[i] = 0;
		for (int j = 0; j < n; j++) {
			res[i] = safe_mod(res[i] + mat[i][j] * vec[j]);
		}
	}
}

// decrypts the key
char* decrypt(char *input, char *key) {
	int input_len = strlen(input);
	int mat_dim = (int)sqrt(strlen(key));
	
	char *out = (char *)malloc((input_len + 1) * sizeof(char));
	if (!out) return NULL;

	int **key_mat = malloc_int_matrix_0(mat_dim);
	int **inv_key_mat = malloc_int_matrix_0(mat_dim);
	
	int k_idx = 0;
	for (int r = 0; r < mat_dim; r++)
		for (int c = 0; c < mat_dim; c++)
			key_mat[r][c] = char_to_int(key[k_idx++]);

	mat_inv(key_mat, inv_key_mat, mat_dim);

	for (int i = 0; i < input_len; i += mat_dim) {
		int vec[mat_dim], res[mat_dim];
		
		for (int j = 0; j < mat_dim; j++)
			vec[j] = char_to_int(input[i + j]);

		multiply_mat_vec(inv_key_mat, vec, res, mat_dim);

		for (int j = 0; j < mat_dim; j++)
			out[i + j] = int_to_char(res[j]);
	}
	out[input_len] = '\0';

	free_matrix_0(key_mat, mat_dim);
	free_matrix_0(inv_key_mat, mat_dim);

	return out;
}

// encrypts the answer
char* encrypt(char *input, char *key)
{
	int input_len = strlen(input);
	int key_len = strlen(key);
	int mat_dim = (int)sqrt(key_len);

	int padding = (mat_dim - (input_len % mat_dim)) % mat_dim;
	int total_len = input_len + padding;

	char *out = (char *)malloc((total_len + 1) * sizeof(char));
	if (!out) return NULL;

	int out_indx = 0;

	int **key_mat = malloc_int_matrix_0(mat_dim);
	if (!key_mat) {
		exit(1);
	}
	int key_indx = 0;

	for (int r = 0; r < mat_dim; r++) {
		for (int c = 0; c < mat_dim; c++) {
			key_mat[r][c] = char_to_int(key[key_indx++]);
		}
	}

	for (int i = 0; i < total_len; i += mat_dim) {
		int *vec = (int *)malloc(mat_dim * sizeof(int));
		if (!vec) {
			fprintf(stderr, "Malloc failed!!\n");
			exit(1);
		}

		int *res = (int *)malloc(mat_dim * sizeof(int));
		if (!res) {
			fprintf(stderr, "Malloc failed!!\n");
			exit(1);
		}

		for (int j = 0; j < mat_dim; j++) {
			if (i + j < input_len) {
				vec[j] = char_to_int(input[i + j]);
			} else {
				vec[j] = char_to_int('.');
			}
		}

		multiply_mat_vec(key_mat, vec, res, mat_dim);

		for (int j = 0; j < mat_dim; j++) {
			out[out_indx++] = int_to_char(res[j]);
		}

		free(vec);
		free(res);
	}
	out[out_indx] = '\0';
	free_matrix_0(key_mat, mat_dim);

	return out;
}
