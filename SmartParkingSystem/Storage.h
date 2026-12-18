#pragma once
#ifndef STORAGE_H
#define STORAGE_H
#include <string>
using namespace std;

class Storage {
public:
    
    virtual bool save(const string& filename) const = 0;
    virtual bool load(const string& filename) = 0;
    virtual ~Storage() {}
};

#endif