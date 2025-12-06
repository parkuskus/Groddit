#ifndef ASCII_H
#define ASCII_H

#include <stdio.h>
#include <stdlib.h>

// ANSI Color Codes
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define DIM         "\033[2m"

#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"
#define PORANGE     "\033[38;5;208m"
#define BG_ORANGE   "\033[48;5;208m"

#define BG_BLUE     "\033[44m"
#define BG_MAGENTA  "\033[45m"

void title();
void seperatorLine();
void systemClear();

#endif