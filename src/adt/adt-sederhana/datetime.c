#include "adt/adt-sederhana/datetime.h"
#include <stdio.h>
// Atribut dalam struct tm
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
DateTime makeTime(int date, int month, int year, int hour, int minutes)
{
    DateTime date_time;

    date_time.tm_mday = date;
    date_time.tm_mon = month - 1;
    date_time.tm_year = year - 1900;
    date_time.tm_hour = hour;
    date_time.tm_min = minutes;
    date_time.tm_sec = 0;
    date_time.tm_isdst = 0;

    mktime(&date_time);
    return date_time;
}

DateTime getTimeNow()
{
    time_t timeNow;
    DateTime *nowDateTime;

    timeNow = time(NULL);
    nowDateTime = localtime(&timeNow);
    return *nowDateTime;
}

void displayDateTime(DateTime dateTime)
{
    char buffer[100];

    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &dateTime);
    printf("Time: %s\n", buffer);
}
