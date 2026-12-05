/*
LECTURE 32: RECURSION INTUITION - REACH HOME (WALKING)

THE GOAL:
- Build rock-solid intuition for Recursion using a real-world
  walking analogy (moving from 'src' to 'dest').
- Reinforce the Golden Rule: "Solve 1 case yourself, let
  recursion handle the rest."

THE APPROACH:
- Base Case (When to stop):
  if (src == dest) -> print "Pahuch gaya" and return.
- Processing (Solve 1 step):
  Increment 'src' by 1 (src++), taking one step closer to home.
- Recursive Call (Let recursion handle the remaining distance):
  Call reachHome(src, dest) with the updated 'src'.
- Call Stack Flow (src = 1, dest = 10):
  reachHome(1, 10) -> reachHome(2, 10) -> ... -> reachHome(10, 10) [Base Case hits & unwinds]

COMPLEXITY:
- Time Complexity: O(N) where N = dest - src (one call per step).
- Space Complexity: O(N) due to N function frames on the Call Stack.
*/

#include <iostream>

using namespace std;

void reachHome(int src, int dest) {
    cout << "Source: " << src << " | Destination: " << dest << endl;

    // Base Case: Reached home
    if (src == dest) {
        cout << "Reached!" << endl;
        return;
    }

    // Processing: Take 1 step forward (Solve 1 case)
    src++;

    // Recursive Call: Let recursion handle the rest
    reachHome(src, dest);
}

int main() {
    int src = 1;
    int dest = 10;

    cout << endl;
    reachHome(src, dest);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Source: 1 | Destination: 10
Source: 2 | Destination: 10
Source: 3 | Destination: 10
Source: 4 | Destination: 10
Source: 5 | Destination: 10
Source: 6 | Destination: 10
Source: 7 | Destination: 10
Source: 8 | Destination: 10
Source: 9 | Destination: 10
Source: 10 | Destination: 10
Reached!
*/