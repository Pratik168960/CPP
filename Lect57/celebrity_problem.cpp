/*
LECTURE 57 (PROBLEM 1): THE CELEBRITY PROBLEM

THE GOAL:
- Given an N x N binary matrix 'M' where M[i][j] == 1 means
  person 'i' knows person 'j' (and 0 means they do not), find
  the index of the celebrity in the party, or return -1 if no
  celebrity exists.
- Rules for a Celebrity:
  1. The celebrity knows NO ONE (row of celebrity has all 0s).
  2. EVERYONE ELSE knows the celebrity (column of celebrity has all 1s).
  (Diagonal elements M[i][i] are ignored because self-knowledge
   does not matter.)
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Brute Force Row & Column Check (O(N^2) Time | O(1) Space)
  2. Approach 2: Stack Elimination + Verification (O(N) Time | O(N) Space)

THE APPROACH:
- Approach 1 (Brute Force):
  1. For each candidate from 0 to n-1:
     - Check if every other entry in row 'candidate' is 0.
     - Check if every other entry in column 'candidate' is 1.
     - If both pass, return 'candidate'.
  2. If no candidate qualifies, return -1.

- Approach 2 (Stack Approach - O(N)):
  1. Step 1: Push all people (0 to n-1) onto stack<int> s.
  2. Step 2: While (s.size() > 1):
     - Pop two people 'a' and 'b'.
     - If knows(M, a, b) is true  -> 'a' cannot be celebrity -> push 'b' back.
     - Else ('a' does not know 'b') -> 'b' cannot be celebrity -> push 'a' back.
  3. Step 3: The single remaining element 'ans = s.top()' is ONLY a
     potential celebrity candidate. Verify it explicitly:
     - Row check: count of 0s in row 'ans' (excluding diagonal) == n - 1.
       (Note: when diagonal elements are guaranteed 0, total 0s == n.)
     - Column check: count of 1s in column 'ans' (excluding diagonal) == n - 1.
     - If both checks pass, return 'ans'; otherwise return -1.

HOMEWORK FROM VIDEO:
- Explore additional approaches to solve The Celebrity Problem
  (for example, the Two-Pointer method using O(N) time and O(1) space).

TRACE EXAMPLE:
  M = [ 0 1 0 ]
      [ 0 0 0 ]
      [ 0 1 0 ]
- Stack (Bottom -> Top): [0, 1, 2]
- Pop a=2, b=1 -> knows(2, 1) is true  -> discard 2, push 1 -> [0, 1]
- Pop a=1, b=0 -> knows(1, 0) is false -> discard 0, push 1 -> [1]
- Verify candidate 1:
  * Row 1 (excluding M[1][1]):    0, 0 -> zeroCount = 2 == n - 1 (Pass)
  * Column 1 (excluding M[1][1]): 1, 1 -> oneCount  = 2 == n - 1 (Pass)
- Output: 1

COMPLEXITY:
- Approach 1 (Brute Force):    Time O(N^2) | Space O(1)
- Approach 2 (Stack Approach): Time O(N)   | Space O(N)
  (Push loop: O(N), elimination loop: O(N), row/col verify: O(N) + O(N).)
*/

#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// Helper: Print the N x N matrix
void printMatrix(const vector<vector<int>>& M) {
    for (const auto& row : M) {
        cout << "  ";
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }
}

// Helper: Returns true if person 'a' knows person 'b'
bool knows(const vector<vector<int>>& M, int a, int b) {
    if (M[a][b] == 1) {
        return true;
    } else {
        return false;
    }
}

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N^2), Space: O(1))
// ========================================================
int celebrityBruteForce(const vector<vector<int>>& M, int n) {
    if (n == 0) {
        return -1;
    }

    for (int candidate = 0; candidate < n; candidate++) {
        // Row check: candidate should know no one else
        int zeroCount = 0;
        for (int j = 0; j < n; j++) {
            if (j != candidate && M[candidate][j] == 0) {
                zeroCount++;
            }
        }

        // Column check: everyone else should know candidate
        int oneCount = 0;
        for (int i = 0; i < n; i++) {
            if (i != candidate && M[i][candidate] == 1) {
                oneCount++;
            }
        }

        if (zeroCount == n - 1 && oneCount == n - 1) {
            return candidate;
        }
    }

    return -1;
}

// ========================================================
// APPROACH 2: OPTIMIZED STACK APPROACH (Time: O(N), Space: O(N))
// ========================================================
int celebrityStack(const vector<vector<int>>& M, int n) {
    if (n == 0) {
        return -1;
    }

    stack<int> s;

    // Step 1: Push all people (0 to n-1) into the stack
    for (int i = 0; i < n; i++) {
        s.push(i);
    }

    // Step 2: Eliminate non-celebrities until only 1 candidate remains
    while (s.size() > 1) {
        int a = s.top();
        s.pop();

        int b = s.top();
        s.pop();

        if (knows(M, a, b)) {
            // 'a' knows 'b', so 'a' cannot be a celebrity
            s.push(b);
        } else {
            // 'a' does not know 'b', so 'b' cannot be a celebrity
            s.push(a);
        }
    }

    // Step 3: Single element left in stack is a potential celebrity -> verify it
    int ans = s.top();

    // Row verification: celebrity must not know anyone else
    int zeroCount = 0;
    for (int i = 0; i < n; i++) {
        if (i != ans && M[ans][i] == 0) {
            zeroCount++;
        }
    }
    if (zeroCount != n - 1) {
        return -1;
    }

    // Column verification: everyone else must know the celebrity
    int oneCount = 0;
    for (int i = 0; i < n; i++) {
        if (i != ans && M[i][ans] == 1) {
            oneCount++;
        }
    }
    if (oneCount != n - 1) {
        return -1;
    }

    return ans;
}

void runTestCase(const string& title, const vector<vector<int>>& M) {
    int n = (int)M.size();
    cout << "=== " << title << " ===" << endl;
    cout << "Matrix (" << n << "x" << n << "):" << endl;
    printMatrix(M);
    cout << "Celebrity (Brute Force):    " << celebrityBruteForce(M, n) << endl;
    cout << "Celebrity (Stack Approach): " << celebrityStack(M, n) << endl;
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Video Main Example", {
        {0, 1, 0},
        {0, 0, 0},
        {0, 1, 0}
    });

    runTestCase("Test Case 2: No Celebrity (Mutual Knowledge)", {
        {0, 1},
        {1, 0}
    });

    runTestCase("Test Case 3: Candidate Fails Column Check", {
        {0, 1, 0},
        {0, 0, 0},
        {0, 0, 0}
    });

    runTestCase("Test Case 4: Single Person at Party", {
        {0}
    });

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Main Example ===
Matrix (3x3):
  0 1 0 
  0 0 0 
  0 1 0 
Celebrity (Brute Force):    1
Celebrity (Stack Approach): 1

=== Test Case 2: No Celebrity (Mutual Knowledge) ===
Matrix (2x2):
  0 1 
  1 0 
Celebrity (Brute Force):    -1
Celebrity (Stack Approach): -1

=== Test Case 3: Candidate Fails Column Check ===
Matrix (3x3):
  0 1 0 
  0 0 0 
  0 0 0 
Celebrity (Brute Force):    -1
Celebrity (Stack Approach): -1

=== Test Case 4: Single Person at Party ===
Matrix (1x1):
  0 
Celebrity (Brute Force):    0
Celebrity (Stack Approach): 0
*/