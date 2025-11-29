#ifndef STRING_OPERATION_H
#define STRING_OPERATION_H

 /**
  * @brief Mengembalikan panjang dari suatu string
  * @param string
  */
int str_length(const char* string);


/**
 * @brief Menyalin elemen dari src ke dest
 * @param dest
 * @param src
 */
void str_copy(char* dest, const char* src);


#endif