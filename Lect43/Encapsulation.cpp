/*
LECTURE 43: 4 PILLARS OF OOPs - PILLAR 1: ENCAPSULATION

THE GOAL:
- Understand Encapsulation (Information / Data Hiding) in C++.
- Implement a Fully Encapsulated Class where all data members
  are private and accessed only through public member functions.

THE APPROACH:
- Define a 'Student' class with all data members (name, age, height)
  marked as 'private' (default access modifier in C++ classes).
- Provide public member functions (getters/setters) to read or
  safely control access to those private members.
- Demonstrate how omitting setters can make a class Read-Only.

KEY CONCEPTS:
1. Encapsulation:
   Wrapping up Data Members (State/Properties) and Functions
   (Methods/Behaviour) into a single entity (a Class).
2. Fully Encapsulated Class:
   A class in which ALL data members are marked 'private', so they
   can only be accessed within the same class.
3. Advantages of Encapsulation:
   - Data Hiding -> Increases security of sensitive data.
   - Read-Only Class -> Provide only getters (no setters) if needed.
   - Code Reusability -> Encapsulated classes are easy to reuse.
   - Unit Testing -> Makes isolated testing simpler and cleaner.
*/

#include <iostream>
#include <string>

using namespace std;

class Student {
private:
    // Private data members: cannot be accessed directly outside this class
    string name;
    int age;
    int height;

public:
    // Constructor to initialize the private data members
    Student(string name = "Unknown", int age = 0, int height = 0) {
        this->name = name;
        this->age = age;
        this->height = height;
    }

    // Getter for age (Read-Only access if no setter is provided)
    int getAge() {
        return this->age;
    }

    // Getter for name
    string getName() {
        return this->name;
    }

    // Getter for height
    int getHeight() {
        return this->height;
    }

    // Setter with validation (demonstrates controlled data modification)
    void setAge(int age) {
        if (age >= 0) {
            this->age = age;
        }
    }
};

int main() {
    Student first("Rahul", 20, 175);

    // Direct access like 'first.age' would cause a compilation error
    // because 'age' is private. We access it safely via the getter.
    cout << "Student Name:   " << first.getName() << endl;
    cout << "Student Age:    " << first.getAge() << endl;
    cout << "Student Height: " << first.getHeight() << " cm" << endl;

    first.setAge(21);
    cout << "\nUpdated Age:    " << first.getAge() << endl;
    cout << "Encapsulation is working properly!" << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Student Name:   Rahul
Student Age:    20
Student Height: 175 cm

Updated Age:    21
Encapsulation is working properly!
*/