#include "CampusSort.h"
#include <iostream>
#include <vector>
using namespace std;

void showRooms(const string& label, const vector<RoomRecord>& rooms)
{
    cout << label << endl;

    for (size_t i = 0; i < rooms.size(); i++)
    {
        cout << rooms[i].id << "  " << rooms[i].location << endl;
    }

    cout << endl;
}

int main()
{
    vector<RoomRecord> rooms = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"},
    };

    cout << "Campus Directory" << endl << endl;
    showRooms("Before sorting", rooms);
    sortRooms(rooms);
    showRooms("After sorting", rooms);

    return 0;
}
