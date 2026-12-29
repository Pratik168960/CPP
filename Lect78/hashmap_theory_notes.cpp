/*
=====================================================================
LECTURE 78 (PART 3): HASHMAPS BEHIND THE SCENES
(Theory Notes: Bucket Array, Hash Function, Collisions & Complexity)
=====================================================================
1. BUCKET ARRAY
=====================================================================
- A normal array used to store key-value entries at indices 0..(b-1).
- Each slot of this array is called a "bucket".

  Index:   [ 0 ]  [ 1 ]  [ 2 ]  [ 3 ]  [ 4 ]  [ 5 ]  [ 6 ]
  Bucket:   V1     V2     V3     V4     V5     V6     V7

- Problem: How do we map non-integer keys like "singh", "pratik",
  or Node* pointers to a valid array index in [0, bucketSize - 1]?
- Answer: A Hash Function!

=====================================================================
2. HASH FUNCTION = HASH CODE + COMPRESSION FUNCTION
=====================================================================

   key (e.g. "singh")
          |
          v
   [  Hash Code  ]         --> converts any key type into an integer
          |
          v
   integer (e.g. 927...)
          |
          v
   [ Compression Func ]    --> brings integer into [0, bucketSize - 1]
          |                    (commonly: hashCode % bucketSize)
          v
   valid bucket index (0 .. 6 if bucketSize = 7)

--- Part A: Hash Code ---
- Job 1: Convert key (string, char, custom object, pointer) to int.
- Job 2: Ensure UNIFORM DISTRIBUTION so different keys spread evenly
         across buckets (fewer collisions).

Examples of Hash Code designs discussed in the lecture:
1. Identity Function:
   - Returns the input itself (works when key is already a small int).
   - e.g. hashCode(5) = 5.

2. Sum of ASCII Values (for strings):
   - e.g. "singh" -> 's' + 'i' + 'n' + 'g' + 'h'
   - Drawback: Anagrams or similar strings (e.g. "abc" and "cba")
     produce the exact same sum -> HIGH collision risk!

3. Weighted / Polynomial Rolling Formula (better distribution):
   - Multiply each character by increasing powers of a base 'p'
     (e.g. p = 31 or 37, a small prime):
     "singh" -> 'b'*p^5 + 'a'*p^4 + 'b'*p^3 + 'b'*p^2 + 'a'*p^1 + 'r'*p^0
   - Now character ORDER matters too, so "abc" != "cba".
   - (In real implementations, take % M at each step to avoid overflow.)

--- Part B: Compression Function ---
- Takes the integer from Hash Code and compresses it into array range:
    index = hashCode % bucketSize
  (With possibly negative ints in C++, use abs or handle sign safely.)
- Best practice: Pick bucketSize as a PRIME number (e.g. 7 in lecture,
  or larger primes in real tables) for much more uniform distribution.

=====================================================================
3. COLLISION & COLLISION HANDLING
=====================================================================
- Collision: When two DIFFERENT keys map to the SAME bucket index!
  e.g. hash("singh") % 7 == 3  AND  hash("pratik") % 7 == 3.

- Two main families of collision handling:

  [A] Open Hashing  (also called: Separate Chaining / Closed Addressing)
  [B] Open Addressing (also called: Closed Hashing)

  *** EXAM / INTERVIEW TERMINOLOGY TRAP ***
  - Remember the standard textbook mapping for MCQs & interviews:
      * Separate Chaining (linked list per bucket)
          = Open Hashing  = Closed Addressing
      * Probing (Linear / Quadratic / Double Hashing)
          = Closed Hashing = Open Addressing

---------------------------------------------------------------------
[A] OPEN HASHING / SEPARATE CHAINING
---------------------------------------------------------------------
- Idea: Store multiple colliding keys at the SAME bucket index by
  making each bucket hold the HEAD of a Linked List.

  Bucket Array (size = 7):
    [0] -> NULL
    [1] -> ("mera", 2) -> NULL
    [2] -> NULL
    [3] -> ("singh", 3) -> ("pratik", 2) -> NULL   <-- collision chained!
    [4] -> NULL
    [5] -> NULL
    [6] -> NULL

- On insert: Compute index -> append/insert node in that bucket's list.
- On search/delete: Compute index -> scan only that short linked list.
- Very effective and widely used when paired with a good hash function
  and prime bucket size.

---------------------------------------------------------------------
[B] OPEN ADDRESSING (PROBING)
---------------------------------------------------------------------
- Idea: No linked lists. If the target bucket is already occupied,
  probe for the NEXT EMPTY slot inside the bucket array itself!

- General Probing Formula:
    H_i(a) = (h(a) + f(i)) % bucketSize
  where:
    * h(a) = initial hash index
    * i    = attempt number (0, 1, 2, 3, ...)
    * f(i) = probing function

  1. Linear Probing:  f(i) = i
     - Suppose h(key) = 7 and slot 7 is occupied:
         * i = 0 -> check 7 + 0 = 7   (occupied)
         * i = 1 -> check 7 + 1 = 8   (occupied)
         * i = 2 -> check 7 + 2 = 9   (empty -> INSERT here!)
     - Downside: Keys tend to clump together (primary clustering).

  2. Quadratic Probing:  f(i) = i * i   (i^2)
     - Suppose h(key) = 7 and slots 7, 8 are occupied:
         * i = 0 -> check 7 + 0^2 = 7   (occupied)
         * i = 1 -> check 7 + 1^2 = 8   (occupied)
         * i = 2 -> check 7 + 2^2 = 11  (empty -> INSERT here!)
     - Spreads probes out more than linear probing.

  3. Custom / Other Probing Functions:
     - Lecture briefly notes you can design custom f(i) too
       (e.g. combining linear + quadratic terms like i + i^2),
       though in standard DSA the third classic method is Double Hashing.

=====================================================================
4. TIME COMPLEXITY ANALYSIS (WHY O(1)?)
=====================================================================
Suppose we store words like "mera", "bhai", "pratik", "singh", "bro"...
Let:
  - n = total number of entries (keys) in the Hashmap
  - k = average length of a word / key
  - b = total number of buckets (boxes) in the bucket array

Step 1: Hash Code calculation
  - Takes O(k) time to process a key of length k.
  - Assumption: Usually n >> k (huge number of entries, short keys),
    so O(k) is treated as constant -> O(1).

Step 2: Bucket traversal (in Separate Chaining)
  - Worst-case fear: What if ALL 'n' keys collide into the SAME bucket?
    Then linked list length = n -> traversal becomes O(n)!
  - In practice (with a good hash code + uniform distribution):
    Average number of entries per bucket = n / b  (Load Factor).

=====================================================================
5. LOAD FACTOR & REHASHING
=====================================================================
- Load Factor = n / b
    * n = current number of entries stored in map
    * b = total number of buckets available

- Rule of Thumb maintained in practice:
      n / b  <  0.7

  Example:
    - If n = 100 entries are expected, exact threshold is:
        b > 100 / 0.7  =>  b >= 143 buckets
      (In the video, sir casually says ~120 as a quick rough illustration
       of having more boxes than entries; exact 0.7 threshold is 143.)
    - With n / b < 0.7, every bucket holds < 1 entry on average,
      so lookup / insert / delete traverse ~1 node -> Avg O(1)!

- What happens when 'n' keeps growing and (n / b) >= 0.7?
  ==> REHASHING!
  Steps:
    1. Increase bucket array size (typically DOUBLE it: b -> 2*b,
       or next prime around 2*b).
    2. Recompute bucket indices for ALL existing 'n' entries using
       the new bucketSize (compression changes!) and insert them into
       the new bucket array.
    3. Free the old bucket array.

  - Because rehashing happens rarely (only when capacity doubles),
    amortized average time remains O(1) for insert!
  - Same average O(1) reasoning applies to SEARCH and DELETE as well.

=====================================================================
6. QUICK COMPARISON: unordered_map vs map (Recap)
=====================================================================
  Feature            | unordered_map            | map
  -------------------|--------------------------|----------------------
  Internal Structure | Hash Table (Buckets)     | Balanced BST (RB Tree)
  Key Order          | Unordered / random       | Sorted ascending
  Insert / Search    | Avg O(1) | Worst O(n)    | O(log n)
  Delete (Erase)     | Avg O(1) | Worst O(n)    | O(log n)


- Core Definition :
  "A Hash Table is a data structure that stores data in key-value
   format using a hash function so that accessing, inserting, and
   deleting values becomes very fast — average O(1)."

*/
