#ifndef STUDENT_H
#define STUDENT_H
#include "Person.h"
#include <string>
class Student final : public Person
{
public:
    virtual void displayInfo() const override;
    Student(std::string, std::string, int, std::string, int, std::string);
    ~Student();
    long long   getstudentID()         const;
    std::string getstudentUniversity() const;
    int         getstudentDorm()       const;
    std::string getDormsStatus()       const;
    int         getYearOfStudy()       const;
    std::string getStudentEmail()                const;
    bool setStudentEmail(std::string email);      // returns false if invalid
    bool setStudentPassword(std::string password); // returns false if invalid
    void setStudentDorm(int maalma);
    void setDormsStatus();
    void setYearOfStudy();
    void setYearOfJoiningCampus();
    // checking functions : boolean
    bool isStudentInDorms(const Student& flenn);
    bool isStudentInRoom(const Student& flenn);
    bool isStudentInBlock(const Student& flenn);
private:
    long long   studentID;
    std::string studentUniversity;
    int         studentDorm;
    std::string status;
    int         yearOfStudy;
    int         yearOfJoiningCampus;
    std::string studentEmail; // form : ....@ensia.edu.dz ( or ) .....@nhsm.edu.dz invalid otherwise
    std::string studentPassword; // with conditions (  one capital letter , contain numbers +8 characters, invalid otherwise
    std::string studentRoom;
    std::string studentBlock;
    std::string studentDorms;
};
#endif // STUDENT_H
