/*
Библиотека генерации паролей.
ФИО: Филиппов Егор Ильич
Группа: МК-102
*/
#ifndef PASSGEN_H
#define PASSGEN_H

#include <stdbool.h>

#define MAX_ALPHABET_SIZE 256

typedef struct {
    char symbol;
    double weight;
} CharWeight;

typedef enum {
    ALPHABET_LOWERCASE = 1,
    ALPHABET_UPPERCASE = 2,
    ALPHABET_DIGITS = 4,
    ALPHABET_SPECIAL = 8
} AlphabetType;

typedef struct {
    int min_len;
    int max_len;
    int count;
    char* alphabet;
    int alphabet_size;
    CharWeight* weights;
    int weights_count;
    char custom_delim;
    bool use_custom_delim;
    bool replace_delim;
    bool has_min_len;
    bool has_max_len;
    bool has_count;
    bool has_alphabet;
    bool has_weights;
} PassOpts;

void generate_passwords(const PassOpts* opts);
void init_default_options(PassOpts* opts);
bool validate_options(PassOpts* opts);
void parse_args(int argc, char* argv[], PassOpts* opts);
void free_options(PassOpts* opts);
char* build_alphabet_from_flags(int flags, int* size);

#endif