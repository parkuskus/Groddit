/* File: mesinkar.c */
/* Implementasi Mesin Karakter */

#include "utils/mesin/mesinkarakter.h"
#include <stdio.h>

char currentChar;
int inputMode;
boolean EOP;

static FILE *pita;
static char *pitaString;
static int retval;
static int stringIndex;

void START()
{
    inputMode = USER_INPUT;
    pita = stdin;
    ADV();
}

void STARTFromStrings(char *string)
{
    inputMode = STRING_INPUT;
    pitaString = string;
    stringIndex = 0;
    ADV();
}

void STARTFromFile(FILE *file)
{
    inputMode = FILE_INPUT;
    pita = file;
    ADV();
}

void ADV()
{
    if (inputMode == USER_INPUT || inputMode == FILE_INPUT)
    {
        retval = fscanf(pita, "%c", &currentChar);
        EOP = (currentChar == MARK);
        if (EOP)
        {
            if (inputMode == FILE_INPUT && pita != NULL)
            {
                fclose(pita);
            }
        }
    }
    else
    { // inputMode == STRING_INPUT
        currentChar = pitaString[stringIndex];
        if (currentChar == '\0')
        {
            currentChar = MARK;
        }
        else
        {
            stringIndex++;
        }
        EOP = (currentChar == MARK);
    }
}
