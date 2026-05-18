#ifndef DATE_UTILS_H
#define DATE_UTILS_H

#include <string>
#include "Models.h"

// Small date utility functions used by the project.
// They are kept simple and readable so beginners can follow the logic.
bool isLeapYear(int year);
int daysInMonth(int year, int month);
bool isValidDate(const Date& d);
bool dateLess(const Date& a, const Date& b);
Date addDays(Date d, int days);
std::string dateToString(const Date& d);

#endif
