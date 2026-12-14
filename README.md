# CIS-277 Assignment 7: Campus Directory Sorting

## Student

Sean Park

## Design

Initial plan. Merge sort. Split the vector, sort each half, then merge. Names use case-sensitive `std::string` order. The same name uses the smaller room ID. Equal keys keep the left record. An empty name sorts first, and ID 0 is a normal ID.

Prediction, separate from the results:

```text
24 Computer Lab    11 Cafeteria
31 Library         24 Computer Lab
17 Tutoring        10 Library
10 Library         31 Library
11 Cafeteria       17 Tutoring
```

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

## Tests and Results

`./student_tests` passed. `python3 validate.py` passed.

| Case | Expected | Actual |
| --- | --- | --- |
| Five rooms | 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring | pass |
| Empty | no records | pass |
| One room | 17 Tutoring | pass |
| Sorted input | order unchanged | pass |
| Reverse sorted | same order as sorted | pass |
| Empty name and ID 0 | 0 blank, 12 Gym, 3 Lab, 7 Lab | pass |

## Analysis Questions

1. Trace one step. Show two sorted runs from the example, each choice between their front records, and the merged run. Why does that step preserve the ordering rule?

    The last merge combines `24 Computer Lab, 31 Library` with `11 Cafeteria, 10 Library, 17 Tutoring`. The fronts pick 11, then 24, then 10 (same location, smaller ID), then 31. The left run is empty, so 17 is copied from the right. The result is 11, 24, 10, 31, 17. Each pick follows location, then ID, and 17 was already in order in its run.

2. Explain the tie. If the visitor orders by location only, and the Library records arrive as ID 31 followed by ID 10, what would a stable sort guarantee? Does merge sort guarantee that with a location-only comparison? Why does the two-key sort place ID 10 first?

    A stable sort would keep 31 before 10, since the locations match and 31 came first. This merge sort does that when location is the only key: equal keys copy the left record. This sort also compares the ID, and 10 is smaller, so 10 comes first.

3. Account for the cost. For n records, what is the worst-case number of record comparisons, and what extra storage does this sort use, including the recursive stack?

    Each call to `comesBefore` is one comparison. A merge of k records makes at most k − 1 of them. There are ceil(log2 n) levels, and each level covers n records, so the worst case is O(n log n). The buffer holds n records, and the recursion adds O(log n) stack frames.

4. Connect to Assignment 6. Why is a lookup by room ID useful at a front desk, while a directory printed in hash-bucket order could be awkward for a visitor browsing by location?

    A front desk has a room ID and needs the name, so a hash lookup checks one bucket. Bucket order is not by location. With 7 buckets, 10 Library, 17 Tutoring, and 24 Computer Lab share bucket 3, and 11 Cafeteria is in bucket 4.

## AI Use

Cursor was used to help write the sort, the demonstration, and the tests. The merge steps follow the assignment example. The comparison was changed to location, then room ID. I checked the result by compiling, running `./directory_demo`, running `./student_tests`, and running `python3 validate.py`.
