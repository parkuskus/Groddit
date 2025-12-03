#ifndef DATE_TIME_H
#define DATE_TIME_H

#include <time.h>
#define DateTime struct tm 

//Atribut dalam struct tm
/**
struct tm {
    int tm_sec;   // detik (0–60, 60 untuk leap second)
    int tm_min;   // menit (0–59)
    int tm_hour;  // jam (0–23)
    int tm_mday;  // hari dalam bulan (1–31)
    int tm_mon;   // bulan (0–11, Januari = 0)
    int tm_year;  // tahun sejak 1900
    int tm_wday;  // hari dalam minggu (0–6, Minggu = 0)
    int tm_yday;  // hari dalam tahun (0–365)
    int tm_isdst; // daylight saving time flag
};
*/

//=== KONSTRUKTOR ===
/**
 * @brief Menghasilkan tipe bentukan waktu dari parameter fungsi.
 * Fungsi ini akan banyak digunakan untuk mengubah data konfigurasi menjad tipe bentukan DateTime
 * @param date tanggal range 1-31
 * @param mounth bulan range 0-11
 * @param year dimasukkan sesuai tahun saat ini
 * @param hour jam range 0-23
 * @param minutes menit range 0-59
 * 
 * @note karena pada contoh database tidak diberikan keterangan detik, isdst, tm_sec, akan diatur menjadi 0
 * Validitas DateTime dipastikan melalui fungsi mktime()
 */
DateTime makeTime(int date, int month, int year, int hour, int minutes);

//=== OPERASI-OPERASI ===
/**
 * @brief Mencatat waktu lokal saat ini 
 * @return Menghasilkan tipe bentukan DateTime
 */
DateTime getTimeNow();

/**
 * @brief Menampilkan format waktu YYYY-MM-DD HH:MM
 * @param dateTime tipe bentukan DateTime
 */
void displayDateTime(DateTime dateTime);

#endif