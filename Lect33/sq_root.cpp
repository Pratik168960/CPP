#include <iostream>

using namespace std;

// Recursive Binary Search to find the integer (floor) square root of n
long long int sqrtInteger(long long int start, long long int end, int n, long long int ans = -1) {
    // Base Case: Search space exhausted
    if (start > end) {
        return ans;
    }

    long long int mid = start + (end - start) / 2;
    long long int square = mid * mid;

    if (square == n) {
        // Exact square root found
        return mid;
    } else if (square < n) {
        // Store 'mid' as potential answer and search in the RIGHT half
        return sqrtInteger(mid + 1, end, n, mid);
    } else {
        // Search in the LEFT half
        return sqrtInteger(start, mid - 1, n, ans);
    }
}

// Helper function to add decimal precision to the integer square root
double morePrecision(int n, int precision, long long int tempSol) {
    double factor = 1;
    double ans = tempSol;

    for (int i = 0; i < precision; i++) {
        factor = factor / 10;
        for (double j = ans; j * j <= n; j = j + factor) {
            ans = j;
        }
    }
    return ans;
}

int main() {
    int n;
    cout << "Enter the number: ";
    cin >> n;

    long long int tempSol = sqrtInteger(0, n, n);

    cout << "Integer Square Root: " << tempSol << endl;
    cout << "Precise Square Root (3 decimals): " << morePrecision(n, 3, tempSol) << endl;

    return 0;
}

/*
OUTPUT:
Enter the number: 37
Integer Square Root: 6
Precise Square Root (3 decimals): 6.082
*/