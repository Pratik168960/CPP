/*
LECTURE 43: PILLAR 3 - POLYMORPHISM (COMPILE-TIME & RUN-TIME)

THE GOAL:
- Understand Polymorphism ("existing in many forms") in C++.
- Implement Compile-Time (Static) Polymorphism:
  1. Function Overloading (different parameter types, counts, and default args)
  2. Operator Overloading (customizing '+' and '()' operators)
- Implement Run-Time (Dynamic) Polymorphism:
  3. Method Overriding (redefining a Parent class method in a Child class)

THE APPROACH:
- Part A (Function Overloading - Class A):
  - Define multiple sayHello() methods differing in parameter types/counts.
  - Define add() methods demonstrating overloading by parameter count and
    default arguments.
  - Note: Changing ONLY the return type does NOT overload a function.
- Part B (Operator Overloading - Class B):
  - Overload the binary '+' operator so that (obj1 + obj2) subtracts
    obj1.a from obj2.a instead of adding them.
  - Overload the function-call '()' operator to print a custom message
    along with the current object's value.
- Part C (Method Overriding - Animal & Dog):
  - Define speak() in Parent class 'Animal' ("Speaking").
  - Override speak() in Child class 'Dog' ("Barking").
  - Calling obj.speak() on a Dog object executes Dog's custom version.

KEY RULES:
1. Function Overloading:
   - Must differ in number of parameters OR data types of parameters.
   - Return type alone cannot distinguish overloaded functions.
2. Operator Overloading:
   - Syntax: return_type operator<symbol>(parameters)
   - Operators that CANNOT be overloaded in C++:
     :: (Scope Resolution), . (Dot), .* (Pointer-to-member), ?: (Ternary), sizeof.
3. Method Overriding (Run-Time Polymorphism):
   - Rule 1: Same function name as the Parent class.
   - Rule 2: Same parameters (signature) as the Parent class.
   - Rule 3: Possible ONLY through Inheritance.
*/

#include <iostream>
#include <string>

using namespace std;

//
// 1. COMPILE-TIME POLYMORPHISM: FUNCTION OVERLOADING
//
class A {
public:
    // Version 1: No parameters
    void sayHello() {
        cout << "Hello Pratik Singh" << endl;
    }

    // Version 2: Single 'char' parameter (Different parameter type)
    int sayHello(char name) {
        cout << "Hello " << name << endl;
        return 1;
    }

    // Version 3: Single 'string' parameter (Different parameter type)
    void sayHello(string name) {
        cout << "Hello " << name << endl;
    }

    // Version 4: Two parameters (Different parameter count)
    int sayHello(string name, int n) {
        cout << "Hello " << name << " (ID: " << n << ")" << endl;
        return n;
    }

    /*
    NOTE: The following would cause a COMPILATION ERROR because it only
    changes the return type compared to 'void sayHello()':

    int sayHello() {
        cout << "Hello Pratik Singh" << endl;
        return 1;
    }
    */

    // Overloading with Default Arguments:
    // Can be called with 2, 3, or 4 arguments
    int add(int x, int y, int z = 0, int w = 0) {
        return (x + y + z + w);
    }
};

//
// 2. COMPILE-TIME POLYMORPHISM: OPERATOR OVERLOADING
//
class B {
public:
    int a;
    int b;

    int add() {
        return a + b;
    }

    // Overloading binary '+' operator
    // For (obj1 + obj2):
    // - Current object (this) = obj1
    // - Input argument (obj)  = obj2
    void operator+(B& obj) {
        int value1 = this->a;
        int value2 = obj.a;
        cout << "Custom '+' output (value2 - value1): " << value2 - value1 << endl;
    }

    // Overloading function-call '()' operator
    void operator()() {
        cout << "I am a bracket! Current object 'a' = " << this->a << endl;
    }
};

//
// 3. RUN-TIME POLYMORPHISM: METHOD OVERRIDING
//
class Animal {
public:
    void speak() {
        cout << "Speaking" << endl;
    }
};

class Dog : public Animal {
public:
    // Overriding Animal::speak() with Dog's own custom implementation
    // If this method is removed, Dog will fall back to Animal's "Speaking"
    void speak() {
        cout << "Barking" << endl;
    }
};

int main() {
    cout << "=== 1. Function Overloading ===" << endl;
    A objA;
    objA.sayHello();
    objA.sayHello('P');
    objA.sayHello("Pratik");
    objA.sayHello("Pratik", 43);

    cout << "add(10, 20)         = " << objA.add(10, 20) << endl;
    cout << "add(10, 20, 30)     = " << objA.add(10, 20, 30) << endl;
    cout << "add(10, 20, 30, 40) = " << objA.add(10, 20, 30, 40) << endl;

    cout << "\n=== 2. Operator Overloading ===" << endl;
    B obj1, obj2;
    obj1.a = 4;
    obj2.a = 7;

    // Calls obj1.operator+(obj2) -> outputs 7 - 4 = 3
    obj1 + obj2;

    // Calls obj1.operator()()
    obj1();

    cout << "\n=== 3. Method Overriding (Run-Time Polymorphism) ===" << endl;
    Animal genericAnimal;
    genericAnimal.speak(); // Calls Parent class implementation

    Dog myDog;
    myDog.speak();         // Calls Child class overridden implementation

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. Function Overloading ===
Hello Pratik Singh
Hello P
Hello Pratik
Hello Pratik (ID: 43)
add(10, 20)         = 30
add(10, 20, 30)     = 60
add(10, 20, 30, 40) = 100

=== 2. Operator Overloading ===
Custom '+' output (value2 - value1): 3
I am a bracket! Current object 'a' = 4

=== 3. Method Overriding (Run-Time Polymorphism) ===
Speaking
Barking
*/