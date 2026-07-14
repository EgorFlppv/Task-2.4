/*
 * Логика генератора.
 * ФИО: Филиппов Егор Ильич
 * Группа: МК-102
 */
#include "passgen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Выбор символа по вероятности
static char get_char_by_weight(CharWeight *weights, int count) {
	double r = (double)rand() / RAND_MAX; 
    	double cumulative = 0.0;
    
    	for (int i = 0; i < count; i++) {
        	cumulative += weights[i].weight;
        	if (r <= cumulative) return weights[i].symbol;
    	}
    	return weights[count - 1].symbol;
}

void generate_passwords(const PassOpts *opts) {
	for (int i = 0; i < opts->count; i++) {
        	// Случайная длина между min и max
        	int len = opts->min_len + rand() % (opts->max_len - opts->min_len + 1);
        
        	for (int j = 0; j < len; j++) {
            		if (opts->weights_count > 0) {
                		// Берем с учетом веса
                		putchar(get_char_by_weight(opts->weights, opts->weights_count));
            		}
			else if (opts->alphabet != NULL) {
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
