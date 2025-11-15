#include <stdio.h>
#include "../../header/utils/Mesin/mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks(){
    while (currentChar == BLANK)
    {
        ADV();
    }
}

void STARTWORD(int inputMode, char* stringInput, FILE *fileInput){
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
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD(){
    IgnoreBlanks();
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
        IgnoreBlanks();
    }
}

void CopyWord(){
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK)
    {
        if (currentWord.Length < NMax)
        {
            currentWord.TabWord[currentWord.Length++] = currentChar;
            ADV();
        }
        else
            break;
    }
}
