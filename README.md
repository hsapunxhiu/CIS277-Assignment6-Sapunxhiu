# CIS277-Assignment6-Sapunxhiu

## Student
- Name: Hana Sapunxhiu

## Design
### Initial Plan
- **Bucket selection:** Every time a value is taken, the program will compute `key % bucketCount()` to pick the bucket index in `buckets_` that the value will be stored in.
- **Collision vs. repeated key:** A **collision** occurs when two different keys produce the same bucket index; both are stored in the same bucket vector. A **repeated key** occurs when `put` receives a key that already exists in that bucket; its value is overwritten in place and `put` returns `false`.
- **To find a value within a bucket:** The program will linearly scan only the vector at `buckets_[key % bucketCount()]` and compare `entry.first == key`.
- **Update:** In `put`, if the key is found in its home bucket, `entry.second = value` will be overwritten and leave `entryCount_` unchanged.
- **Erase without removing neighbors:** After locating the matching key's index `i` in its home bucket vector, the program will call `bucket.erase(bucket.begin() + i)`. All other entries in that vector remain intact.
- **Entry count changes:** `entryCount_` increments by `1` only when `put` inserts a new key, and decrements by `1` only when `erase` finds and removes an existing key.

### Hand-Drawn Prediction (7 Buckets)
**After inserting `(10, Library)`, `(17, Tutoring)`, `(11, Cafeteria)`, `(24, Computer Lab)`:**
- Bucket 0: `[]`
- Bucket 1: `[]`
- Bucket 2: `[]`
- Bucket 3: `[(10, Library), (17, Tutoring), (24, Computer Lab)]`
- Bucket 4: `[(11, Cafeteria)]`
- Bucket 5: `[]`
- Bucket 6: `[]`

**After updating key 17 to `Math Center`:**
- Bucket 3: `[(10, Library), (17, Math Center), (24, Computer Lab)]`
- Bucket 4: `[(11, Cafeteria)]` (all other buckets empty)

**After deleting key 17:**
- Bucket 3: `[(10, Library), (24, Computer Lab)]`
- Bucket 4: `[(11, Cafeteria)]` (all other buckets empty)

## How to Compile
```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```
## How to Run
On macOS/Linux:
```bash
./room_directory
./student_tests
python3 validate.py
```
On Windows PowerShell:
```bash
.\room_directory.exe
.\student_tests.exe
python validate.py
```
## Tests and Results
./student_tests
```text
[PASS] Empty directory has size 0
[PASS] Default bucketCount is 7
[PASS] find missing key returns nullopt
[PASS] erase missing key returns false
[PASS] size remains 0 after failed erase
[PASS] put(10, Library) returns true
[PASS] put(17, Tutoring) returns true
[PASS] put(11, Cafeteria) returns true
[PASS] put(24, Computer Lab) returns true
[PASS] size is 4 after 4 inserts
[PASS] find(17) returns Tutoring
[PASS] find(31) returns nullopt despite occupied bucket 3
[PASS] put(17, Math Center) returns false (update)
[PASS] find(17) returns Math Center
[PASS] size remains 4 after update
[PASS] erase(17) returns true
[PASS] find(17) returns nullopt after erase
[PASS] size is 3 after erase
[PASS] find(10) still returns Library
[PASS] find(24) still returns Computer Lab
[PASS] erase(17) again returns false
[PASS] size remains 3 after second erase
[PASS] re-insert put(17, Advising) returns true
[PASS] find(17) returns Advising
[PASS] size is 4 after re-insert
[PASS] Custom bucketCount is 3
[PASS] Insert colliding keys 2, 5, 8 into 3 buckets
[PASS] size is 3
[PASS] erase middle colliding key 5 returns true
[PASS] size is 2 after erasing 5
[PASS] find(5) returns nullopt
[PASS] key 2 survives erase(5)
[PASS] key 8 survives erase(5)
[PASS] put(0, "") returns true
[PASS] size is 1 after inserting key 0
[PASS] find(0) returns present empty string, distinct from nullopt
[PASS] erase(0) returns true
[PASS] find(0) returns nullopt after erase
[PASS] put(0, Lobby)
[PASS] put(5, empty)
[PASS] update key 5 from empty string
[PASS] find(5) returns Help Desk
[PASS] erase(0) from front of bucket 0
[PASS] key 5 survives erase(0)
[PASS] re-insert key 0 returns true
[PASS] final size is 2
```

