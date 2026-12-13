/*
LECTURE 43: PILLAR 4 - ABSTRACTION (IMPLEMENTATION HIDING)

THE GOAL:
- Understand Abstraction ("Implementation Hiding") in C++.
- Demonstrate how Access Specifiers (private/public) expose only
  essential functionality to the user while hiding internal details.
- Clearly distinguish between Encapsulation and Abstraction.

THE APPROACH:
- Model a simple 'ImplementAbstraction' class (and a real-world 'Car'
  example) where internal variables and complex internal steps are kept
  'private'.
- Expose only simple, high-level 'public' functions (set/display and
  startCar) that the user interacts with.
- The user does not need to know HOW the internal values are stored or
  HOW the engine ignites internally — they only call the public interface.

KEY CONCEPTS:
1. Abstraction:
   Showing only essential information to the outside world while hiding
   background implementation details.
2. Advantages of Abstraction:
   - Only authorized internal code can modify the private implementation.
   - Internal implementation can be upgraded anytime without affecting
     the external user code.
   - Increases security, modularity, and code reusability while avoiding
     code duplication.
3. Encapsulation vs Abstraction (Common Interview Question):
   - Encapsulation -> Wrapping data & methods together (Data Hiding).
   - Abstraction   -> Showing only necessary features (Implementation Hiding).
*/

#include <iostream>

using namespace std;

// Example 1: Classic Abstraction using Access Specifiers
class ImplementAbstraction {
private:
    // Hidden internal data (not accessible outside this class)
    int a;
    int b;

public:
    // Public interface to set values
    void set(int x, int y) {
        a = x;
        b = y;
    }

    // Public interface to display values
    void display() {
        cout << "a = " << a << endl;
        cout << "b = " << b << endl;
    }
};

// Example 2: Real-World Abstraction (Car Engine)
class Car {
private:
    // Internal implementation details hidden from the driver
    void injectFuel() {
        cout << "  [Internal] Injecting fuel into cylinders..." << endl;
    }

    void igniteSparkPlug() {
        cout << "  [Internal] Igniting spark plugs..." << endl;
    }

public:
    // Essential interface exposed to the driver
    void startCar() {
        cout << "Driver turned the key:" << endl;
        injectFuel();
        igniteSparkPlug();
        cout << "Car started successfully!" << endl;
    }
};

int main() {
    cout << "=== 1. Abstraction using Access Specifiers ===" << endl;
    ImplementAbstraction obj;
    obj.set(10, 20);
    obj.display();

    cout << "\n=== 2. Real-World Abstraction (Car Example) ===" << endl;
    Car myCar;
    // The user only calls startCar(); internal engine steps are hidden
    // myCar.injectFuel(); // ERROR: private implementation detail
    myCar.startCar();

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. Abstraction using Access Specifiers ===
a = 10
b = 20

=== 2. Real-World Abstraction (Car Example) ===
Driver turned the key:
  [Internal] Injecting fuel into cylinders...
  [Internal] Igniting spark plugs...
Car started successfully!
*/