#include "timeutil.h"
#include <ctime>
#include <sstream>
#include <iomanip>

// ── private helper ────────────────────────────────────────────────────────────

void Time::fetchSystemTime() {
    std::time_t t   = std::time(nullptr);
    std::tm*    now = std::localtime(&t);

    m_hour   = now->tm_hour;
    m_minute = now->tm_min;
    m_second = now->tm_sec;
    m_day    = now->tm_mday;
    m_month  = now->tm_mon  + 1;   // tm_mon is 0-based
    m_year   = now->tm_year + 1900; // tm_year is years since 1900
}

// ── constructors ──────────────────────────────────────────────────────────────

Time::Time() {
    fetchSystemTime();
}

Time::Time(int hour, int min, int sec)
    : m_hour(hour), m_minute(min), m_second(sec) {
    // still grab date from system
    std::time_t t   = std::time(nullptr);
    std::tm*    now = std::localtime(&t);
    m_day   = now->tm_mday;
    m_month = now->tm_mon  + 1;
    m_year  = now->tm_year + 1900;
}
int Time::getHour()   const { return m_hour;   }
int Time::getMinute() const { return m_minute; }
int Time::getSecond() const { return m_second; }
int Time::getDay()   const { return m_day;   }
int Time::getMonth() const { return m_month; }
int Time::getYear()  const { return m_year;  }
std::string Time::toString() const {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << m_hour   << ":"
        << std::setw(2) << std::setfill('0') << m_minute << ":"
        << std::setw(2) << std::setfill('0') << m_second;
    return oss.str();
}

std::string Time::toDateString() const {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << m_day    << "/"
        << std::setw(2) << std::setfill('0') << m_month  << "/"
        << m_year;
    return oss.str();
}

std::string Time::toFullString() const {
    return toDateString() + " " + toString();
}
void Time::update() {
    fetchSystemTime();
}

bool Time::isBreakfastTime() const {
    return m_hour >= 7 && m_hour < 9;
}

bool Time::isLunchTime() const {
    return m_hour >= 11 && m_hour < 13;
}

bool Time::isDinnerTime() const {
    return m_hour >= 18 && m_hour < 20;
}

int Time::getWeekDay() const {
    // Use the stored date, not "now", so a manually built Time is consistent.
    std::tm value{};
    value.tm_year = m_year - 1900;
    value.tm_mon = m_month - 1;
    value.tm_mday = m_day;
    value.tm_hour = 12; // avoid DST issues around midnight
    value.tm_isdst = -1;

    std::time_t timestamp = std::mktime(&value);
    if (timestamp == static_cast<std::time_t>(-1)) {
        return 0;
    }

    std::tm *normalized = std::localtime(&timestamp);
    // tm_wday: 0 = Sunday ... 6 = Saturday. Convert to 0 = Monday ... 6 = Sunday.
    return (normalized->tm_wday + 6) % 7;
}

// ── static factory ────────────────────────────────────────────────────────────

Time Time::now() {
    return Time();  // default constructor already grabs current time
}
