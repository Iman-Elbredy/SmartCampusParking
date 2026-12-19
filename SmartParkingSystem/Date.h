#ifndef DATE_H
#define DATE_H

#include <ctime>

struct Date
{
    int day;
    int month;
    int year;

    bool isBefore(Date other) const
    {
        if (year != other.year)
            return year < other.year;
        if (month != other.month)
            return month < other.month;
        return day < other.day;
    }

    static Date today()
    {
        time_t now = time(0);
        tm current;
#ifdef _MSC_VER
        localtime_s(&current, &now);
#else
        current = *localtime(&now);
#endif

        Date date;
        date.day = current.tm_mday;
        date.month = current.tm_mon + 1;
        date.year = current.tm_year + 1900;

        return date;
    }
};

#endif
