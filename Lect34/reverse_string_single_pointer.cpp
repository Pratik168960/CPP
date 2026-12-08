
#include <iostream>
#include <string>

using namespace std;

void reverse(string& str, int i = 0) {
    int n = str.length();

    // Base Case: Reached or crossed the middle
    if (i >= n - i - 1) {
        return;
    }

    // Solve 1 Case: Swap 'i' with its mirror index (n - i - 1)
    swap(str[i], str[n - i - 1]);

    // Recursive Call: Move single pointer forward
    reverse(str, i + 1);
}

int main() {
    string name = "abcde";
    cout << "Original string: " << name << endl;

    // Using default argument i = 0
    reverse(name);

    cout << "Reversed string: " << name << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original string: abcde
Reversed string: edcba
*/