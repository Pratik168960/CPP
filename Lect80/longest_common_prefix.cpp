/*
LECTURE 80: LONGEST COMMON PREFIX (LCP)
(LeetCode 14 - Easy | CodeStudio: Longest Common Prefix)

THE GOAL:
- Given N strings in arr[], find and return the Longest Common
  Prefix shared by all strings (return "" if no common prefix).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Iterative Character Comparison (Optimal Space)
  2. Approach 2: Trie using 'childCount'

THE APPROACH:
- Approach 1 (Iterative):
  1. Loop i from 0 to arr[0].length() - 1; set ch = arr[0][i], match = true.
  2. Compare 'ch' with arr[j][i] for all remaining strings j = 1 .. n - 1.
     If (arr[j].size() <= i || ch != arr[j][i]) -> match = false; break;
  3. If (!match) -> break; else -> ans.push_back(ch).

- Approach 2 (Trie with childCount):
  1. Add 'int childCount' (default 0) to TrieNode.
  2. During insertUtil(), increment root->childCount whenever a NEW
     child node is created.
  3. Insert all N strings into the Trie.
  4. Walk down the Trie following arr[0]:
     * Stop if curr->isTerminal is true (a word ended here).
     * While curr->childCount == 1, append ch to 'ans' and advance.
     * Otherwise (branching point or no child), break.

NOTE FOR LEETCODE 14:
- Submit longestCommonPrefixIterative() by renaming arr -> strs and
  computing n = strs.size(). (Assumes lowercase 'a'-'z' for Approach 2.)

SAMPLE INPUT 1 (Video Example 1):
- n = 4
- strings: coding codezen codingninja coders
- Output:  cod

SAMPLE INPUT 2 (Video Example 2):
- n = 3
- strings: ninja night nil
- Output:  ni

COMPLEXITY (N = number of strings, M = max/first string length):
- Approach 1 (Iterative): Time O(M * N) | Space O(1) aux (O(M) for 'ans')
- Approach 2 (Trie):      Time O(M * N) conceptually (O(M^2 * N) with substr)
                          Space O(M * N) worst case
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ========================================================
// APPROACH 1: ITERATIVE COMPARISON
// Time: O(M * N) | Space: O(1) auxiliary
// ========================================================
string longestCommonPrefixIterative(vector<string> &arr, int n) {
    string ans = "";
    if (n == 0) {
        return ans;
    }

    // traversing all characters of first string
    for (int i = 0; i < (int)arr[0].length(); i++) {
        char ch = arr[0][i];
        bool match = true;

        // comparing ch with rest of the strings
        for (int j = 1; j < n; j++) {
            // not match (or current string has no i-th character)
            if ((int)arr[j].size() <= i || ch != arr[j][i]) {
                match = false;
                break;
            }
        }

        if (match == false) {
            break;
        } else {
            ans.push_back(ch);
        }
    }

    return ans;
}

// ========================================================
// APPROACH 2: TRIE USING childCount
// Time: O(M * N) [O(M^2 * N) with substr] | Space: O(M * N)
// ========================================================
class TrieNode {
public:
    char data;
    TrieNode* children[26];
    int childCount;
    bool isTerminal;

    TrieNode(char ch) {
        data = ch;
        for (int i = 0; i < 26; i++) {
            children[i] = NULL;
        }
        childCount = 0;
        isTerminal = false;
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode('\0');
    }

    void insertUtil(TrieNode* root, string word) {
        // base case
        if (word.length() == 0) {
            root->isTerminal = true;
            return;
        }

        // assumption: word will be in lowercase ('a' - 'z')
        int index = word[0] - 'a';
        TrieNode* child;

        if (root->children[index] != NULL) {
            // present
            child = root->children[index];
        } else {
            // absent
            child = new TrieNode(word[0]);
            root->childCount++;
            root->children[index] = child;
        }

        // recursion
        insertUtil(child, word.substr(1));
    }

    void insertWord(string word) {
        insertUtil(root, word);
    }

    void lcp(string str, string &ans) {
        TrieNode* curr = root;

        for (int i = 0; i < (int)str.length(); i++) {
            char ch = str[i];

            if (curr->isTerminal) {
                break;
            }

            if (curr->childCount == 1) {
                ans.push_back(ch);
                // aage badh jao
                int index = ch - 'a';
                curr = curr->children[index];
            } else {
                break;
            }
        }
    }
};

string longestCommonPrefixTrie(vector<string> &arr, int n) {
    if (n == 0) {
        return "";
    }

    Trie* t = new Trie();

    // insert all strings into trie
    for (int i = 0; i < n; i++) {
        t->insertWord(arr[i]);
    }

    string first = arr[0];
    string ans = "";

    t->lcp(first, ans);
    return ans;
}

int main() {
    int n;
    cout << "Enter number of strings: ";
    cin >> n;

    vector<string> arr(n);
    cout << "Enter " << n << " lowercase strings: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "LCP (Approach 1 - Iterative): "
         << longestCommonPrefixIterative(arr, n) << endl;
    cout << "LCP (Approach 2 - Trie):      "
         << longestCommonPrefixTrie(arr, n) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (n = 4: coding codezen codingninja coders):
LCP (Approach 1 - Iterative): cod
LCP (Approach 2 - Trie):      cod
*/