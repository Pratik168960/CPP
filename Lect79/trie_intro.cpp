/*
LECTURE 79 (PART 1): TRIE IMPLEMENTATION & REMOVAL
(Uppercase 'A' - 'Z' + Homework Deletion with Pruning)

THE GOAL:
- Build a Trie (Prefix Tree) supporting:
  1. insertWord(word)
  2. searchWord(word)
  3. removeWord(word)  [Lecture 79 Homework: mark non-terminal
                        AND free unused nodes to save space]

THE APPROACH:
- TrieNode stores:
  * char data
  * TrieNode* children[26] (initialized to NULL)
  * bool isTerminal        (initialized to false)

- insertUtil(root, word):
  1. Base Case: if (word.length() == 0) -> root->isTerminal = true; return;
  2. index = word[0] - 'A'; (assumes uppercase A-Z)
  3. If root->children[index] != NULL -> reuse existing node.
     Else -> create new TrieNode(word[0]) and attach to root->children[index].
  4. Recurse on (child, word.substr(1)).

- searchUtil(root, word):
  1. Base Case: if (word.length() == 0) -> return root->isTerminal;
  2. index = word[0] - 'A';
  3. If root->children[index] != NULL -> move to child.
     Else -> return false.
  4. Recurse on (child, word.substr(1)).

- removeUtil(curr, word) [Homework - Logic + Space Pruning]:
  1. Base Case: if (word.length() == 0):
     * If (!curr->isTerminal) -> return false (word not complete).
     * Set curr->isTerminal = false.
     * Return true if node has no children (safe for parent to delete).
  2. If child for word[0] is NULL -> return false (word absent).
  3. If recursive call says child can be deleted:
     * delete child; curr->children[index] = NULL;
     * Return (!curr->isTerminal && !hasChildren(curr)).
  4. Root node ('\0') is NOT deleted because removeWord() ignores
     the top-level return value.

COMPLEXITY (L = length of word):
- Conceptually (and with index passing): Time O(L) for insert/search/remove
- With word.substr(1) copies:             Time O(L^2) strictly
- Space Complexity: O(L) recursion stack; total Trie memory up to
  O(total characters * 26) in worst case (no shared prefixes)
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

        // assumption: word will be in CAPS ('A' - 'Z')
        int index = word[0] - 'A';
        TrieNode* child;

        if (root->children[index] != NULL) {
            // present
            child = root->children[index];
        } else {
            // absent
            child = new TrieNode(word[0]);
            root->children[index] = child;
        }

        // recursion
        insertUtil(child, word.substr(1));
    }

    void insertWord(string word) {
        insertUtil(root, word);
    }

    // ---------------- SEARCH ----------------
    bool searchUtil(TrieNode* root, string word) {
        // base case
        if (word.length() == 0) {
            return root->isTerminal;
        }

        int index = word[0] - 'A';
        TrieNode* child;

        if (root->children[index] != NULL) {
            // present
            child = root->children[index];
        } else {
            // absent
            return false;
        }

        // recursion
        return searchUtil(child, word.substr(1));
    }

    bool searchWord(string word) {
        return searchUtil(root, word);
    }

    // ---------------- REMOVE (HOMEWORK + PRUNING) ----------------
    bool hasChildren(TrieNode* node) {
        for (int i = 0; i < 26; i++) {
            if (node->children[i] != NULL) {
                return true;
            }
        }
        return false;
    }

    // Returns true if 'curr' is no longer needed and can be deleted by its parent
    bool removeUtil(TrieNode* curr, string word) {
        // base case
        if (word.length() == 0) {
            if (!curr->isTerminal) {
                return false; // word not present as a complete word
            }
            curr->isTerminal = false;
            return !hasChildren(curr);
        }

        int index = word[0] - 'A';
        TrieNode* child = curr->children[index];
        if (child == NULL) {
            return false; // word absent
        }

        bool shouldDeleteChild = removeUtil(child, word.substr(1));

        if (shouldDeleteChild) {
            delete child;
            curr->children[index] = NULL;
            return (!curr->isTerminal && !hasChildren(curr));
        }

        return false;
    }

    void removeWord(string word) {
        removeUtil(root, word);
    }
};

int main() {
    Trie* t = new Trie();

    // Sample words from video
    t->insertWord("ARM");
    t->insertWord("DO");
    t->insertWord("TIME");

    cout << "Search TIME: " << t->searchWord("TIME") << endl;
    cout << "Search TIM:  " << t->searchWord("TIM") << endl;
    cout << "Search DO:   " << t->searchWord("DO") << endl;

    // Remove complete word "DO" (prunes unused nodes 'O' and 'D')
    t->removeWord("DO");
    cout << "Search DO after removing DO:     " << t->searchWord("DO") << endl;

    // Attempt to remove prefix "TIM" (must NOT affect "TIME")
    t->removeWord("TIM");
    cout << "Search TIME after removing TIM:  " << t->searchWord("TIME") << endl;

    // Remove "TIME"
    t->removeWord("TIME");
    cout << "Search TIME after removing TIME: " << t->searchWord("TIME") << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Search TIME: 1
Search TIM:  0
Search DO:   1
Search DO after removing DO:     0
Search TIME after removing TIM:  1
Search TIME after removing TIME: 0
*/