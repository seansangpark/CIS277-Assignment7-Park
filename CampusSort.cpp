#include "CampusSort.h"

bool comesBefore(const RoomRecord& left, const RoomRecord& right)
{
    if (left.location != right.location)
    {
        return left.location < right.location;
    }

    return left.id <= right.id;
}

void mergeRange(std::vector<RoomRecord>& rooms, std::vector<RoomRecord>& buffer, size_t first, size_t last)
{
    if (last - first < 2)
    {
        return;
    }

    size_t mid = first + (last - first) / 2;
    mergeRange(rooms, buffer, first, mid);
    mergeRange(rooms, buffer, mid, last);

    size_t left = first;
    size_t right = mid;
    size_t out = first;

    while (left < mid && right < last)
    {
        if (comesBefore(rooms[left], rooms[right]))
        {
            buffer[out] = rooms[left];
            left++;
        }
        else
        {
            buffer[out] = rooms[right];
            right++;
        }

        out++;
    }

    while (left < mid)
    {
        buffer[out] = rooms[left];
        out++;
        left++;
    }

    while (right < last)
    {
        buffer[out] = rooms[right];
        out++;
        right++;
    }

    for (size_t i = first; i < last; i++)
    {
        rooms[i] = buffer[i];
    }
}

void sortRooms(std::vector<RoomRecord>& rooms)
{
    std::vector<RoomRecord> buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}
