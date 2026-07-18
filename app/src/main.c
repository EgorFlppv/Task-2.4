/*
 * Кастомный парсер командной строки.
 * ФИО: Филиппов Егор Ильич
 * Группа: МК-102
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "passgen.h"

static char custom_delim = '\0';

static int is_delim(char c) {
	if (custom_delim != '\0') {
        	return (c == custom_delim);
    	}
    	return (c == '=' || c == ':');
}

void parse_args(int argc, char *argv[], PassOpts *opts) {
    	// Дефолтные значения
    	opts->min_len = 8;
    	opts->max_len = 12;
    	opts->count = 1;
    	opts->alphabet = NULL;
    	opts->weights = NULL;
    	opts->weights_count = 0;
	
    	custom_delim = '\0'; // Сбрасываем перед каждым парсингом

    	// Первый проход: ищем кастомный разделитель -d
    	for (int i = 1; i < argc; i++) {
        	if (strncmp(argv[i], "-d", 2) == 0) {
            		char *val = argv[i] + 2;
            		if (*val == '=' || *val == ':') val++; 
            		if (*val == '\0' && i + 1 < argc) {
                		val = argv[++i]; 
            		}
            		if (val && strlen(val) > 0) {
                		custom_delim = val[0]; 
            		}
        	}
    	}

    	// Второй проход: парсим основные параметры с использованием нашей внешней is_delim
    	for (int i = 1; i < argc; i++) {
        	if (strncmp(argv[i], "-d", 2) == 0) {
            		char *val = argv[i] + 2;
            		if (*val == '\0' && i + 1 < argc) i++;
            		continue;
        	}

        	if (strncmp(argv[i], "-minl", 5) == 0) {
            		char *val = argv[i] + 5;
            		if (is_delim(*val)) val++; 
            		if (*val == '\0' && i + 1 < argc) val = argv[++i]; 
            		opts->min_len = atoi(val);
        	}
        	else if (strncmp(argv[i], "-maxl", 5) == 0) {
            		char *val = argv[i] + 5;
            		if (is_delim(*val)) val++; 
            		if (*val == '\0' && i + 1 < argc) val = argv[++i];
            		opts->max_len = atoi(val);
        	}
        	else if (strncmp(argv[i], "-n", 2) == 0) {
            		char *val = argv[i] + 2;
            		if (is_delim(*val)) val++;
            		if (*val == '\0' && i + 1 < argc) val = argv[++i];
            		opts->count = atoi(val);
        	}
    	}
        if (opts->min_len > opts->max_len) {
		fprintf(stderr, "Ошибка: minl не может быть больше maxl\n");
            	exit(1);
	}

}

int main(int argc, char *argv[]) {
	srand(time(NULL));
    	PassOpts opts = {0};
    	parse_args(argc, argv, &opts);

	// Тут выделяется память под алфавиты и веса (логика парсера)
    	generate_passwords(&opts);
	
	if (opts.weights) free(opts.weights);
    	if (opts.alphabet) free(opts.alphabet);

	return 0;
}
