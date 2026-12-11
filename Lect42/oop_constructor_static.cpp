/*
LECTURE 42: OOPs PART-1 (FROM CONSTRUCTOR TO END - COMPLETE CODE)
1. Default / Simple Constructor (Static & Dynamic: new Hero & new Hero())
2. Parameterised Constructor (1-param & 2-param) + 'this' pointer address proof
3. Copy Constructor (Inbuilt + Custom, Pass by Reference rule: Hero& temp)
   - S -> R copy demo (70, 'C')
4. Shallow Copy (Default Copy Constructor) -> "Babbar" to "Gabbar" bug LIVE
5. Deep Copy (Custom Copy Constructor with new char[]) -> "Babbar" safe LIVE
   - Both copy syntaxes: Hero hero2(hero1) AND Hero hero2 = hero1
6. Copy Assignment Operator (hero1 = hero2)
7. Destructor (~Hero) -> Automatic for Static, Manual 'delete' for Dynamic
8. Static Keyword:
   - Static Data Member (Hero::timeToComplete) + Scope Resolution (::)
   - Access via Class (recommended) vs via Objects a & b (not recommended)
   - Static Function (Hero::random()) -> no 'this' pointer, only static members
9. Homework noted in video: const keyword (objects/members/functions)
   and Initialisation List.
*/

#include <iostream>
#include <cstring>

using namespace std;

//
// CLASS 1: HeroShallow (Sir's SHALLOW COPY demo using Default Copy Constructor)
// (No custom copy constructor here, so compiler's default copy constructor runs)
//
class HeroShallow {
private:
    int health;

public:
    char *name;
    char level;

    HeroShallow() {
        name = new char[100];
        name[0] = '\0';
        health = 0;
        level = 'A';
    }

    // NOTE: Custom Copy Constructor is not here intentionally so that compiler's default copy constructor runs.

    void print() {
        cout << "[ Name: " << this->name << ", "
             << "health: " << this->health << ", "
             << "level: " << this->level << " ]" << endl;
    }

    void setHealth(int h) { health = h; }
    void setLevel(char ch) { level = ch; }
    void setName(char name[]) { strcpy(this->name, name); }
};

//
// CLASS 2: Hero (Main Complete Class built across Lecture 42)
//
class Hero {
private:
    int health;

public:
    char *name;
    char level;

    // Static Data Member (Belongs to Class, not any individual object)
    static int timeToComplete; // static keyword: shared across all objects of the class

    // ---------------------------------------------------------
    // 1. DEFAULT / SIMPLE CONSTRUCTOR
    // (As we have defined a custom constructor, compiler's default constructor is no longer available)
    // ---------------------------------------------------------
    Hero() {
        cout << "Simple constructor called" << endl;
        name = new char[100];
        name[0] = '\0';
        health = 0;
        level = 'A';
    }

    // ---------------------------------------------------------
    // 2A. PARAMETERISED CONSTRUCTOR (1 Parameter + 'this' keyword)
    // ---------------------------------------------------------
    Hero(int health) {
        cout << "this -> " << this << endl;
        this->health = health;
        name = new char[100];
        name[0] = '\0';
        level = 'A';
    }

    // ---------------------------------------------------------
    // 2B. PARAMETERISED CONSTRUCTOR (2 Parameters)
    // ---------------------------------------------------------
    Hero(int health, char level) {
        this->level = level;
        this->health = health;
        name = new char[100];
        name[0] = '\0';
    }

    // ---------------------------------------------------------
    // 3. CUSTOM COPY CONSTRUCTOR (DEEP COPY)
    // - Pass by Reference (Hero& temp) is MANDATORY , Pass by value creates a copy and will cause infinite recursion because of the copy constructor calling itself.
    // - if we define a custom constructor then compiler's default copy constructor is no longer available
    // ---------------------------------------------------------
    Hero(Hero& temp) {
        char *ch = new char[strlen(temp.name) + 1];
        strcpy(ch, temp.name);
        this->name = ch;

        cout << "Copy constructor called" << endl;
        this->health = temp.health;
        this->level = temp.level;
    }

    void print() {
        cout << endl;
        cout << "[ Name: " << this->name << ", ";
        cout << "health: " << this->health << ", ";
        cout << "level: " << this->level << " ]";
        cout << endl;
    }

    // Getters
    int getHealth() {
        return health;
    }

    char getLevel() {
        return level;
    }

    // Setters
    void setHealth(int h) {
        health = h;
    }

    void setLevel(char ch) {
        level = ch;
    }

    void setName(char name[]) {
        strcpy(this->name, name);
    }

    // ---------------------------------------------------------
    // 4. STATIC FUNCTION
    // - Without creating object may get called : Hero::random()
    // - It does not have this pointer, because there is no current object.
    // - It can access only static data members of the class.
    // ---------------------------------------------------------
    static int random() {
        // cout << this->health << endl; // ERROR: 'this' is unavailable for static member functions
        // return health;                // ERROR: invalid use of non-static data member 'Hero::health'
        // return level;                 // ERROR: invalid use of non-static data member 'Hero::level'
        // return name;                  // ERROR: invalid use of non-static data member 'Hero::name'
        return timeToComplete;           // VALID: timeToComplete is static
    }

    // ---------------------------------------------------------
    // 5. DESTRUCTOR
    // - Same name as class with '~', no return type, no input parameters
    // - For static objects, destructor is AUTOMATICALLY called when scope ends (e.g., main() ends)
    // - For dynamic objects, destructor is NOT called automatically; must call 'delete' to invoke destructor
    // ---------------------------------------------------------
    ~Hero() {
        cout << "Destructor called" << endl;
    }
};

