/* File: mesinkar.c */
/* Implementasi Mesin Karakter */

#include "utils/mesin/mesinkarakter.h"
#include <stdio.h>

char currentChar;
int inputMode;
boolean EOP;
boolean isInQuote;

static FILE *pita;
static FILE *pitaFile;
static char *pitaString;
static int stringIndex;

int retval;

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
    isInQuote = false;
    inputMode = FILE_INPUT;
    pitaFile = file;
    ADV();
}

void ADV()
{
    if (inputMode == USER_INPUT)
    {
        retval = fscanf(pita, "%c", &currentChar);
        EOP = (currentChar == MARK);
        if (EOP && pita != NULL){
            fclose(pita);
        }
        
    }else if (inputMode == FILE_INPUT){
        retval = fscanf(pitaFile, "%c", &currentChar);
        if (retval == -1){
            currentChar = MARK;
        }
        if (currentChar == '"')isInQuote = !isInQuote;
        EOP = (currentChar == MARK);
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
