#include "services/SeedData.h"

#include <QDateTime>
#include <QRandomGenerator>
#include <QStringList>

#include "University.h"

namespace
{
std::string str(const QString &text) { return text.toStdString(); }

Meal meal(const char *name, const char *start, const char *end, const QString &items)
{
    Meal result{name, start, end, {}, ""};
    for (const QString &item : items.split(", ")) {
        result.items.push_back(str(item));
    }
    return result;
}

// Monday first, like RestaurantMenu.
RestaurantMenu weekMenu(int shift)
{
    const char *lunches[7] = {
        "Lentils, Grilled chicken, Salad", "Chorba, Rice with beef, Yogurt",
        "Vegetable soup, Roast chicken, Fruit", "Rechta, Salad, Water",
        "Harira, Fish and rice, Fruit", "Chorba, Meat couscous, Fruit",
        "Chorba, Chicken couscous, Seasonal fruit, Water"};
    const char *dinners[7] = {
        "Chorba, Omelette, Bread, Fruit", "Pasta, Green salad, Yogurt",
        "Lentil soup, Cheese gratin, Tea", "Rice, Vegetables, Yogurt",
        "Vegetable soup, Pizza, Tea", "Tuna salad, Potato gratin, Fruit",
        "Vegetable soup, Tuna pasta, Yogurt, Mint tea"};

    RestaurantMenu menu;
    for (int day = 0; day < RestaurantMenu::DayCount; ++day) {
        const int source = (day + shift) % 7;
        menu.setMeal(day, MealType::Breakfast,
                     meal("Breakfast", "07:00", "09:00", "Bread, Butter, Jam, Coffee, Milk"));
        menu.setMeal(day, MealType::Lunch, meal("Lunch", "12:00", "14:00", lunches[source]));
        menu.setMeal(day, MealType::Dinner, meal("Dinner", "19:00", "21:00", dinners[source]));
    }
    return menu;
}

struct Named {
    long long id;
    const char *first;
    const char *family;
    const char *email;
    const char *gender;
    int year;
    int dormitory; // 0 = unassigned
    const char *block;
    const char *room;
    bool pending;
};
}

