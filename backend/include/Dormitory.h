#ifndef DORMITORY_H
#define DORMITORY_H
#include "University.h"
#include <string>
#include <vector>
class Dormitory : public University
{
public :
    Dormitory();
    void displayAdminInfo();
    void setDormitoryName();
private:
    int dormitoryNumber;
    std::string dormitoryName; // constructed from Maalma + dormitoryNumber
    int totalNumberOfRooms;
    int NumberOfBlocks;
    std::vector<Student*> studentInDormitory;
    int numberOfStudentsInDorms;
};

#endif // DORMITORY_H
