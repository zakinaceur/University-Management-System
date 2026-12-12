#ifndef BLOCK_H
#define BLOCK_H
#include "Dormitory.h"
#include<string>

class Block : public Dormitory
{
public:
    Block();
    Block(int , int );
    void displayBlockInfo();
private:
    char nameOfBlock;
    int numberOfFloors;
    int NumberOfRooms;
    int numberOfOccupiedRooms;
    int numberOfEmptyRooms;

};

#endif // BLOCK_H
