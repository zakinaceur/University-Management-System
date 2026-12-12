#ifndef UNIVERSITY_H
#define UNIVERSITY_H
#include <string>
#include <vector>
#include <array>
#include <set>
#include <map>
#include "Student.h"
class University
{
public :
    University(); // will have the map ( names of the universities )
    void addStudent();

private :
    struct sortStudentsAlgo {
        bool operator()(const Student* a, const Student* b) const {
            if (a->getYearOfStudy() != b->getYearOfStudy())
                return a->getYearOfStudy() < b->getYearOfStudy();
            return a->getfamilyName() < b->getfamilyName();
        }
    };
    std::array<std::vector<Student*> , 5> studenstByYear; //  this array include every student depending on years -> index + 1 = year
    std::multiset<Student* , sortStudentsAlgo> sortedStudents;
    std::map<std::string , std::string> schoolsNames;
    //passwords :
    const std::string ENSIAPassWord = "";
    const std::string NHSMPassWord = "";
    const std::string NHASTPassWord = ":";
    const std::string NHSNNPassWord = "";
    const std::string NHSCSPassWord = "";
    // these passwords will be used later in the login page for access as admin for the school





};

#endif // UNIVERSITY_H



//include payment system with one card for restau
