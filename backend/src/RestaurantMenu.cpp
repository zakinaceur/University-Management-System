#include "RestaurantMenu.h"
#include <algorithm>

bool Meal::isEmpty() const
{
    return name.empty() && items.empty();
}

RestaurantMenu::RestaurantMenu()
{
    initializeDefaults();
}

void RestaurantMenu::initializeDefaults()
{
    for (int day = 0; day < DayCount; ++day) {
        m_week[day][0] = Meal{"Breakfast", "07:00", "09:00", {}, ""};
        m_week[day][1] = Meal{"Lunch", "12:00", "14:00", {}, ""};
        m_week[day][2] = Meal{"Dinner", "19:00", "21:00", {}, ""};
    }
}

bool RestaurantMenu::isValidDay(int dayIndex)
{
    return dayIndex >= 0 && dayIndex < DayCount;
}

int RestaurantMenu::mealIndex(MealType type)
{
    return static_cast<int>(type);
}

std::string RestaurantMenu::getDayName(int dayIndex)
{
    static const char *names[DayCount] = {
        "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };
    if (!isValidDay(dayIndex)) {
        return "";
    }
    return names[dayIndex];
}

std::string RestaurantMenu::getMealName(MealType type)
{
    switch (type) {
    case MealType::Breakfast: return "Breakfast";
    case MealType::Lunch:     return "Lunch";
    case MealType::Dinner:    return "Dinner";
    }
    return "";
}

void RestaurantMenu::setMeal(int dayIndex, MealType type, const Meal &meal)
{
    if (!isValidDay(dayIndex)) {
        return;
    }
    m_week[dayIndex][mealIndex(type)] = meal;
}

const Meal &RestaurantMenu::getMeal(int dayIndex, MealType type) const
{
    const int day = isValidDay(dayIndex) ? dayIndex : 0;
    return m_week[day][mealIndex(type)];
}

std::array<Meal, RestaurantMenu::MealCount> RestaurantMenu::getMealsForDay(int dayIndex) const
{
    const int day = isValidDay(dayIndex) ? dayIndex : 0;
    return m_week[day];
}

nlohmann::json RestaurantMenu::toJson() const
{
    nlohmann::json week = nlohmann::json::array();
    for (int day = 0; day < DayCount; ++day) {
        nlohmann::json meals = nlohmann::json::array();
        for (int meal = 0; meal < MealCount; ++meal) {
            const Meal &current = m_week[day][meal];
            meals.push_back({
                {"name", current.name},
                {"startTime", current.startTime},
                {"endTime", current.endTime},
                {"items", current.items},
                {"note", current.note}
            });
        }
        week.push_back(meals);
    }
    return week;
}

void RestaurantMenu::fromJson(const nlohmann::json &data)
{
    initializeDefaults();

    if (!data.is_array()) {
        return;
    }

    const int days = std::min(static_cast<int>(data.size()), DayCount);
    for (int day = 0; day < days; ++day) {
        const auto &meals = data[day];
        if (!meals.is_array()) {
            continue;
        }

        const int count = std::min(static_cast<int>(meals.size()), MealCount);
        for (int meal = 0; meal < count; ++meal) {
            const auto &mealData = meals[meal];
            if (!mealData.is_object()) {
                continue;
            }

            Meal parsed;
            parsed.name = mealData.value("name", m_week[day][meal].name);
            parsed.startTime = mealData.value("startTime", m_week[day][meal].startTime);
            parsed.endTime = mealData.value("endTime", m_week[day][meal].endTime);
            parsed.note = mealData.value("note", "");

            if (mealData.contains("items") && mealData["items"].is_array()) {
                for (const auto &item : mealData["items"]) {
                    if (item.is_string()) {
                        parsed.items.push_back(item.get<std::string>());
                    }
                }
            }
            m_week[day][meal] = parsed;
        }
    }
}
