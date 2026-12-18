#pragma once
#ifndef USERSTORAGE_H
#define USERSTORAGE_H

#include "Storage.h"
#include "User.h"
#include "Student.h"
#include "Faculty.h"
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

class UserStorage : public Storage {
private:
    vector<User*>& users;

public:
    UserStorage(vector<User*>& userList) : users(userList) {}

    bool save(const string& filename) const override {
        ofstream file(filename);
        if (!file.is_open()) return false;

        for (const User* u : users) {
            if (const Student* s = dynamic_cast<const Student*>(u)) {
                file << "Student," << s->getUserId() << "," << s->getName() << ","
                    << s->getEmail() << "," << s->getStudentIdNumber() << "\n";
            }
            else if (const Faculty* f = dynamic_cast<const Faculty*>(u)) {
                file << "Faculty," << f->getUserId() << "," << f->getName() << ","
                    << f->getEmail() << "," << f->getDepartment() << "\n";
            }
        }
        file.close();
        return true;
    }

    bool load(const string& filename) override {
        ifstream file(filename);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string role, idStr, name, email, extra;

            getline(ss, role, ',');
            getline(ss, idStr, ',');
            getline(ss, name, ',');
            getline(ss, email, ',');
            getline(ss, extra, ',');

            int id = stoi(idStr);
            if (role == "Student") {
                users.push_back(new Student(id, name, email, "default123", extra));
            }
            else if (role == "Faculty") {
                users.push_back(new Faculty(id, name, email, "default123", extra));
            }
        }
        file.close();
        return true;
    }
};

#endif