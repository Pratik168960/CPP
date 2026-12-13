/*
LECTURE 43: TYPES OF INHERITANCE - 2. MULTILEVEL INHERITANCE

THE GOAL:
- Understand and implement Multilevel Inheritance in C++.

THE APPROACH:
- In Multilevel Inheritance, a class is derived from another derived
  class, forming a chain of inheritance across multiple levels.
- Structure:
      [     Animal     ]  (Grandparent / Base Class)
              |
              v
      [      Dog       ]  (Parent / Intermediate Class)
              |
              v
      [ GermanShepherd ]  (Child / Derived Class)
- 'Dog' publicly inherits from 'Animal'.
- 'GermanShepherd' publicly inherits from 'Dog'.
- Verify that 'GermanShepherd' automatically inherits properties and
  methods from both 'Dog' and 'Animal'.
*/

#include <iostream>

using namespace std;

// Level 1: Base Class
class Animal {
public:
    int age = 4;
    int weight = 30;

    void speak() {
        cout << "Speaking" << endl;
    }
};

// Level 2: Derived from Animal
class Dog : public Animal {
    // Publicly inherits age, weight, and speak() from Animal
};

// Level 3: Derived from Dog
class GermanShepherd : public Dog {
    // Publicly inherits everything from Dog (which includes Animal's members)
};

int main() {
    GermanShepherd g;

    // Accessing Animal's method and property through multi-level inheritance
    g.speak();
    cout << "German Shepherd's age: " << g.age << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Speaking
German Shepherd's age: 4
*/