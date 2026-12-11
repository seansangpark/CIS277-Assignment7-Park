#include "CampusSort.h"
#include <iostream>
#include <vector>
using namespace std;

int failures = 0;

bool sameRooms(const vector<RoomRecord>& actual, const vector<RoomRecord>& expected)
{
    if (actual.size() != expected.size())
    {
        return false;
    }

    for (size_t i = 0; i < actual.size(); i++)
    {
        if (actual[i].id != expected[i].id || actual[i].location != expected[i].location)
        {
            return false;
        }
    }

    return true;
}

void showRooms(const string& label, const vector<RoomRecord>& rooms)
{
    cout << "  " << label;

    for (size_t i = 0; i < rooms.size(); i++)
    {
        cout << " {" << rooms[i].id << ", " << rooms[i].location << "}";
    }

    cout << endl;
}

void expectRooms(const string& name, vector<RoomRecord> input, const vector<RoomRecord>& expected)
{
    sortRooms(input);

    if (sameRooms(input, expected))
    {
        cout << "PASS " << name << endl;
        return;
    }

    cout << "FAIL " << name << endl;
    showRooms("expected", expected);
    showRooms("actual  ", input);
    failures++;
}

int main()
{
    vector<RoomRecord> directory = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"},
    };
    vector<RoomRecord> sorted = {
        {11, "Cafeteria"},
        {24, "Computer Lab"},
        {10, "Library"},
        {31, "Library"},
        {17, "Tutoring"},
    };

    expectRooms("five room directory", directory, sorted);
    expectRooms("empty", {}, {});
    expectRooms("one room", {{17, "Tutoring"}}, {{17, "Tutoring"}});
    expectRooms("sorted input", sorted, sorted);
    expectRooms("reverse sorted", vector<RoomRecord>(sorted.rbegin(), sorted.rend()), sorted);
    expectRooms("empty name and id 0",
                {{7, "Lab"}, {0, ""}, {3, "Lab"}, {12, "Gym"}},
                {{0, ""}, {12, "Gym"}, {3, "Lab"}, {7, "Lab"}});

    if (failures == 0)
    {
        cout << "All student checks passed" << endl;
        return 0;
    }

    cout << failures << " student check(s) failed" << endl;
    return 1;
}
