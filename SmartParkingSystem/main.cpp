#include "UserController.h"
#include "ConsoleView.h"
#include "Student.h"
#include "Faculty.h"
#include "TestUsers.h"

int main() {
    ConsoleView console;
    console.show("     Smart Campus Parking System    ");

    UserController userController;

    Student* s1 = new Student(1, "std", "std@uni.edu", "pass123", "20258888");
    Faculty* f1 = new Faculty(2, "Eng. Doaa", "doaa@uni.edu", "admin99", "CS");
    Student* dup = new Student(3, "Duplicate", "std@uni.edu", "pass456", "20259999");

    userController.registerUser(s1);
    userController.registerUser(f1);
    userController.registerUser(dup);
    delete dup;

    User* loggedIn = userController.login("std@uni.edu", "pass123");
    if (loggedIn) {
        userController.showUserProfile(*loggedIn);
    }

    userController.login("std@uni.edu", "wrongpass");

    runUserTests();

    return 0;
}