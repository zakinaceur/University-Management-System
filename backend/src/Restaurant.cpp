#include "Restaurant.h"
#include "timeutil.h"

Restaurant::Restaurant()
    : Restaurant("Restaurant")
{
}

Restaurant::Restaurant(std::string name)
    : m_name(std::move(name)),
      m_mealsServedToday{0, 0, 0}
{
}

std::string Restaurant::getName() const { return m_name; }
void Restaurant::setName(const std::string &name) { m_name = name; }

RestaurantMenu &Restaurant::getMenu() { return m_menu; }
const RestaurantMenu &Restaurant::getMenu() const { return m_menu; }

int Restaurant::getMealsServed(MealType type) const
{
    return m_mealsServedToday[RestaurantMenu::mealIndex(type)];
}

void Restaurant::addMealsServed(MealType type, int count)
{
    if (count <= 0) {
        return;
    }
    m_mealsServedToday[RestaurantMenu::mealIndex(type)] += count;
}

void Restaurant::resetMealsServed()
{
    m_mealsServedToday = {0, 0, 0};
}

bool Restaurant::isPublished() const { return m_published; }
void Restaurant::setPublished(bool published) { m_published = published; }
const RestaurantMenu &Restaurant::getPreviousMenu() const { return m_previousMenu; }
void Restaurant::setPreviousMenu(const RestaurantMenu &menu) { m_previousMenu = menu; }

bool Restaurant::isOpenNow() const
{
    const Time now = Time::now();
    return now.isBreakfastTime() || now.isLunchTime() || now.isDinnerTime();
}

std::string Restaurant::getOpenStatus() const
{
    return isOpenNow() ? "Open now" : "Closed";
}

nlohmann::json Restaurant::toJson() const
{
    nlohmann::json data;
    data["name"] = m_name;
    data["menu"] = m_menu.toJson();
    data["previousMenu"] = m_previousMenu.toJson();
    data["published"] = m_published;
    data["mealsServedToday"] = m_mealsServedToday;
    return data;
}

void Restaurant::fromJson(const nlohmann::json &data)
{
    m_name = data.value("name", "Restaurant");
    m_mealsServedToday = {0, 0, 0};
    m_published = data.value("published", false);
    m_previousMenu = RestaurantMenu();
    if (data.contains("previousMenu")) {
        m_previousMenu.fromJson(data["previousMenu"]);
    }

    if (data.contains("menu")) {
        m_menu.fromJson(data["menu"]);
    } else {
        m_menu = RestaurantMenu();
    }

    if (data.contains("mealsServedToday") && data["mealsServedToday"].is_array()) {
        const auto &served = data["mealsServedToday"];
        for (int i = 0; i < RestaurantMenu::MealCount && i < static_cast<int>(served.size()); ++i) {
            if (served[i].is_number_integer()) {
                m_mealsServedToday[i] = served[i].get<int>();
            }
        }
    }
}
