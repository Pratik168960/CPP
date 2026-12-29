/*
LECTURE 79 (PART 2): IMPLEMENT TRIE (PREFIX TREE)
(LeetCode 208 - Medium | CodeStudio: Implement Trie)

THE GOAL:
- Implement a Trie supporting lowercase English words ('a' - 'z'):
  1. insert(word)       — inserts word into the Trie
  2. search(word)       — returns true only if full word exists
  3. startsWith(prefix) — returns true if any word starts with prefix

KEY DIFFERENCE: search() vs startsWith():
- searchUtil base case:  return root->isTerminal;
- prefixUtil base case:  return true;
  (Everything else in the traversal is identical!)

NOTE FOR LEETCODE 208:
- Copy 'class TrieNode' and 'class Trie' directly — matches the
  exact LeetCode 208 method signatures!

SAMPLE INPUT (CodeStudio query format: 1=insert, 2=search, 3=startsWith):
5
1 hello
1 help
2 help
2 hel
3 hel

COMPLEXITY (L = length of word / prefix):
- Conceptually (and with index passing): Time O(L) per operation
- With word.substr(1) copies:             Time O(L^2) strictly
- Space Complexity: O(L) recursion stack per call
*/

#include <iostream>
#include <string>

using namespace std;

class TrieNode {
public:
    char data;
    TrieNode* children[26];
    bool isTerminal;

    TrieNode(char ch) {
        data = ch;
        for (int i = 0; i < 26; i++) {
            children[i] = NULL;
        }
        isTerminal = false;
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode('\0');
    }

    // ---------------- INSERT ----------------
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
            child = root->children[index];
        } else {
            child = new TrieNode(word[0]);
            root->children[index] = child;
        }

        insertUtil(child, word.substr(1));
    }

    void insert(string word) {
        insertUtil(root, word);
    }

    // ---------------- SEARCH ----------------
    bool searchUtil(TrieNode* root, string word) {
        // base case
        if (word.length() == 0) {
            return root->isTerminal;
        }

        int index = word[0] - 'a';
        TrieNode* child;

        if (root->children[index] != NULL) {
            child = root->children[index];
        } else {
            return false;
        }

        return searchUtil(child, word.substr(1));
    }

    bool search(string word) {
        return searchUtil(root, word);
    }

    // ---------------- STARTS WITH (PREFIX) ----------------
    bool prefixUtil(TrieNode* root, string word) {
        // base case: entire prefix matched
        if (word.length() == 0) {
            return true;
        }

        int index = word[0] - 'a';
        TrieNode* child;

        if (root->children[index] != NULL) {
            child = root->children[index];
        } else {
            return false;
        }

        return prefixUtil(child, word.substr(1));
    }

    bool startsWith(string prefix) {
        return prefixUtil(root, prefix);
    }
};

int main() {
    Trie t;

    int q;
    cout << "Enter number of queries (1=insert, 2=search, 3=startsWith): ";
    cin >> q;

    while (q--) {
        int type;
        string word;
        cin >> type >> word;

        if (type == 1) {
            t.insert(word);
        } else if (type == 2) {
            cout << (t.search(word) ? "true" : "false") << endl;
        } else if (type == 3) {
            cout << (t.startsWith(word) ? "true" : "false") << endl;
        }
    }

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above):
true
false
true
*/