## Analysis Questions
1. Which of the four classroom keys collide with 7 buckets? Show their hash calculations. Explain why that differs from inserting key 17 twice.

Answer: Keys 10, 17, and 24 all collide in bucket 3.
- 10 % 7 = 3
- 17 % 7 = 3
- 24 % 7 = 3
- 11 % 7 = 4 (no collision)
This differs from inserting key 17 twice because a collision stores distinct keys (10, 17, 24) side-by-side in the same bucket, increasing its size. Inserting key 17 twice updates the existing entry's value in place and leaves its size unchanged.

2. Explain how deleting 17 preserves 10 and 24 in your chaining implementation. Point to the relevant code.

Answer: In RoomDictionary::erase, buckets_[key % bucketCount()] is scanned for bucket[i].first == key. Once found, bucket.erase(bucket.begin() + static_cast<std::ptrdiff_t>(i)) removes only that single element from the bucket's std::vector and shifts subsequent elements left. Entries 10 (index 0) and 24 (shifted to index 1) remain untouched.

3. For a separate table with 7 slots and linear probing, insert keys 10, 17, 11, and 24 in that order. Draw slots 0–6. Delete 17 using a tombstone. Trace the slot numbers checked while looking up 24 and explain why lookup continues through the tombstone. This question is a written trace, not a second implementation.

Answer: 
```text
10 % 7 = 3 -> placed in slot 3
17 % 7 = 3 -> slot 3 occupied -> placed in slot 4
11 % 7 = 4 -> slot 4 occupied -> placed in slot 5
24 % 7 = 3 -> slots 3, 4, 5 occupied -> placed in slot 6
Table after deleting 17 with a tombstone:
Slot 0: empty
Slot 1: empty
Slot 2: empty
Slot 3: 10
Slot 4: <TOMBSTONE> (was 17)
Slot 5: 11
Slot 6: 24
```
Trace while looking up 24: Checks lot 3 (10, not a match) -> slot 4 (<TOMBSTONE>, keep probing) -> slot 5 (11, not a match) -> slot 6 (24, found). Lookup continues through the tombstone because stopping at a deleted slot would falsely report that 24 is missing even though it was placed further down the probe sequence.

4. Compute the load factor after the four original insertions using alpha = entries / buckets. State the expected cost of put/find/erase with a well-distributed hash and controlled load factor, and the worst case when keys all collide. Explain how that applies to this fixed-capacity table as more entries are added. Include time bounds for size and bucketCount and O(n + m) table space, with n entries and m buckets.

Answer: 
After the 4 original insertions into 7 buckets: $\alpha = \text{entries} / \text{buckets} = 4 / 7 \approx 0.57$. The expected cost of put/find/erase with a well-distributed hash and controlled load factor is $O(1)$ average time. Worst-case cost when all keys collide into one bucket: $O(n)$ linear scan of that bucket. Because this table has a fixed capacity ($m = 7$) and does not resize, as more entries ($n$) are added, $\alpha = n / m$ grows linearly and operations degrade toward $O(n)$. size() and bucketCount() are both $O(1)$ time. Table space takes $O(n + m)$, where $n$ is the number of stored entries and $m$ is the number of buckets.


## AI Usage
Gemini was used to check my initial code for RoomDictionary.cpp, including assistance with updating existing keys with RoomDictionary::put() without changing the size. Gemini also built the initial code structure for main.cpp and student_tests. To verifiy the program, I doubled checked for all necessary functions, and looked for expected outputs and verified with student_tests and validate.py.





