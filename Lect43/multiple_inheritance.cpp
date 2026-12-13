/*
LECTURE 43: TYPES OF INHERITANCE - 3. MULTIPLE INHERITANCE

THE GOAL:
- Understand and implement Multiple Inheritance in C++.

THE APPROACH:
- In Multiple Inheritance, a single Child Class inherits properties
  and methods from TWO OR MORE Parent Classes simultaneously.
- Structure:
      [ Animal ]       [ Human ]
           \               /
            \             /
             v           v
              [ Hybrid ]
- Syntax:
  class Child : public Parent1, public Parent2 { ... };
- Create class 'Animal' with bark() and class 'Human' with speak().
- Create class 'Hybrid' inheriting publicly from both 'Animal' and 'Human'.
- Verify that a 'Hybrid' object can call both bark() and speak().
*/

#include <iostream>
#include <string>

using namespace std;

// First Parent Class
class Animal {
public:
    int age;
    int weight;

    void bark() {
        cout << "Barking" << endl;
    }
};

// Second Parent Class
class Human {
public:
    string color;

    void speak() {
        cout << "Speaking" << endl;
    }
};

// Child Class inheriting from BOTH Animal and Human
class Hybrid : public Animal, public Human {
    // Inherits bark() from Animal and speak() from Human
};

int main() {
    Hybrid obj1;

    // Calling functions inherited from both Parent classes
    obj1.speak();
    obj1.bark();

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Speaking
Barking
*/