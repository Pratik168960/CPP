/*
LECTURE 43: INHERITANCE AMBIGUITY & SCOPE RESOLUTION (::)

THE GOAL:
- Understand what Inheritance Ambiguity is in Multiple Inheritance.
- Resolve Inheritance Ambiguity using the Scope Resolution Operator (::).

THE APPROACH:
- Problem:
  Suppose Class 'A' and Class 'B' BOTH have a function with the
  exact same name: func().
  If Class 'C' inherits from both 'A' and 'B', then calling
  obj.func() creates ambiguity — the compiler cannot decide
  whether to call A's func() or B's func().
- Solution (Scope Resolution Operator ::):
  Explicitly specify which parent class's function should be called:
  - obj.A::func();  -> Calls func() from Class A
  - obj.B::func();  -> Calls func() from Class B
*/

#include <iostream>

using namespace std;

class A {
public:
    void func() {
        cout << "I am A" << endl;
    }
};

class B {
public:
    void func() {
        cout << "I am B" << endl;
    }
};

// Multiple Inheritance: C inherits func() from BOTH A and B
class C : public A, public B {
};

int main() {
    C obj;

    // obj.func(); // COMPILATION ERROR: request for member 'func' is ambiguous

    // Resolving ambiguity using Scope Resolution Operator (::)
    obj.A::func();
    obj.B::func();

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
I am A
I am B
*/