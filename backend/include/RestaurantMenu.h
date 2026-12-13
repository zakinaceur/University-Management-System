#ifndef RESTAURANTMENU_H
#define RESTAURANTMENU_H

#include <array>
#include <string>
#include <vector>
#include "json.hpp"

enum class MealType {
    Breakfast = 0,
    Lunch = 1,
    Dinner = 2
};

struct Meal {
    std::string name;
    std::string startTime;
    std::string endTime;
    std::vector<std::string> items;
    std::string note;

    bool isEmpty() const;
};

class RestaurantMenu
{
public:
    static constexpr int DayCount = 7;
    static constexpr int MealCount = 3;

    RestaurantMenu();

    void setMeal(int dayIndex, MealType type, const Meal &meal);
    const Meal &getMeal(int dayIndex, MealType type) const;
    std::array<Meal, MealCount> getMealsForDay(int dayIndex) const;

    static bool isValidDay(int dayIndex);
    static std::string getDayName(int dayIndex);
    static std::string getMealName(MealType type);
    static int mealIndex(MealType type);

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    void initializeDefaults();

    // index 0 = Monday, 6 = Sunday
    std::array<std::array<Meal, MealCount>, DayCount> m_week;
};

#endif // RESTAURANTMENU_H
