/*
 * Библиотека генерации паролей.
 * ФИО: Филиппов Егор Ильич
 * Группа: МК-102
 */
#ifndef PASSGEN_H
#define PASSGEN_H

// Структура символа с его весом
typedef struct {
	char symbol;
    	double weight;
} CharWeight;

typedef struct {
    	int min_len;
    	int max_len;
    	int count;
    	char *alphabet;
    	CharWeight *weights; // Массив вероятностей
    	int weights_count;
} PassOpts;

void generate_passwords(const PassOpts *opts);

#endif
