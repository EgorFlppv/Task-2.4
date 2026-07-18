/*
Основной файл приложения.
ФИО: Филиппов Егор Ильич
Группа: МК-102
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "passgen.h"

static char* my_strdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char* res = (char*)malloc(len);
    if (res) memcpy(res, s, len);
    return res;
}

static char* get_arg_value(char* arg, int* i, int argc, char** argv) {
    char* sep = strchr(arg, '=');
    char* sep2 = strchr(arg, ':');
    char* first_sep = NULL;
    if (sep && sep2) first_sep = (sep < sep2) ? sep : sep2;
    else if (sep) first_sep = sep;
    else if (sep2) first_sep = sep2;

    if (first_sep) {
        if (strlen(first_sep) > 1) {
            return first_sep + 1;
        }
        else {
            if (*i + 1 < argc && argv[*i + 1][0] != '-') {
                (*i)++;
                return argv[*i];
            }
            return "";
        }
    }
    else {
        if (*i + 1 < argc && argv[*i + 1][0] != '-') {
            (*i)++;
            return argv[*i];
        }
        return NULL;
    }
}

void parse_args(int argc, char* argv[], PassOpts* opts) {
    init_default_options(opts);
    int i = 1;

    while (i < argc) {
        char* arg = argv[i];
        if (!arg || !*arg) { i++; continue; }
        if (arg[0] != '-') {
            fprintf(stderr, "Ошибка: неизвестный аргумент '%s'\n", arg);
            exit(1);
        }

        if (strncmp(arg, "-minl", 5) == 0) {
            if (opts->has_min_len) { fprintf(stderr, "Ошибка: -minl указан несколько раз\n"); exit(1); }
            char* val = get_arg_value(arg, &i, argc, argv);
            if (!val) { fprintf(stderr, "Ошибка: отсутствует значение для -minl\n"); exit(1); }
            opts->min_len = atoi(val);
            opts->has_min_len = true;
        }
        else if (strncmp(arg, "-maxl", 5) == 0) {
            if (opts->has_max_len) { fprintf(stderr, "Ошибка: -maxl указан несколько раз\n"); exit(1); }
            char* val = get_arg_value(arg, &i, argc, argv);
            if (!val) { fprintf(stderr, "Ошибка: отсутствует значение для -maxl\n"); exit(1); }
            opts->max_len = atoi(val);
            opts->has_max_len = true;
        }
        else if (strncmp(arg, "-n", 2) == 0 && (arg[2] == '\0' || arg[2] == '=' || arg[2] == ':')) {
            if (opts->has_count) { fprintf(stderr, "Ошибка: -n указан несколько раз\n"); exit(1); }
            char* val = get_arg_value(arg, &i, argc, argv);
            if (!val) { fprintf(stderr, "Ошибка: отсутствует значение для -n\n"); exit(1); }
            opts->count = atoi(val);
            opts->has_count = true;
        }
        else if (strncmp(arg, "-a", 2) == 0 && (arg[2] == '\0' || arg[2] == '=' || arg[2] == ':')) {
            if (opts->has_alphabet) { fprintf(stderr, "Ошибка: -a указан несколько раз\n"); exit(1); }
            char* val = get_arg_value(arg, &i, argc, argv);
            if (!val) { fprintf(stderr, "Ошибка: отсутствует значение для -a\n"); exit(1); }
            opts->alphabet = my_strdup(val);
            opts->alphabet_size = strlen(val);
            opts->has_alphabet = true;
        }
        else if (strncmp(arg, "-C", 2) == 0 && (arg[2] == '\0' || arg[2] == '=' || arg[2] == ':')) {
            if (opts->has_alphabet) { fprintf(stderr, "Ошибка: -C указан несколько раз или конфликтует с -a\n"); exit(1); }
            char* val = get_arg_value(arg, &i, argc, argv);
            if (!val) { fprintf(stderr, "Ошибка: отсутствует значение для -C\n"); exit(1); }
            int flags = 0;
            for (int j = 0; val[j]; j++) {
                if (val[j] == 'a') flags |= ALPHABET_LOWERCASE;
                else if (val[j] == 'A') flags |= ALPHABET_UPPERCASE;
                else if (val[j] == 'D') flags |= ALPHABET_DIGITS;
                else if (val[j] == 'S') flags |= ALPHABET_SPECIAL;
                else { fprintf(stderr, "Ошибка: неизвестный символ '%c' в -C\n", val[j]); exit(1); }
            }
            opts->alphabet = build_alphabet_from_flags(flags, &opts->alphabet_size);
            opts->has_alphabet = true;
        }
        else if (strncmp(arg, "-p", 2) == 0 && (arg[2] == '\0' || arg[2] == '=' || arg[2] == ':')) {
            if (opts->has_weights) { fprintf(stderr, "Ошибка: -p указан несколько раз\n"); exit(1); }
            char* val = get_arg_value(arg, &i, argc, argv);
            if (!val) { fprintf(stderr, "Ошибка: отсутствует значение для -p\n"); exit(1); }

            char* val_copy = my_strdup(val);
            char* token = strtok(val_copy, ",");
            int count = 0;
            double temp_weights[256];

            while (token != NULL && count < 256) {
                char* endptr;
                double w = strtod(token, &endptr);
                if (*endptr != '\0' || w < 0.0 || w > 1.0) {
                    fprintf(stderr, "Ошибка: некорректная вероятность '%s'\n", token);
                    free(val_copy); exit(1);
                }
                temp_weights[count++] = w;
                token = strtok(NULL, ",");
            }
            free(val_copy);

            opts->weights_count = count;
            opts->weights = (CharWeight*)malloc(count * sizeof(CharWeight));
            for (int j = 0; j < count; j++) {
                opts->weights[j].weight = temp_weights[j];
                opts->weights[j].symbol = '\0';
            }
            opts->has_weights = true;
        }
        else if (strncmp(arg, "-d", 2) == 0 || strncmp(arg, "-D", 2) == 0) {
            bool is_D = (arg[1] == 'D');
            if (strlen(arg) == 2) {
                if (i + 1 < argc && argv[i + 1][0] != '-') {
                    i++;
                    opts->custom_delim = argv[i][0];
                }
                else {
                    fprintf(stderr, "Ошибка: отсутствует значение для -%c\n", is_D ? 'D' : 'd');
                    exit(1);
                }
            }
            else if (arg[2] == '=' || arg[2] == ':') {
                if (strlen(arg) == 3) opts->custom_delim = arg[2];
                else opts->custom_delim = arg[3];
            }
            else {
                opts->custom_delim = arg[2];
            }
            opts->use_custom_delim = true;
            if (is_D) opts->replace_delim = true;
        }
        else {
            fprintf(stderr, "Ошибка: неизвестная опция '%s'\n", arg);
            exit(1);
        }
        i++;
    }

    // Если веса заданы, но алфавит нет, используем стандартный алфавит.
    // Веса будут применены к первым N символам этого алфавита (остальные получат вес 0).
    if (!opts->has_alphabet) {
        opts->alphabet = my_strdup("abcdefghijklmnopqrstuvwxyz");
        opts->alphabet_size = 26;
    }

    if (opts->has_weights) {
        for (int j = 0; j < opts->weights_count && j < opts->alphabet_size; j++) {
            opts->weights[j].symbol = opts->alphabet[j];
        }
        if (opts->weights_count > opts->alphabet_size) {
            fprintf(stderr, "Ошибка: количество весов превышает размер алфавита\n");
            exit(1);
        }
    }

    if (!validate_options(opts)) {
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    PassOpts opts;
    parse_args(argc, argv, &opts);
    generate_passwords(&opts);
    free_options(&opts);
    return 0;
}