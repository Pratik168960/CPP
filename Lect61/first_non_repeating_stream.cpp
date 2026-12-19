/*
LECTURE 61 (PROBLEM 4): FIRST NON-REPEATING CHARACTER
IN A STREAM

THE GOAL:
- Given a stream (string 'A') of lowercase English characters,
  for every character read so far, find the FIRST character in
  the current prefix that has appeared only once.
- Append '#' if no non-repeating character exists at that step.

THE APPROACH (Frequency Map + FIFO Queue):
1. Maintain unordered_map<char, int> count to store character frequencies.
2. Maintain queue<char> q to preserve arrival order of candidate characters.
3. For each character 'ch' in stream 'A':
   - Increment its count: count[ch]++.
   - Push it into the queue: q.push(ch).
   - While (!q.empty()):
     * If (count[q.front()] > 1) -> repeating character -> q.pop().
     * Else -> non-repeating found -> ans.push_back(q.front()) and break.
   - If (q.empty()) -> no unique character exists -> ans.push_back('#').
4. Return 'ans'.

TRACE EXAMPLE (A = "aabc"):
- 'a': count={a:1}, q=[a]       -> front 'a' (1) -> ans = "a"
- 'a': count={a:2}, q=[a,a]     -> pop all, empty -> ans = "a#"
- 'b': count={a:2,b:1}, q=[b]   -> front 'b' (1) -> ans = "a#b"
- 'c': count={a:2,b:1,c:1}, q=[b,c] -> front 'b' (1) -> ans = "a#bb"

COMPLEXITY:
- Time Complexity:  O(N) average — each character is pushed and popped at
                    most once (using int[26] guarantees strict O(N) worst case).
- Space Complexity: O(N) worst case in this queue version (frequency map is
                    bounded to 26 lowercase letters; pushing only when
                    count[ch] == 1 keeps the queue bounded to O(1) / 26 chars).
*/

#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

string firstNonRepeating(const string& A) {
    unordered_map<char, int> count;
    queue<char> q;
    string ans = "";

    for (int i = 0; i < (int)A.length(); i++) {
        char ch = A[i];

        // Step 1: Increase frequency count
        count[ch]++;

        // Step 2: Push into queue to track arrival order
        q.push(ch);

        // Step 3: Remove repeating characters from the front
        while (!q.empty()) {
            if (count[q.front()] > 1) {
                // Repeating character -> discard it
                q.pop();
            } else {
                // First non-repeating character found
                ans.push_back(q.front());
                break;
            }
        }

        // Step 4: If queue emptied, no non-repeating character exists
        if (q.empty()) {
            ans.push_back('#');
        }
    }

    return ans;
}

int main() {
    vector<string> testCases = {
        "aabc",
        "zz",
        "abacbcd"
    };

    for (const string& stream : testCases) {
        cout << "Stream: " << stream << " -> Output: " << firstNonRepeating(stream) << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Stream: aabc -> Output: a#bb
Stream: zz -> Output: z#
Stream: abacbcd -> Output: aabbc#d
*/