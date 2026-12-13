#ifndef TIMEUTIL_H
#define TIMEUTIL_H

#include <string>

class Time {
public:
    Time();                              // captures current time on creation
    Time(int hour, int min, int sec);    // manual construction

    int getHour()   const;
    int getMinute() const;
    int getSecond() const;

    std::string toString()     const;    // "14:35:07"
    std::string toDateString() const;    // "09/05/2026"
    std::string toFullString() const;    // "09/05/2026 14:35:07"

    void update();                       // refresh to current time

    bool isBreakfastTime() const;        // 07:00 - 09:00
    bool isLunchTime()     const;        // 11:00 - 13:00
    bool isDinnerTime()    const;        // 18:00 - 20:00

    static Time now();                   // static factory: current time
    int getDay()   const;
    int getMonth() const;
    int getYear()  const;
    int getWeekDay() const;              // 0 = Monday, 6 = Sunday

private:
    int m_hour;
    int m_minute;
    int m_second;
    int m_day;
    int m_month;
    int m_year;

    void fetchSystemTime();
};

#endif // TIMEUTIL_H
