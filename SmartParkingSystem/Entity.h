#pragma once
#ifndef ENTITY_H
#define ENTITY_H
#include <string>
using namespace std;

class Entity {
protected:
    int id;

public:
    Entity(int entityId) : id(entityId) {}
    

    int getId() const { return id; }
    void setId(int entityId) { id = entityId; }

    virtual string describe() const = 0;
    virtual ~Entity() {}
};

#endif