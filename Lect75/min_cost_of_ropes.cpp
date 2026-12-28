/*
LECTURE 75 (PROBLEM 4): MINIMUM COST OF ROPES
(Free on GFG | LC 1167: Min Cost to Connect Sticks - Premium)

THE GOAL:
- Given N ropes of different lengths, connect them all into
  one rope. Connecting two ropes costs the sum of their lengths.
  Return the minimum total cost.

THE APPROACH (Greedy + Min Heap):
1. Create a Min Heap of type long long:
     priority_queue<long long, vector<long long>, greater<long long>> pq;
2. Push all N rope lengths into 'pq'.
3. Initialize long long cost = 0.
4. While (pq.size() > 1):
   - Pop two smallest elements 'a' and 'b'.
   - sum = a + b;
   - cost += sum;
   - pq.push(sum);
5. Return cost.

(Use 'long long' everywhere to prevent signed integer overflow.)

SAMPLE INPUT (Video Example):
- n = 4
- arr: 4 3 2 6
- Merges: (2+3)=5, (4+5)=9, (6+9)=15 -> Total = 5 + 9 + 15 = 29

COMPLEXITY:
- Time Complexity:  O(N log N) — N elements pushed/merged with log N heap ops
- Space Complexity: O(N)       — priority queue holds up to N elements
*/

#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

long long minCost(long long arr[], long long n) {
    // create a min heap
    priority_queue<long long, vector<long long>, greater<long long>> pq;

    for (long long i = 0; i < n; i++) {
        pq.push(arr[i]);
    }

    long long cost = 0;

    while (pq.size() > 1) {
        long long a = pq.top();
        pq.pop();

        long long b = pq.top();
        pq.pop();

        long long sum = a + b;
        cost += sum;

        pq.push(sum);
    }

    return cost;
}

int main() {
    long long n;
    cout << "Enter number of ropes: ";
    cin >> n;

    long long* arr = new long long[n];
    cout << "Enter rope lengths: ";
    for (long long i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Minimum cost to connect ropes: " << minCost(arr, n) << endl;

    delete[] arr;
    return 0;
}

/*
EXPECTED OUTPUT (n = 4, arr = 4 3 2 6):
Minimum cost to connect ropes: 29
*/