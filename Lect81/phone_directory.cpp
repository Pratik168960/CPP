/*
LECTURE 81: IMPLEMENT A PHONE DIRECTORY USING TRIE
(CodeStudio / GFG: Hard | Closest LC: LC 1268 - Medium)

THE GOAL:
- Given a list of N lowercase contact strings and a query string
  'queryStr', return all matching contacts (in lexicographical order)
  for every prefix of 'queryStr' as the user types character by character.

THE APPROACH (Trie + 'prev' Pointer + Lexicographical DFS):
- Step 1: Insert all contacts from 'contactList' into a lowercase Trie.
- Step 2: getSuggestions(queryStr):
  * Initialize TrieNode* prev = root, string prefix = "".
  * For each character 'lastch' in queryStr:
    - prefix.push_back(lastch);
    - curr = prev->children[lastch - 'a'];
    - If (curr == NULL) -> break;
      (For GFG: push {"0"} for this and all remaining prefixes.)
    - Else:
        vector<string> temp;
        printSuggestions(curr, temp, prefix);
        output.push_back(temp);
        temp.clear();
        prev = curr;  // advance pointer so we never re-scan from root!
- Step 3: printSuggestions(curr, temp, prefix):
  * If (curr->isTerminal) -> temp.push_back(prefix);
    (NO 'return;' here! A word like "cod" can still be a prefix
     of longer words like "codding", "code", and "coding".)
  * Loop ch from 'a' to 'z' (guarantees sorted output without sorting):
    - If curr->children[ch - 'a'] != NULL:
        prefix.push_back(ch);
        printSuggestions(next, temp, prefix);
        prefix.pop_back();  // backtrack for next sibling character

NOTE FOR LEETCODE 1268 (Search Suggestions System):
- Stop DFS as soon as (temp.size() == 3) for each prefix.
- If a prefix has no match (curr == NULL), push empty vectors {} for
  remaining prefixes instead of breaking early.

SAMPLE INPUT 1 (Video Main Example):
- n = 5
- contacts: cod coding codding code coly
- query:    coding

SAMPLE INPUT 2 (Video Example 2):
- n = 2
- contacts: ninjas coding
- query:    ninja

COMPLEXITY (N = contacts, M = avg word / query length):
- Time Complexity:  O(N * M^2) worst case
- Space Complexity: O(N * M) for Trie (output can reach O(N * M^2))
*/

#include <iostream>
#include <string>
#include <vector>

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

        // assumption: lowercase English letters ('a' - 'z')
        int index = word[0] - 'a';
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

    // ---------------- COLLECT SUGGESTIONS (DFS) ----------------
    void printSuggestions(TrieNode* curr, vector<string> &temp, string &prefix) {
        if (curr->isTerminal) {
            temp.push_back(prefix);
            // HOMEWORK: Do NOT return here — longer words may exist below!
        }

        for (char ch = 'a'; ch <= 'z'; ch++) {
            TrieNode* next = curr->children[ch - 'a'];

            if (next != NULL) {
                prefix.push_back(ch);
                printSuggestions(next, temp, prefix);
                prefix.pop_back();
            }
        }
    }

    // ---------------- INCREMENTAL PREFIX SEARCH ----------------
    vector<vector<string>> getSuggestions(string str) {
        TrieNode* prev = root;
        vector<vector<string>> output;
        string prefix = "";

        for (int i = 0; i < str.length(); i++) {
            char lastch = str[i];
            prefix.push_back(lastch);

            // check for lastch under prev node
            TrieNode* curr = prev->children[lastch - 'a'];

            // if not found
            if (curr == NULL) {
                break;
            }

            // if found, collect all suggestions in sorted order
            vector<string> temp;
            printSuggestions(curr, temp, prefix);

            output.push_back(temp);
            temp.clear();
            prev = curr;
        }

        return output;
    }
};

vector<vector<string>> phoneDirectory(vector<string> &contactList, string &queryStr) {
    // step 1: creation of trie
    Trie* t = new Trie();

    // step 2: insert all contacts in trie
    for (int i = 0; i < contactList.size(); i++) {
        string str = contactList[i];
        t->insertWord(str);
    }

    // step 3: return suggestions for every matching prefix
    return t->getSuggestions(queryStr);
}

int main() {
    int n;
    cout << "Enter number of contacts: ";
    cin >> n;

    vector<string> contactList(n);
    cout << "Enter " << n << " lowercase contacts: ";
    for (int i = 0; i < n; i++) {
        cin >> contactList[i];
    }

    string queryStr;
    cout << "Enter query string: ";
    cin >> queryStr;

    vector<vector<string>> ans = phoneDirectory(contactList, queryStr);

    cout << "\nSuggestions:" << endl;
    if (ans.empty()) {
        cout << "No suggestions found" << endl;
    } else {
        for (int i = 0; i < ans.size(); i++) {
            cout << queryStr.substr(0, i + 1) << " -> ";
            for (int j = 0; j < ans[i].size(); j++) {
                cout << ans[i][j] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}

/*
EXPECTED OUTPUT (n = 5: cod coding codding code coly, query = coding):
Suggestions:
c -> cod codding code coding coly 
co -> cod codding code coding coly 
cod -> cod codding code coding 
codi -> coding 
codin -> coding 
coding -> coding 
*/