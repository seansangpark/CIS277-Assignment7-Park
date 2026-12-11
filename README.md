# CIS-277 Assignment 7: Campus Directory Sorting

## Student

Sean Park

## Design

Initial plan. Merge sort. Split the vector, sort each half, then merge. Compare location names with case-sensitive `std::string` order. When the names match, the smaller room ID comes first. When both keys match, copy the left record. An empty name sorts first. ID 0 is a normal ID.

Prediction for the five records, separate from the results:

```text
Before           After
24 Computer Lab  11 Cafeteria
31 Library       24 Computer Lab
17 Tutoring      10 Library
10 Library       31 Library
11 Cafeteria     17 Tutoring
```

Cafeteria, then Computer Lab, then Library 10 before Library 31, then Tutoring.

## How to Compile

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
```

## How to Run

```bash
./directory_demo
./student_tests
python3 validate.py
```

In Windows PowerShell, run `.\directory_demo.exe` and `.\student_tests.exe` after building.

## Tests and Results

`./directory_demo` printed the five rooms in the predicted order. `./student_tests` passed. `python3 validate.py` passed.

| Case | Expected | Actual |
| --- | --- | --- |
| Five rooms | 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring | pass |
| Empty | no records | pass |
| One room | 17 Tutoring | pass |
| Sorted input | same five rooms | pass |
| Reverse sorted | same five rooms | pass |
| Empty name and ID 0 | 0 blank, 12 Gym, 3 Lab, 7 Lab | pass |

Public checks also passed: empty, one room, two out of order, the directory, same location, case and prefixes, already sorted, and reverse sorted.

## Analysis Questions

1. Trace one step. Show two sorted runs from the example, each choice between their front records, and the merged run. Why does that step preserve the ordering rule?

    The last merge joins these sorted runs:

    ```text
    Left:   24 Computer Lab, 31 Library
    Right:  11 Cafeteria, 10 Library, 17 Tutoring
    ```

    Each choice takes the smaller front record:

    - Computer Lab vs Cafeteria: Cafeteria, take 11
    - Computer Lab vs Library: Computer Lab, take 24
    - Library 31 vs Library 10: same name, 10 is smaller, take 10
    - Library 31 vs Tutoring: Library, take 31

    The right run is empty. The `while (left < mid)` loop copies the remaining record, 17 Tutoring.

    ```text
    Merged: 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring
    ```

    Each pick uses location first, then ID. The leftover record was already in order inside its run, so copying it keeps that order.

2. Explain the tie. If the visitor orders by location only, and the Library records arrive as ID 31 followed by ID 10, what would a stable sort guarantee? Does merge sort guarantee that with a location-only comparison? Why does the two-key sort place ID 10 first?

    A stable sort keeps 31 ahead of 10, because the names compare equal and 31 came first. This merge sort does that when the name is the only key. Equal keys copy the left record, and the left run holds the earlier one.

    This program also compares the room ID. The names match, and 10 is smaller than 31, so 10 comes first. Arrival order does not decide that pair.

3. Account for the cost. For n records, what is the worst-case number of record comparisons, and what extra storage does this sort use, including the recursive stack?

    `comesBefore` is one record comparison. It runs in `while (left < mid && right < last)`. A merge of k records does at most k - 1 of those calls. `mergeRange` splits until a range has fewer than 2 records, which is ceil(log2 n) levels. The ranges on one level cover n records, so the worst case is under n ceil(log2 n) comparisons. That is O(n log n).

    `sortRooms` allocates one buffer of n records. The recursive `mergeRange` calls add ceil(log2 n) stack frames. Each frame stores a few indexes. Extra space is O(n) for the buffer plus O(log n) for the stack.

4. Connect to Assignment 6. Why is a lookup by room ID useful at a front desk, while a directory printed in hash-bucket order could be awkward for a visitor browsing by location?

    A front desk has a room ID and needs the name. Assignment 6 hashes the ID and searches one bucket. Printing those buckets is a poor directory. With 7 buckets, 10 Library, 17 Tutoring, and 24 Computer Lab share bucket 3, and 11 Cafeteria is in bucket 4. A visitor browsing by location wants Cafeteria, Computer Lab, Library, Tutoring.

## AI Use

Cursor was used to help write the sort, the demonstration, the tests, and this README. The merge steps follow the merge-sort example in the assignment. The comparison was changed to location, then room ID. The five room names are the Assignment 6 records. I checked the result by compiling, running `./directory_demo`, running `./student_tests`, and running `python3 validate.py`.
