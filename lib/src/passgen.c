/*
 * Логика генератора.
 * ФИО: Филиппов Егор Ильич
 * Группа: МК-102
 */
#include "passgen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generate_passwords(const PassOpts *opts) {
	for (int i = 0; i < opts->count; i++) {
        	// Случайная длина между min и max
        	int len = opts->min_len + rand() % (opts->max_len - opts->min_len + 1);
        
        	for (int j = 0; j < len; j++) {
            		if (opts->alphabet != NULL) {
                		// Равномерное распределение по переданному алфавиту
                		putchar(opts->alphabet[rand() % strlen(opts->alphabet)]);
            		}
			else {
                		putchar('a' + (rand() % 26)); // Фолбэк
            		}
        	}
        	putchar('\n');
    	}
}