// Initializing Static Data Member outside class:
// Syntax: dataType ClassName::fieldName = value;
int Hero::timeToComplete = 5;

int main() {

    // =================================================================
    // SECTION 1: DEFAULT CONSTRUCTOR (STATIC & DYNAMIC OBJECT CREATION)
    // =================================================================
    cout << "===== 1. DEFAULT CONSTRUCTOR =====" << endl;
    cout << "Hi" << endl;
    Hero objStatic;                  // Statically created -> calls Hero()
    cout << "Hello" << endl;

    Hero *objDyn1 = new Hero;        // Dynamically created without () -> calls Hero()
    Hero *objDyn2 = new Hero();      // Dynamically created with ()    -> calls Hero()
    delete objDyn1;
    delete objDyn2;


    // =================================================================
    // SECTION 2: PARAMETERISED CONSTRUCTOR & 'this' POINTER PROOF
    // =================================================================
    cout << "\n===== 2. PARAMETERISED CONSTRUCTOR & 'this' POINTER =====" << endl;
    // Object created statically with 1 parameter
    Hero ramesh(10);
    cout << "Address of ramesh: " << &ramesh << endl; // Same address as 'this ->'
    ramesh.print();

    // Object created dynamically with 1 parameter
    Hero *h = new Hero(11);
    h->print();
    delete h;

    // Object created statically with 2 parameters
    Hero temp(22, 'B');
    temp.print();


    // =================================================================
    // SECTION 3: COPY CONSTRUCTOR (S -> R DEMO)
    // =================================================================
    cout << "\n===== 3. COPY CONSTRUCTOR (S -> R) =====" << endl;
    Hero S(70, 'C');
    S.print();

    // Copy Constructor called: R.health = S.health; R.level = S.level;
    Hero R(S);
    R.print();


    // =================================================================
    // SECTION 4: SHALLOW COPY (DEFAULT COPY CONSTRUCTOR BUG)
    // =================================================================
    cout << "\n===== 4. SHALLOW COPY (Default Copy Constructor) =====" << endl;
    HeroShallow sHero1;
    sHero1.setHealth(12);
    sHero1.setLevel('D');
    char sName[7] = "Babbar";
    sHero1.setName(sName);

    cout << "Before change:" << endl;
    sHero1.print();

    // Uses Default Copy Constructor (copies pointer address -> same memory!)
    HeroShallow sHero2(sHero1);
    sHero2.print();

    // We only changed the name of sHero1, but sHero2's name also changed! (Shallow Copy)
    sHero1.name[0] = 'G';
    cout << "After sHero1.name[0] = 'G' (BOTH become Gabbar -> Shallow Copy!):" << endl;
    sHero1.print();
    sHero2.print();


    // =================================================================
    // SECTION 5: DEEP COPY (CUSTOM COPY CONSTRUCTOR FIX)
    // =================================================================
    cout << "\n===== 5. DEEP COPY (Custom Copy Constructor) =====" << endl;
    Hero hero1;
    hero1.setHealth(12);
    hero1.setLevel('D');
    char name[7] = "Babbar";
    hero1.setName(name);
    hero1.print();

    // Both syntaxes invoke Custom Copy Constructor (allocates fresh char array)
    Hero hero2(hero1);
    // Hero hero2 = hero1; // Exact same effect
    hero2.print();

    // Now hero1's name will get changed to 'Gabbar', but hero2's name will remain 'Babbar'! (Deep Copy)
    hero1.name[0] = 'G';
    cout << "\nAfter hero1.name[0] = 'G' (hero1 = Gabbar, hero2 = Babbar -> Deep Copy!):";
    hero1.print();
    hero2.print();


    // =================================================================
    // SECTION 6: COPY ASSIGNMENT OPERATOR (=)
    // =================================================================
    cout << "\n===== 6. COPY ASSIGNMENT OPERATOR (hero1 = hero2) =====" << endl;
    // Copies all members of hero2 into already-existing hero1
    hero1 = hero2;
    hero1.print();
    hero2.print();


    // =================================================================
    // SECTION 7: DESTRUCTOR (STATIC vs DYNAMIC)
    // =================================================================
    cout << "\n===== 7. DESTRUCTOR (STATIC vs DYNAMIC) =====" << endl;
    {
        // Static object -> Destructor AUTOMATICALLY called when scope '}' ends
        Hero a;

        // Dynamic object -> Destructor NOT called automatically; MUST call 'delete b;'
        Hero *b = new Hero();
        delete b; // Manually invokes Destructor
    }


    // =================================================================
    // SECTION 8: STATIC DATA MEMBER & STATIC FUNCTION
    // =================================================================
    cout << "\n===== 8. STATIC DATA MEMBER & STATIC FUNCTION =====" << endl;
    // Recommended: Access directly using Class Name (no object needed)
    cout << "Hero::timeToComplete = " << Hero::timeToComplete << endl;
    cout << "Hero::random()       = " << Hero::random() << endl;

    // Accessing via objects (works, but NOT recommended by sir)
    Hero objA;
    cout << "objA.timeToComplete  = " << objA.timeToComplete << endl;

    Hero objB;
    objB.timeToComplete = 10; // Changes the single shared class variable for ALL objects
    cout << "After objB.timeToComplete = 10:" << endl;
    cout << "objA.timeToComplete  = " << objA.timeToComplete << endl;
    cout << "objB.timeToComplete  = " << objB.timeToComplete << endl;
    cout << "Hero::random()       = " << Hero::random() << endl;

    cout << "\n===== EXITING MAIN (All remaining static objects call Destructor) =====" << endl;
    return 0;
}