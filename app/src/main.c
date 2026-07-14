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

void parse_args(int argc, char *argv[], PassOpts *opts) {
	// Дефолтные значения
    	opts->min_len = 8;
    	opts->max_len = 12;
    	opts->count = 1;
    	opts->alphabet = NULL;
    	opts->weights = NULL;
    	opts->weights_count = 0;
}

int main(int argc, char *argv[]) {
	return 0;
}
