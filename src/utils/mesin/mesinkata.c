#include <stdio.h>
#include "utils/mesin/mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks()
{
    if (inputMode == USER_INPUT || inputMode == STRING_INPUT){
        while ( currentChar == BLANK ||
                currentChar == '\n' || 
                currentChar == '\r' || 
                currentChar == '\t')
        {
            ADV();
        }
    }else{
        //FILE_INPUT
        while ( currentChar == ',' || 
                currentChar == '\n' || 
                currentChar == '\r' || 
                currentChar == '\t' ||
                currentChar == '"'  ||
                currentChar == BLANK )
        {
            ADV();
        }
    }
}

void STARTWORD(int inputMode, char *stringInput, FILE *fileInput)
{
    switch (inputMode)
    {
    case 0:
        START();
        break;
    case 1:
        STARTFromStrings(stringInput);
        break;
    case 2:
        STARTFromFile(fileInput);
        break;

    default:
        break;
    }

    IgnoreBlanks();
    if (EOP)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD()
{
    IgnoreBlanks();
    if (EOP)
    {
        EndWord = true;
    }
    else
    {
        CopyWord();
        IgnoreBlanks();
    }
}

void CopyWord()
{
    currentWord.Length = 0;
    if (inputMode == USER_INPUT || inputMode == STRING_INPUT){
        while ( currentChar != BLANK && 
                currentChar != MARK && 
                currentChar != '\n' && 
                currentChar != '\r')
        {
            if (currentWord.Length < NMax)
            {
                currentWord.TabWord[currentWord.Length++] = currentChar;
            }
            ADV();
        }
    }else {
        //inputMode == FILE_INPUT
        if (!isInQuote){
            while ( currentChar != '\n' && 
                    currentChar != ',' && 
                    currentChar != '"' && 
                    currentChar != '\r'&&
                    currentChar != MARK){
                if (currentWord.Length < NMax)
                {
                    currentWord.TabWord[currentWord.Length++] = currentChar;
                }
                ADV();
            }
        }else{//inQuote
            while ( currentChar != MARK &&
                    currentChar != '"'){
                if (currentWord.Length < NMax){
                    currentWord.TabWord[currentWord.Length++] = currentChar;
                }
                ADV();
            }
        }
    }
    currentWord.TabWord[currentWord.Length] = '\0';
}
