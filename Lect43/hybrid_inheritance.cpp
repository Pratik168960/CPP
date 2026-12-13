/*
LECTURE 43 (HW): TYPES OF INHERITANCE - 5. HYBRID INHERITANCE

THE GOAL:
- Understand and implement Hybrid Inheritance in C++.

THE APPROACH:
- Hybrid Inheritance is a combination of MORE THAN ONE type of
  inheritance in the same class hierarchy.
- Structure (Combines Hierarchical + Multiple Inheritance):
            [ A ]         [ D ]
           /     \        /
          v       v      v
        [ B ]      [ C ]
  - Hierarchical part: Class A is inherited by both Class B and Class C.
  - Multiple part:     Class C inherits from both Class A and Class D.
- Verify that:
  - Object of B can access members of A and B.
  - Object of C can access members of A, D, and C.
*/

#include <iostream>

using namespace std;

// Base Class 1
class A {
public:
    void funcA() {
        cout << "Inside Class A" << endl;
    }
};

// Base Class 2
class D {
public:
    void funcD() {
        cout << "Inside Class D" << endl;
    }
};

// Hierarchical Inheritance: B inherits from A
class B : public A {
public:
    void funcB() {
        cout << "Inside Class B" << endl;
    }
};

// Multiple + Hierarchical Inheritance: C inherits from both A and D
class C : public A, public D {
public:
    void funcC() {
        cout << "Inside Class C" << endl;
    }
};

int main() {
    cout << "--- Object of Class B (inherits A) ---" << endl;
    B objB;
    objB.funcA();
    objB.funcB();

    cout << "\n--- Object of Class C (inherits A and D) ---" << endl;
    C objC;
    objC.funcA();
    objC.funcD();
    objC.funcC();

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- Object of Class B (inherits A) ---
Inside Class A
Inside Class B

--- Object of Class C (inherits A and D) ---
Inside Class A
Inside Class D
Inside Class C
*/