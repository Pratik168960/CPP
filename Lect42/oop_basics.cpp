/*
LECTURE 42 (PART 1): OOPs BASICS - CLASS, OBJECT,
ACCESS MODIFIERS, GETTERS/SETTERS & DYNAMIC ALLOCATION

THE GOAL:
- Understand how to define a Class (user-defined data type) and
  instantiate Objects statically (Stack) and dynamically (Heap).
- Practice Access Modifiers (private vs public) and Getters/Setters.
- Verify the size of an Empty Class (1 byte) and observe Memory Padding.

KEY CONCEPTS:
- Object = State (Properties / Data Members) + Behaviour (Methods).
- Default access modifier inside a C++ class is 'private'.
- Empty Class size = 1 byte (for object identification/tracking).
- Static Object:  Hero a;             -> access via dot operator (a.level)
- Dynamic Object: Hero *b = new Hero; -> access via (*b).level or b->level
  (Always call 'delete b;' to avoid heap memory leaks.)

HOMEWORK:
- Read about Structure/Class Padding and Greedy Alignment
  (why int + char takes 8 bytes instead of 5 bytes).
*/

#include <iostream>

using namespace std;

// Empty class to demonstrate 1-byte allocation rule
class EmptyClass {
    // No properties
};

class Hero {
private:
    // Private property: accessible ONLY inside the Hero class
    int health;

public:
    // Public property: accessible inside and outside the class
    char level;

    // Getter for private member 'health'
    int getHealth() {
        return health;
    }

    // Getter for 'level'
    char getLevel() {
        return level;
    }

    // Setter for private member 'health'
    void setHealth(int h) {
        health = h;
    }

    // Setter for 'level'
    void setLevel(char ch) {
        level = ch;
    }
};

int main() {
    // 1. Empty Class Size Check
    EmptyClass e1;
    cout << "Size of EmptyClass object: " << sizeof(e1) << " byte" << endl << endl;

    // 2. Static Allocation (Stack Memory)
    Hero a;
    a.setHealth(80);
    a.setLevel('B');

    cout << "--- Static Object (a) ---" << endl;
    cout << "Size of Hero object: " << sizeof(a) << " bytes (due to Padding)" << endl;
    cout << "Level is:  " << a.level << endl;
    cout << "Health is: " << a.getHealth() << endl << endl;

    // 3. Dynamic Allocation (Heap Memory)
    Hero *b = new Hero;
    b->setHealth(70);
    b->setLevel('A');

    cout << "--- Dynamic Object (b) ---" << endl;
    // Way 1: Dereference + Dot operator
    cout << "Using (*b). -> Level: " << (*b).level << " | Health: " << (*b).getHealth() << endl;
    // Way 2: Arrow operator (Cleaner & preferred)
    cout << "Using b->   -> Level: " << b->level << " | Health: " << b->getHealth() << endl;

    // Free dynamically allocated memory
    delete b;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Size of EmptyClass object: 1 byte

--- Static Object (a) ---
Size of Hero object: 8 bytes (due to Padding)
Level is:  B
Health is: 80

--- Dynamic Object (b) ---
Using (*b). -> Level: A | Health: 70
Using b->   -> Level: A | Health: 70
*/

/*
Structure / Class Padding : Padding refers to the extra bytes added between members of a class or struct in C++ to align data in memory for optimized access. Modern CPUs retrieve data faster when aligned to certain byte boundaries like 4 bytes, 8 bytes, and 16 bytes. This is known as alignment.

Greedy Alignment in C++
Greedy alignment, or memory packing, is an optimization where smaller members are grouped to minimize padding, reducing memory overhead. 
*/