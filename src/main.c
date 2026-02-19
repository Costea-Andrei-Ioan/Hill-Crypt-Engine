#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include "alloc.h"
#include "cipher.h"

char* read_file(const char* filename)
{
	FILE* f = fopen(filename, "r");
	if (!f) {
		fprintf(stderr, "Error opening file!!\n");
		return NULL;
	}
	fseek(f, 0, SEEK_END);
	long size = ftell(f);
	fseek(f, 0, SEEK_SET);

	char* content = malloc(size + 1);
	if (content) {
		fread(content, 1, size, f);
		content[size] = '\0';
	}
	fclose(f);
	return content;
}

int main(int argc, char *argv[])
{
	int opt;
	char *input_file = NULL, *output_file = NULL, *key_file = NULL;
	int mode = 0;

	while((opt = getopt(argc, argv, "edi:k:o:")) != -1) {
		switch (opt) {
			case 'e':
			mode = 1;
			break;

			case 'd':
			mode = 2;
			break;

			case 'i':
			input_file = optarg;
			break;

			case 'k':
			key_file = optarg;
			break;

			case 'o':
			output_file = optarg;
			break;

			default:
			fprintf(stderr, "Usage: %s [-e|-d] -i input -k key -o output\n", argv[0]);
			return 1;
		}
	}

	if (!mode || !input_file || !key_file || !output_file) {
		fprintf(stderr, "Missing arguments! Use -e or -d, and specify -i, -k, -o.\n");
		return 1;
	}

	char *input = read_file(input_file);
	if (!input) {
		return 1;
	}

	char *key = read_file(key_file);
	if (!key) {
		return 1;
	}

	char *result = NULL;

	if (input && key) {
		if (mode == 1) {
			result = encrypt(input, key);

			if (!result) {
				fprintf(stderr, "Malloc failed!!\n");
				free(input);
				free(key);
				return 1;
			}
		} else if (mode == 2) {
			result = decrypt(input, key);

			if (!result) {
				fprintf(stderr, "Malloc failed!!\n");
				free(input);
				free(key);
				return 1;
			}
		}

		if (result) {
			FILE *out = fopen(output_file, "w");
			if (!out) {
				fprintf(stderr, "Error opening file!!\n");
				free(input);
				free(key);
				return 1;
			}

			fprintf(out, "%s", result);
			fclose(out);
			printf("Output saved to %s\n", output_file);
		}
		free(result);
		free(input);
		free(key);
	}

	return 0;
}
