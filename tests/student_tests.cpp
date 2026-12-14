#include "CampusSort.h"
#include <iostream>
#include <vector>
using namespace std;

int failures = 0;

bool sameRooms(vector<RoomRecord> input, const vector<RoomRecord>& expected)
{
    sortRooms(input);

    if (input.size() != expected.size())
    {
        return false;
    }

    for (size_t i = 0; i < input.size(); i++)
    {
        if (input[i].id != expected[i].id || input[i].location != expected[i].location)
        {
            return false;
        }
    }

    return true;
}

void expect(const string& name, bool passed)
{
    if (passed)
    {
        cout << "PASS " << name << endl;
        return;
    }

    cout << "FAIL " << name << endl;
    failures++;
}

int main()
{
    vector<RoomRecord> sorted = {
        {11, "Cafeteria"},
        {24, "Computer Lab"},
        {10, "Library"},
        {31, "Library"},
        {17, "Tutoring"},
    };

    expect("five room directory", sameRooms(
           {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"}, {10, "Library"}, {11, "Cafeteria"}},
           sorted));
    expect("empty", sameRooms({}, {}));
    expect("one room", sameRooms({{17, "Tutoring"}}, {{17, "Tutoring"}}));
    expect("sorted input", sameRooms(sorted, sorted));
    expect("reverse sorted", sameRooms(vector<RoomRecord>(sorted.rbegin(), sorted.rend()), sorted));
    expect("empty name and id 0",
           sameRooms({{7, "Lab"}, {0, ""}, {3, "Lab"}, {12, "Gym"}},
                     {{0, ""}, {12, "Gym"}, {3, "Lab"}, {7, "Lab"}}));

    if (failures == 0)
    {
        cout << "All student checks passed" << endl;
        return 0;
    }

    cout << failures << " student check(s) failed" << endl;
    return 1;
}
