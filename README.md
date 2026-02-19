# Hill-Crypt-Engine

## Autor
Costea Andrei Ioan

## Description
This is a command line interface (CLI) utility made in C that implements the Hill Cipher algorithm.
This project demonstrates the practical application of Linear Algebra and Modular Arithmetic in software engineering.

## Functionalities
This app encrypts or decrypts the content of a file.

It supports an extended alphabet (MOD 71):
- uppercase (`A-Z`);
- lowercase (`a-z`);
- digits (`0-9`);
- special characters (including `\n`, ` `, `.`, `,`,`!`, `?`, `-`, `(`, `)`).

The algorithm uses a prime modulus (71) to ensure a high probability of key invertability.

It uses <getopt.h> for standard Linux-style argument parsing.

The memory management uses dynamic allocation for matrices, strings and vectors with strct deallocation to ensure zero memory leaks.

## How to run
compile using the Makefile: make build

run for encryption: ./hillcli -e -i input_file_path -k key_file_path -o output_file_path

run for decrytion: ./hillcli -d -i input_file_path -k key_file_path -o output_file_path

The files in the tests folder can be used for testing.

## Technologies used
C, getopt, Makefile
