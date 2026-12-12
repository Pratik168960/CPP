/*
LECTURE 43 (PILLAR 1): ENCAPSULATION
- Encapsulation = Wrapping up Data Members & Functions
  into a single unit (Class).
- Fully Encapsulated Class = All data members are marked 'private'.
- Benefits: Information/Data Hiding (Security), Read-Only capability,
  Code Reusability, and easier Unit Testing.
  Encapsulation = Information Hiding / Data Hiding 

  Advantages of Encapsulation:
  1. Data Hiding / Information Hiding (Security)
  2. Read-Only capability (Getters)
  3. Code Reusability
  4. Easier Unit Testing
*/

#include <iostream>
#include <string>

using namespace std;

class Student {
private:
    // All data members are private -> Fully Encapsulated Class
    string name;
    int age;
    int height;

public:
    // Getter (Read-only access to private member 'age')
    int getAge() {
        return this->age;
    }
};

int main() {
    Student first;
    cout << "All is well" << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
All is well
*/