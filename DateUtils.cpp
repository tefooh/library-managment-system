#include "DateUtils.h"

bool isLeapYear(int year) {
    // Standard leap year rules: divisible by 4, but not by 100 unless by 400.
    if (year % 400 == 0) return true;
    if (year % 100 == 0) return false;
    return year % 4 == 0;
}

int daysInMonth(int year, int month) {
    // Return the number of days for a given month (1-based month)
    if (month == 1) return 31;
    if (month == 2) return isLeapYear(year) ? 29 : 28;
    if (month == 3) return 31;
    if (month == 4) return 30;
    if (month == 5) return 31;
    if (month == 6) return 30;
    if (month == 7) return 31;
    if (month == 8) return 31;
    if (month == 9) return 30;
    if (month == 10) return 31;
    if (month == 11) return 30;
    if (month == 12) return 31;
    return 0;
}

bool isValidDate(const Date& d) {
    // Basic validation of year/month/day ranges
    if (d.year < 1) return false;
    if (d.month < 1 || d.month > 12) return false;
    if (d.day < 1) return false;
    return d.day <= daysInMonth(d.year, d.month);
}

bool dateLess(const Date& a, const Date& b) {
    // Compare dates lexicographically: year, month, day
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day < b.day;
}

Date addDays(Date d, int days) {
    // Increment a date by a small positive number of days.
    // This simple loop is easy to understand and correct for learning.
    while (days > 0) {
        int dim = daysInMonth(d.year, d.month);
        if (d.day + days <= dim) {
            d.day += days;
            break;
        }

        days -= (dim - d.day + 1);
        d.day = 1;
        d.month += 1;

        if (d.month > 12) {
            d.month = 1;
            d.year += 1;
        }
    }
    return d;
}

std::string dateToString(const Date& d) {
    // Format YYYY-MM-DD with leading zeros for month/day
    std::string monthText = (d.month < 10 ? "0" : "") + std::to_string(d.month);
    std::string dayText = (d.day < 10 ? "0" : "") + std::to_string(d.day);
    return std::to_string(d.year) + "-" + monthText + "-" + dayText;
}