namespace seed
{
void fill(University &university, const QDate &today)
{
    university = University("ENSIA");
    QRandomGenerator random(2026);
    const QString checkIn = QStringLiteral("01/09/%1")
                                .arg(today.month() >= 9 ? today.year() : today.year() - 1);

    const char *addresses[4] = {"Sidi Abdellah, north campus", "Sidi Abdellah, east gate",
                                "Sidi Abdellah, library side", "Sidi Abdellah, sports field"};
    for (int d = 0; d < 4; ++d) {
        const QString letter(QChar('A' + d));
        Dormitory dormitory(d + 1, str("Dormitory " + letter), addresses[d]);
        for (int b = 0; b < 4; ++b) {
            Block block(str(QString(QChar('A' + b))));
            for (int floor = 1; floor <= 4; ++floor) {
                for (int number = 1; number <= 5; ++number) {
                    block.addRoom(Room(std::to_string(floor * 100 + number), floor, 4));
                }
            }
            dormitory.addBlock(block);
        }
        Restaurant &restaurant = dormitory.getRestaurant();
        restaurant.setName(str("Restaurant " + letter));
        restaurant.getMenu() = weekMenu(0);
        restaurant.setPreviousMenu(weekMenu(3));
        restaurant.setPublished(true);
        university.addDormitory(dormitory);
    }

    auto checkInFor = [&](long long id, bool pending) {
        university.findStudent(id)->setCheckInDate(
            str(pending ? today.addDays(14).toString("dd/MM/yyyy") : checkIn));
    };

    const Named named[] = {
        {202600001, "Yasmine", "Benali", "y.benali", "Female", 1, 1, "B", "204", false},
        {202500014, "Mohamed Amine", "Cherif", "ma.cherif", "Male", 2, 2, "A", "102", false},
        {202400103, "Lina", "Haddad", "l.haddad", "Female", 3, 1, "B", "204", false},
        {202600002, "Youcef", "Boudiaf", "y.boudiaf", "Male", 1, 3, "A", "301", true},
        {202500027, "Sara", "Mansouri", "s.mansouri", "Female", 2, 1, "B", "204", false},
        {202400118, "Karim", "Belkacem", "k.belkacem", "Male", 3, 0, "", "", false},
        {202600015, "Nour El Houda", "Saidi", "n.saidi", "Female", 1, 2, "B", "205", false},
        {202300087, "Rania", "Bouzid", "r.bouzid", "Female", 4, 3, "A", "103", false},
        {202600021, "Amina", "Khelifi", "a.khelifi", "Female", 1, 4, "A", "402", true},
        {202500064, "Sofiane", "Meziane", "s.meziane", "Male", 2, 1, "A", "101", false},
    };
    for (const Named &n : named) {
        const BirthDate birth = n.id == 202600001
            ? BirthDate{14, 3, 2007}
            : BirthDate{1 + int(n.id % 28), 1 + int(n.id % 12), 2008 - n.year};
        university.addStudent(Student(n.id, n.first, n.family, birth, n.gender, "Algerian",
                                      "ENSIA", n.year,
                                      str(QString(n.email) + "@ensia.edu.dz")));
        if (n.dormitory > 0) {
            university.assignStudentToRoom(n.id, n.dormitory, n.block, n.room);
            checkInFor(n.id, n.pending);
        }
    }

    // A few rooms closed for repairs.
    const struct { int dormitory; const char *block; const char *room; } closed[] = {
        {1, "B", "203"}, {1, "C", "303"}, {2, "D", "401"}, {3, "B", "105"}, {4, "C", "203"}};
    for (const auto &c : closed) {
        if (Room *room = university.findDormitory(c.dormitory)->findRoom(c.block, c.room)) {
            room->setUnderMaintenance(true);
        }
    }

    // Fill the rest until each dormitory reaches its target occupancy.
    const QStringList first{"Amine", "Imane", "Walid", "Meriem", "Anis", "Fatima", "Riad",
                            "Ines", "Mehdi", "Hadjer", "Zakaria", "Asma", "Nassim", "Chaima",
                            "Islam", "Radia", "Oussama", "Selma", "Bilal", "Dounia"};
    const QStringList family{"Amrani", "Brahimi", "Charef", "Djebbar", "Ferhat", "Guerroudj",
                             "Hamidi", "Kaci", "Lounis", "Mebarki", "Nait", "Ouali", "Rahmani",
                             "Slimani", "Taleb", "Yahiaoui", "Zerrouki", "Belaid", "Cherfaoui",
                             "Mokhtari", "Aissaoui", "Benkhaled", "Larbi"};
    const char *universities[5] = {"ENSIA", "NHSM", "NHAST", "NHSNN", "NHSCS"};
    const int target[4] = {86, 92, 81, 78};
    int sequence = 200;
    int person = 0;

    for (int d = 0; d < 4; ++d) {
        Dormitory *dormitory = university.findDormitory(d + 1);
        const int wanted = dormitory->getTotalCapacity() * target[d] / 100;
        while (dormitory->getOccupiedBeds() < wanted) {
            const auto &blocks = dormitory->getBlocks();
            const auto &block = blocks[random.bounded(int(blocks.size()))];
            const auto &room = block.getRooms()[random.bounded(block.getRoomCount())];
            // Room 204 of block B stays as the design shows it.
            const bool reserved = d == 0 && block.getName() == "B" && room.getNumber() == "204";
            if (reserved || room.getAvailableBeds() == 0) {
                continue;
            }
            const QString given = first[person % first.size()];
            const QString last = family[(person * 7 + person / 20) % family.size()];
            const int year = 1 + random.bounded(4);
            const long long id = (today.year() - year + 1) * 100000LL + (++sequence);
            ++person;
            university.addStudent(Student(
                id, str(given), str(last),
                BirthDate{1 + random.bounded(28), 1 + random.bounded(12), today.year() - 18 - year},
                person % 2 ? "Male" : "Female", "Algerian", universities[random.bounded(5)], year,
                str(QStringLiteral("%1.%2%3@ensia.edu.dz")
                        .arg(given.left(1).toLower(), last.toLower()).arg(sequence))));
            university.assignStudentToRoom(id, d + 1, block.getName(), room.getNumber());
            checkInFor(id, random.bounded(40) == 0);
        }
    }

    // Meal counts for the last seven days (sample data: the app has no till).
    const int totals[7] = {1310, 1275, 1342, 1198, 860, 905, 932};
    for (int i = 0; i < 7; ++i) {
        const int total = totals[i];
        const std::array<int, 3> served = i == 6
            ? std::array<int, 3>{412, 520, 0}
            : std::array<int, 3>{total * 30 / 100, total * 42 / 100,
                                 total - total * 30 / 100 - total * 42 / 100};
        university.setMealsServed(str(today.addDays(i - 6).toString(Qt::ISODate)), served);
    }

    const qint64 now = QDateTime::currentSecsSinceEpoch();
    // Sentence and values are kept apart (unit separator) so they can be translated.
    university.addActivity("%1 was removed from Room %2\x1F" "Karim BELKACEM\x1F" "105",
                           now - 26 * 3600);
    university.addActivity("Room %1 marked as under maintenance\x1F" "303", now - 3 * 3600);
    university.addActivity("%1 was added as a student\x1F" "Mohamed Amine CHERIF", now - 3600);
    university.addActivity("Menu for %1 updated\x1F" "Dormitory B", now - 32 * 60);
    university.addActivity("%1 was assigned to Room %2\x1F" "Yasmine BENALI\x1F" "204",
                           now - 5 * 60);
}
}
