#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <array>
#include <string>
#include "RestaurantMenu.h"
#include "json.hpp"

class Restaurant
{
public:
    Restaurant();
    explicit Restaurant(std::string name);

    std::string getName() const;
    void setName(const std::string &name);

    RestaurantMenu &getMenu();
    const RestaurantMenu &getMenu() const;

    int getMealsServed(MealType type) const;
    void addMealsServed(MealType type, int count = 1);
    void resetMealsServed();

    bool isPublished() const;
    void setPublished(bool published);
    const RestaurantMenu &getPreviousMenu() const;
    void setPreviousMenu(const RestaurantMenu &menu);

    bool isOpenNow() const;
    std::string getOpenStatus() const;

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    std::string m_name;
    RestaurantMenu m_menu;
    RestaurantMenu m_previousMenu;
    bool m_published = false;
    std::array<int, RestaurantMenu::MealCount> m_mealsServedToday;
};

#endif // RESTAURANT_H
