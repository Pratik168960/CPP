/*
LECTURE 78 (PART 1): HASHMAPS IN C++ (STL DEMO)
(unordered_map vs map)

THE GOAL:
- Practice all core C++ STL hashmap operations covered in Lecture 78:
  1. Creation of unordered_map<string, int>
  2. Insertion (3 ways: make_pair, pair constructor, [] operator)
  3. Updating an existing key (unique keys only — no duplicates)
  4. Searching: [] vs .at() (and the missing-key trap!)
  5. size(), count(), erase()
  6. Traversal via range-based for loop AND explicit iterator
  7. Difference between unordered_map (O(1) avg) and map (O(log N), sorted)

KEY TRAP (Line Order Matters!):
- m.at("unknownKey") BEFORE creating it -> throws out_of_range error!
- m["unknownKey"]                       -> creates {"unknownKey", 0} & returns 0!
- m.at("unknownKey") AFTER m["..."]     -> returns 0 safely (size increased by 1).

COMPLEXITY:
- unordered_map: Avg O(1) for insert/search/erase | Arbitrary order
- map (BST):     O(log N) for insert/search/erase | Sorted by key
*/

#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    // 1. Creation
    unordered_map<string, int> m;

    // 2. Insertion (3 ways)
    // Way 1
    pair<string, int> p = make_pair("singh", 3);
    m.insert(p);

    // Way 2
    pair<string, int> pair2("pratik", 2);
    m.insert(pair2);

    // Way 3
    m["my"] = 1;

    // Updating existing key (overwrites 1 -> 2, no duplicate key created)
    m["my"] = 2;

    // 3. Searching
    cout << "m[\"my\"]: " << m["my"] << endl;
    cout << "m.at(\"singh\"): " << m.at("singh") << endl;

    // Uncommenting the line below BEFORE m["unknownKey"] throws out_of_range:
    // cout << m.at("unknownKey") << endl;

    // Accessing missing key via [] creates an entry with default value 0
    cout << "m[\"unknownKey\"]: " << m["unknownKey"] << endl;
    cout << "m.at(\"unknownKey\") after []: " << m.at("unknownKey") << endl;

    // 4. Size
    cout << "Size before erase: " << m.size() << endl;

    // 5. To check presence: count() returns 0 (absent) or 1 (present)
    cout << "Count of \"bro\": " << m.count("bro") << endl;
    cout << "Count of \"pratik\": " << m.count("pratik") << endl;

    // 6. Erase
    m.erase("pratik");
    cout << "Size after erasing \"pratik\": " << m.size() << endl;

    // 7. Traversal - Method 1: range-based for loop
    cout << "\nunordered_map (range-based loop - arbitrary order):" << endl;
    for (auto i : m) {
        cout << i.first << " " << i.second << endl;
    }

    // Traversal - Method 2: explicit iterator
    cout << "\nunordered_map (iterator):" << endl;
    unordered_map<string, int>::iterator it = m.begin();
    while (it != m.end()) {
        cout << it->first << " " << it->second << endl;
        it++;
    }

    // 8. Comparison with ordered map (BST-based -> sorted keys)
    map<string, int> orderedMap;
    orderedMap["my"] = 2;
    orderedMap["singh"] = 3;
    orderedMap["pratik"] = 2;
    orderedMap["unknownKey"] = 0;

    cout << "\nordered map (sorted by key):" << endl;
    map<string, int>::iterator it2 = orderedMap.begin();
    while (it2 != orderedMap.end()) {
        cout << it2->first << " " << it2->second << endl;
        it2++;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
(unordered_map iteration order may vary across runs/compilers)
m["my"]: 2
m.at("singh"): 3
m["unknownKey"]: 0
m.at("unknownKey") after []: 0
Size before erase: 4
Count of "bro": 0
Count of "pratik": 1
Size after erasing "pratik": 3

unordered_map (range-based loop - arbitrary order):
unknownKey 0
my 2
singh 3

unordered_map (iterator):
unknownKey 0
my 2
singh 3

ordered map (sorted by key):
singh 3
pratik 2
my 2
unknownKey 0
*/