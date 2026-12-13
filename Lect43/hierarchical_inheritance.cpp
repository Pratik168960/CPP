/*
LECTURE 43: TYPES OF INHERITANCE - 4. HIERARCHICAL INHERITANCE

THE GOAL:
- Understand and implement Hierarchical Inheritance in C++.

THE APPROACH:
- In Hierarchical Inheritance, ONE Parent Class serves as the base
  class for MORE THAN ONE Child Class (tree-like hierarchy).
- Structure:
              [ A ]
             /     \
            v       v
          [ B ]   [ C ]
- Class 'A' defines func1().
- Class 'B' inherits from 'A' and adds func2().
- Class 'C' inherits from 'A' and adds func3().
- Notice:
  - Object of 'A' can access: func1()
  - Object of 'B' can access: func1(), func2()
  - Object of 'C' can access: func1(), func3() (CANNOT access func2())
*/

#include <iostream>

using namespace std;

// Single Parent Class
class A {
public:
    void func1() {
        cout << "Inside Function 1" << endl;
    }
};

// First Child Class inheriting from A
class B : public A {
public:
    void func2() {
        cout << "Inside Function 2" << endl;
    }
};

// Second Child Class inheriting from A
class C : public A {
public:
    void func3() {
        cout << "Inside Function 3" << endl;
    }
};

int main() {
    cout << "--- Object of Class A ---" << endl;
    A object1;
    object1.func1();

    cout << "\n--- Object of Class B ---" << endl;
    B object2;
    object2.func1();
    object2.func2();

    cout << "\n--- Object of Class C ---" << endl;
    C object3;
    object3.func1();
    // object3.func2(); // ERROR: Class C has no relation to Class B
    object3.func3();

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- Object of Class A ---
Inside Function 1

--- Object of Class B ---
Inside Function 1
Inside Function 2

--- Object of Class C ---
Inside Function 1
Inside Function 3
*/