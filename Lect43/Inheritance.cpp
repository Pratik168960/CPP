/*
LECTURE 43: PILLAR 2 - INHERITANCE & MODES OF INHERITANCE

THE GOAL:
- Understand Inheritance (Super Class / Parent -> Sub Class / Child).
- Understand the 'protected' access modifier and how it differs
  from 'private' and 'public'.
- Verify how Public, Protected, and Private modes of inheritance
  affect member visibility in the Child Class.

THE APPROACH:
- Create a Parent Class 'Human' with properties (height, weight, age)
  and member functions (getAge, setWeight).
- Create Child Classes demonstrating:
  1. Public Inheritance    -> class Male : public Human
  2. Protected Inheritance -> class MaleProtected : protected Human
  3. Private Inheritance   -> class MalePrivate : private Human
- Show how inherited members are accessed directly (when public)
  or through child-class getters (when protected or private).

MODE OF INHERITANCE SUMMARY:
------------------------------------------------------------------
Base Class Member  | Public Mode  | Protected Mode | Private Mode
------------------------------------------------------------------
Public             | Public       | Protected      | Private
Protected          | Protected    | Protected      | Private
Private            | Not Access.  | Not Access.    | Not Access.
------------------------------------------------------------------
KEY RULE: Private members of a Base Class can NEVER be inherited.
*/

#include <iostream>
#include <string>

using namespace std;

// Parent Class (Super Class / Base Class)
class Human {
private:
    // Private member: NEVER accessible inside any Child Class
    int secretId = 101;

protected:
    // Protected member: accessible inside Human and its Child Classes,
    // but NOT directly accessible from main()
    string bloodGroup = "O+";

public:
    int height;
    int weight;
    int age;

    Human() {
        height = 170;
        weight = 65;
        age = 22;
    }

    int getAge() {
        return this->age;
    }

    void setWeight(int w) {
        this->weight = w;
    }
};

// 1. PUBLIC INHERITANCE
// Public members of Human remain Public in Male.
// Protected members of Human remain Protected in Male.
class Male : public Human {
public:
    string color;

    void sleep() {
        cout << "Male is sleeping" << endl;
    }

    // Child class CAN access protected member 'bloodGroup' of Parent class
    string getBloodGroup() {
        return this->bloodGroup;
    }

    // Accessing 'this->secretId' here would cause a compiler error (it is private in Human)
};

// 2. PROTECTED INHERITANCE
// Public & Protected members of Human become Protected in MaleProtected.
// They CANNOT be accessed directly in main(), only inside MaleProtected (or its children).
class MaleProtected : protected Human {
public:
    int getHeight() {
        return this->height; // Accessible inside the child class
    }
};

// 3. PRIVATE INHERITANCE
// Public & Protected members of Human become Private in MalePrivate.
// They CANNOT be accessed directly in main() or by further child classes.
class MalePrivate : private Human {
public:
    int getHeight() {
        return this->height; // Accessible inside this class only
    }
};

int main() {
    cout << "=== 1. Public Inheritance (class Male : public Human) ===" << endl;
    Male object1;
    object1.color = "Brown";
    object1.setWeight(84);

    cout << "Age:         " << object1.age << endl;
    cout << "Weight:      " << object1.weight << " kg" << endl;
    cout << "Height:      " << object1.height << " cm" << endl;
    cout << "Color:       " << object1.color << endl;
    cout << "Blood Group: " << object1.getBloodGroup() << " (accessed via child getter)" << endl;
    object1.sleep();

    cout << "\n=== 2. Protected Inheritance (class MaleProtected : protected Human) ===" << endl;
    MaleProtected m1;
    // cout << m1.height; // ERROR: 'height' became protected in MaleProtected
    cout << "Height via getter: " << m1.getHeight() << " cm" << endl;

    cout << "\n=== 3. Private Inheritance (class MalePrivate : private Human) ===" << endl;
    MalePrivate m2;
    // cout << m2.height; // ERROR: 'height' became private in MalePrivate
    cout << "Height via getter: " << m2.getHeight() << " cm" << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. Public Inheritance (class Male : public Human) ===
Age:         22
Weight:      84 kg
Height:      170 cm
Color:       Brown
Blood Group: O+ (accessed via child getter)
Male is sleeping

=== 2. Protected Inheritance (class MaleProtected : protected Human) ===
Height via getter: 170 cm

=== 3. Private Inheritance (class MalePrivate : private Human) ===
Height via getter: 170 cm
*/