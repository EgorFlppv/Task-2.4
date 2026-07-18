/*
Логика генератора.
ФИО: Филиппов Егор Ильич
Группа: МК-102
*/
#include "passgen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char* build_alphabet_from_flags(int flags, int* size) {
    static char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
    static char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static char digits[] = "0123456789";
    static char special[] = "!@#$%^&*()_+-=[]{}|;:,.<>?";

    char* alphabet = (char*)malloc(256);
    if (!alphabet) return NULL;

    int pos = 0;
    if (flags & ALPHABET_LOWERCASE) {
        for (int i = 0; lowercase[i]; i++) alphabet[pos++] = lowercase[i];
    }
    if (flags & ALPHABET_UPPERCASE) {
        for (int i = 0; uppercase[i]; i++) alphabet[pos++] = uppercase[i];
    }
    if (flags & ALPHABET_DIGITS) {
        for (int i = 0; digits[i]; i++) alphabet[pos++] = digits[i];
    }
    if (flags & ALPHABET_SPECIAL) {
        for (int i = 0; special[i]; i++) alphabet[pos++] = special[i];
    }

    alphabet[pos] = '\0';
    *size = pos;
    return alphabet;
}

void init_default_options(PassOpts* opts) {
    // По умолчанию: 1 пароль длиной ровно 8 
    opts->min_len = 8;
    opts->max_len = 8;
    opts->count = 1;
    opts->alphabet = NULL;
    opts->alphabet_size = 0;
    opts->weights = NULL;
    opts->weights_count = 0;
    opts->custom_delim = '\0';
    opts->use_custom_delim = false;
    opts->replace_delim = false;
    opts->has_min_len = false;
    opts->has_max_len = false;
    opts->has_count = false;
    opts->has_alphabet = false;
    opts->has_weights = false;
}

bool validate_options(PassOpts* opts) {
    if (opts->min_len <= 0) { fprintf(stderr, "Ошибка: минимальная длина должна быть > 0\n"); return false; }
    if (opts->max_len <= 0) { fprintf(stderr, "Ошибка: максимальная длина должна быть > 0\n"); return false; }
    if (opts->min_len > opts->max_len) { fprintf(stderr, "Ошибка: minl не может быть больше maxl\n"); return false; }
    if (opts->count <= 0) { fprintf(stderr, "Ошибка: количество паролей должно быть > 0\n"); return false; }

    if (opts->weights_count > 0) {
        double sum = 0.0;
        for (int i = 0; i < opts->weights_count; i++) {
            if (opts->weights[i].weight < 0.0 || opts->weights[i].weight > 1.0) {
                fprintf(stderr, "Ошибка: вероятность должна быть в диапазоне [0, 1]\n");
                return false;
            }
            sum += opts->weights[i].weight;
        }
        if (sum > 1.0 + 1e-6) {
            fprintf(stderr, "Ошибка: сумма вероятностей не может превышать 1\n");
            return false;
        }
    }
    return true;
}

void free_options(PassOpts* opts) {
    if (opts->alphabet) { free(opts->alphabet); opts->alphabet = NULL; }
    if (opts->weights) { free(opts->weights); opts->weights = NULL; }
    opts->weights_count = 0;
}

void generate_passwords(const PassOpts* opts) {
    for (int i = 0; i < opts->count; i++) {
        int len = opts->min_len + rand() % (opts->max_len - opts->min_len + 1);
        for (int j = 0; j < len; j++) {
            if (opts->weights_count > 0) {
                double r = (double)rand() / RAND_MAX;
                double cumulative = 0.0;
                char chosen = opts->alphabet[0]; // Fallback
                for (int k = 0; k < opts->weights_count; k++) {
                    cumulative += opts->weights[k].weight;
                    if (r <= cumulative) {
                        chosen = opts->weights[k].symbol;
                        break;
                    }
                }
                putchar(chosen);
            }
            else {
                putchar(opts->alphabet[rand() % opts->alphabet_size]);
            }
        }
        putchar('\n');
    }
}