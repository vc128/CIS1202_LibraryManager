//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#ifndef ENTITY_H
#define ENTITY_H

#include <string>
using namespace std;

class Entity {
public:
    int ID;
    string Name;

    Entity() {}
    virtual void display() const = 0; // Pure virtual function
};

#endif // ENTITY_H
