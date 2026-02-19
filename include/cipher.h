#ifndef CIPHER_H
#define CIPHER_H

#include "alloc.h"

char *read_key(void);

int char_to_int(char c);

char int_to_char(int v);

int safe_mod(int x);

int inv_mod(int n);

void get_submat(int **mat, int **temp, int p, int q, int n);

int det_mat(int **mat, int n);

void mat_inv(int **mat, int **inv, int n);

void multiply_mat_vec(int **mat, int *vec, int *res, int n);

char* decrypt(char *input, char *key);

char* encrypt(char *input, char *key);

#endif
