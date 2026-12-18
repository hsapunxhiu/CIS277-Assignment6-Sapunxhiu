#include "RoomDictionary.h"

#include <iostream>
#include <optional>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& label) {
    if (condition) {
        std::cout << "[PASS] " << label << "\n";
    } else {
        std::cerr << "[FAIL] " << label << "\n";
        ++failures;
    }
}

void testEmptyDirectory() {
    RoomDictionary dir;
    check(dir.size() == 0, "Empty directory has size 0");
    check(dir.bucketCount() == 7, "Default bucketCount is 7");
    check(!dir.find(10).has_value(), "find missing key returns nullopt");
    check(!dir.erase(10), "erase missing key returns false");
    check(dir.size() == 0, "size remains 0 after failed erase");
}

void testClassroomSequence() {
    RoomDictionary dir;
    check(dir.put(10, "Library"), "put(10, Library) returns true");
    check(dir.put(17, "Tutoring"), "put(17, Tutoring) returns true");
    check(dir.put(11, "Cafeteria"), "put(11, Cafeteria) returns true");
    check(dir.put(24, "Computer Lab"), "put(24, Computer Lab) returns true");
    check(dir.size() == 4, "size is 4 after 4 inserts");

    check(dir.find(17) == std::optional<std::string>("Tutoring"),
          "find(17) returns Tutoring");
    check(!dir.find(31).has_value(),
          "find(31) returns nullopt despite occupied bucket 3");

    check(!dir.put(17, "Math Center"),
          "put(17, Math Center) returns false (update)");
    check(dir.find(17) == std::optional<std::string>("Math Center"),
          "find(17) returns Math Center");
    check(dir.size() == 4, "size remains 4 after update");

    check(dir.erase(17), "erase(17) returns true");
    check(!dir.find(17).has_value(), "find(17) returns nullopt after erase");
    check(dir.size() == 3, "size is 3 after erase");

    check(dir.find(10) == std::optional<std::string>("Library"),
          "find(10) still returns Library");
    check(dir.find(24) == std::optional<std::string>("Computer Lab"),
          "find(24) still returns Computer Lab");

    check(!dir.erase(17), "erase(17) again returns false");
    check(dir.size() == 3, "size remains 3 after second erase");

    check(dir.put(17, "Advising"), "re-insert put(17, Advising) returns true");
    check(dir.find(17) == std::optional<std::string>("Advising"),
          "find(17) returns Advising");
    check(dir.size() == 4, "size is 4 after re-insert");
}

void testThreeBucketsCollision() {
    RoomDictionary dir(3);
    check(dir.bucketCount() == 3, "Custom bucketCount is 3");
    check(dir.put(2, "Annex") && dir.put(5, "Studio") && dir.put(8, "Lounge"),
          "Insert colliding keys 2, 5, 8 into 3 buckets");
    check(dir.size() == 3, "size is 3");

    check(dir.erase(5), "erase middle colliding key 5 returns true");
    check(dir.size() == 2, "size is 2 after erasing 5");
    check(!dir.find(5).has_value(), "find(5) returns nullopt");
    check(dir.find(2) == std::optional<std::string>("Annex"),
          "key 2 survives erase(5)");
    check(dir.find(8) == std::optional<std::string>("Lounge"),
          "key 8 survives erase(5)");
}

void testZeroKeyAndEmptyString() {
    RoomDictionary dir;
    check(dir.put(0, ""), "put(0, \"\") returns true");
    check(dir.size() == 1, "size is 1 after inserting key 0");
    auto res = dir.find(0);
    check(res.has_value() && res->empty(),
          "find(0) returns present empty string, distinct from nullopt");
    check(dir.erase(0), "erase(0) returns true");
    check(!dir.find(0).has_value(), "find(0) returns nullopt after erase");
}

void testChangedInputCustom() {
    RoomDictionary dir(5);
    // Keys 0, 5, 10 all hash to bucket 0
    check(dir.put(0, "Lobby"), "put(0, Lobby)");
    check(dir.put(5, ""), "put(5, empty)");
    check(!dir.put(5, "Help Desk"), "update key 5 from empty string");
    check(dir.find(5) == std::optional<std::string>("Help Desk"),
          "find(5) returns Help Desk");
    check(dir.erase(0), "erase(0) from front of bucket 0");
    check(dir.find(5) == std::optional<std::string>("Help Desk"),
          "key 5 survives erase(0)");
    check(dir.put(0, "Main Lobby"), "re-insert key 0 returns true");
    check(dir.size() == 2, "final size is 2");
}

}  // namespace

int main() {
    testEmptyDirectory();
    testClassroomSequence();
    testThreeBucketsCollision();
    testZeroKeyAndEmptyString();
    testChangedInputCustom();

    if (failures == 0) {
        std::cout << "\nAll student tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
