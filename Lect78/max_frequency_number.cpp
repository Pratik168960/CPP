/*
LECTURE 78 (PART 2): MAXIMUM FREQUENCY NUMBER
(CodeStudio: Maximum Frequency Number | Free)
(Related LC: LC 3005 - Easy, LC 169 - Easy)

THE GOAL:
- Given an array arr[] of size N, return the element that occurs
  the maximum number of times.
- Tie-Breaker: If multiple elements share the maximum frequency,
  return the one whose FIRST occurrence is at the lowest index.

THE APPROACH (2-Pass with unordered_map):
- Pass 1: Traverse arr[0..n-1]:
          * count[arr[i]]++;
          * maxFreq = max(maxFreq, count[arr[i]]);
- Pass 2: Traverse arr[0..n-1] again (NOT the map, because map order
          is arbitrary and breaks the lowest-index tie rule!):
          * On the FIRST index where (maxFreq == count[arr[i]]):
              maxAns = arr[i];
              break;
- Return maxAns.

SAMPLE INPUT 1 (Tie-break test):
- n = 5
- arr: 1 2 3 1 2
- Frequencies: 1->2, 2->2, 3->1  (maxFreq = 2)
- First in arr with freq 2: 1

SAMPLE INPUT 2 (Negative numbers):
- n = 7
- arr: 4 -5 1 2 -5 4 -5
- Output: -5 (freq 3)

COMPLEXITY:
- Time Complexity:  O(N) average — two linear passes with O(1) avg map ops
- Space Complexity: O(N)         — unordered_map stores frequencies
*/

#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

int maximumFrequency(vector<int> &arr, int n) {
    unordered_map<int, int> count;

    int maxFreq = 0;
    int maxAns = 0;

    // Pass 1: count frequencies and track maximum frequency
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
        maxFreq = max(maxFreq, count[arr[i]]);
    }

    // Pass 2: scan original array to preserve lowest-index tie-breaker
    for (int i = 0; i < n; i++) {
        if (maxFreq == count[arr[i]]) {
            maxAns = arr[i];
            break;
        }
    }

    return maxAns;
}

int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    if (n <= 0) {
        cout << "Array is empty." << endl;
        return 0;
    }

    vector<int> arr(n);
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Maximum frequency number: " << maximumFrequency(arr, n) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (n = 5, arr = 1 2 3 1 2):
Maximum frequency number: 1
*/