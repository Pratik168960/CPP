/*
LECTURE 43: TYPES OF INHERITANCE - 1. SINGLE INHERITANCE

THE GOAL:
- Understand and implement Single Inheritance in C++.

THE APPROACH:
- In Single Inheritance, one Child Class (Derived Class) inherits
  properties and behaviors from a single Parent Class (Base Class).
- Structure:
      [ Animal ]  (Parent / Base Class)
          |
          v
      [  Dog   ]  (Child / Derived Class)
- Create a Parent Class 'Animal' with data members (age, weight)
  and a member function speak().
- Create a Child Class 'Dog' that publicly inherits from 'Animal'.
- Instantiate a 'Dog' object and verify that it can directly use
  both the properties and methods of 'Animal'.
*/

#include <iostream>

using namespace std;

// Parent Class (Base Class)
class Animal {
public:
    int age = 5;
    int weight = 20;

    void speak() {
        cout << "Speaking" << endl;
    }
};

// Child Class (Derived Class) inheriting from a single Parent Class
class Dog : public Animal {
    // Inherits age, weight, and speak() publicly from Animal
};

int main() {
    Dog d;

    // Accessing inherited method and property from Animal
    d.speak();
    cout << "Dog's age: " << d.age << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Speaking
Dog's age: 5
*/