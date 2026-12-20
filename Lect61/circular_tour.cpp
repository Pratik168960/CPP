/*
LECTURE 61 (PROBLEM 5): CIRCULAR TOUR (PETROL PUMP)

THE GOAL:
- Given N petrol pumps arranged in a circle, where each pump
  has (petrol, distance to next pump), find the lowest starting
  index from which a truck can complete the entire circular tour
  without running out of fuel (1 unit petrol = 1 unit distance).
- Return -1 if no complete tour is possible.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Brute Force (O(N^2) Time | O(1) Space)
  2. Approach 2: Optimal Deficit-Balance Single Pass (O(N) Time | O(1) Space)

THE APPROACH:
- Key Insight (Why we jump start = i + 1 instead of start++):
  Suppose starting at 'start' reaches pump 'i' but fails to reach 'i + 1'.
  Because every block from 'start' to 'i - 1' contributed a non-negative
  balance (>= 0) forward, starting from ANY pump between 'start' and 'i'
  gives strictly less or equal fuel, so it will also fail to reach 'i + 1'.

- Approach 2 (Single-Pass Using 'deficit' and 'balance'):
  1. Initialize deficit = 0, balance = 0, start = 0.
  2. Loop i from 0 to n - 1:
     - balance += p[i].petrol - p[i].distance;
     - If (balance < 0):
       * Record the shortage: deficit += balance;
       * Jump start ahead:  start = i + 1;
       * Reset fuel tank:   balance = 0;
  3. After one pass:
     - If (deficit + balance >= 0) -> return start.
     - Else                        -> return -1.

TRACE EXAMPLE (p = [(4,6), (6,5), (7,3), (4,5)]):
- i=0: bal = -2 < 0 -> deficit = -2, start = 1, bal = 0
- i=1: bal =  1
- i=2: bal =  5
- i=3: bal =  4
- End: deficit + balance = -2 + 4 = 2 >= 0 -> Answer = 1

COMPLEXITY:
- Approach 1 (Brute Force): Time O(N^2) | Space O(1)
- Approach 2 (Optimal):     Time O(N)   | Space O(1)
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct PetrolPump {
    int petrol;
    int distance;
};

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N^2), Space: O(1))
// ========================================================
int tourBruteForce(const vector<PetrolPump>& p, int n) {
    if (n == 0) {
        return -1;
    }

    for (int start = 0; start < n; start++) {
        long long balance = 0;
        bool possible = true;

        for (int step = 0; step < n; step++) {
            int idx = (start + step) % n;
            balance += (p[idx].petrol - p[idx].distance);
            if (balance < 0) {
                possible = false;
                break;
            }
        }

        if (possible) {
            return start;
        }
    }

    return -1;
}

// ========================================================
// APPROACH 2: OPTIMAL SINGLE PASS (Time: O(N), Space: O(1))
// ========================================================
int tourOptimal(const vector<PetrolPump>& p, int n) {
    if (n == 0) {
        return -1;
    }

    long long deficit = 0;
    long long balance = 0;
    int start = 0;

    for (int i = 0; i < n; i++) {
        balance += (p[i].petrol - p[i].distance);

        if (balance < 0) {
            // Save shortfall from [start .. i] and restart at i + 1
            deficit += balance;
            start = i + 1;
            balance = 0;
        }
    }

    // Tour succeeds iff remaining fuel covers all earlier deficits
    if (deficit + balance >= 0) {
        return start;
    }

    return -1;
}

void runTestCase(const string& title, const vector<PetrolPump>& pumps) {
    int n = (int)pumps.size();
    cout << "=== " << title << " ===" << endl;
    cout << "Pumps (petrol, dist): ";
    for (const auto& pump : pumps) {
        cout << "(" << pump.petrol << "," << pump.distance << ") ";
    }
    cout << endl;
    cout << "Brute Force Start: " << tourBruteForce(pumps, n) << endl;
    cout << "Optimal Start:     " << tourOptimal(pumps, n) << endl;
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Video Main Example", {
        {4, 6}, {6, 5}, {7, 3}, {4, 5}
    });

    runTestCase("Test Case 2: Multiple Restarts (Jump Optimization)", {
        {6, 5}, {7, 6}, {4, 7}, {10, 8}, {6, 6}, {5, 4}
    });

    runTestCase("Test Case 3: Impossible Tour", {
        {1, 5}, {2, 4}, {3, 4}
    });

    runTestCase("Test Case 4: Exact Zero Fuel Finish", {
        {2, 3}, {3, 2}
    });

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Main Example ===
Pumps (petrol, dist): (4,6) (6,5) (7,3) (4,5) 
Brute Force Start: 1
Optimal Start:     1

=== Test Case 2: Multiple Restarts (Jump Optimization) ===
Pumps (petrol, dist): (6,5) (7,6) (4,7) (10,8) (6,6) (5,4) 
Brute Force Start: 3
Optimal Start:     3

=== Test Case 3: Impossible Tour ===
Pumps (petrol, dist): (1,5) (2,4) (3,4) 
Brute Force Start: -1
Optimal Start:     -1

=== Test Case 4: Exact Zero Fuel Finish ===
Pumps (petrol, dist): (2,3) (3,2) 
Brute Force Start: 1
Optimal Start:     1
*/