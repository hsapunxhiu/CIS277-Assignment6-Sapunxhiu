#include "RoomDictionary.h"

#include <iostream>
#include <optional>
#include <string>

namespace {

std::string formatOptional(const std::optional<std::string>& value) {
    return value.has_value() ? ("\"" + *value + "\"") : "no value (nullopt)";
}

}  // namespace

int main() {
    RoomDictionary dir;  // default 7 buckets
    std::cout << "Initial empty size: " << dir.size()
              << " (buckets: " << dir.bucketCount() << ")\n\n";

    std::cout << "Inserting initial records:\n";
    auto insertAndPrint = [&](unsigned key, const std::string& value) {
        bool inserted = dir.put(key, value);
        std::cout << "  put(" << key << ", \"" << value << "\") "
                  << "[home bucket " << (key % dir.bucketCount()) << "] -> "
                  << (inserted ? "true" : "false")
                  << " | size = " << dir.size() << "\n";
    };

    insertAndPrint(10, "Library");
    insertAndPrint(17, "Tutoring");
    insertAndPrint(11, "Cafeteria");
    insertAndPrint(24, "Computer Lab");

    std::cout << "\nLookups:\n";
    std::cout << "  find(17) -> " << formatOptional(dir.find(17))
              << " | size = " << dir.size() << "\n";
    std::cout << "  find(31) -> " << formatOptional(dir.find(31))
              << " (same bucket as 10, 17, 24) | size = " << dir.size() << "\n";

    std::cout << "\nUpdate existing key:\n";
    insertAndPrint(17, "Math Center");
    std::cout << "  find(17) -> " << formatOptional(dir.find(17))
              << " | size = " << dir.size() << "\n";

    std::cout << "\nErase colliding key 17:\n";
    std::cout << "  erase(17) -> " << (dir.erase(17) ? "true" : "false")
              << " | size = " << dir.size() << "\n";
    std::cout << "  find(17)  -> " << formatOptional(dir.find(17))
              << " | size = " << dir.size() << "\n";

    std::cout << "\nVerify surviving neighbors in bucket 3:\n";
    std::cout << "  find(10) -> " << formatOptional(dir.find(10)) << "\n";
    std::cout << "  find(24) -> " << formatOptional(dir.find(24)) << "\n";

    std::cout << "\nErase 17 again:\n";
    std::cout << "  erase(17) -> " << (dir.erase(17) ? "true" : "false")
              << " | size = " << dir.size() << "\n";

    std::cout << "\nRe-insert 17:\n";
    insertAndPrint(17, "Advising");
    std::cout << "  find(17) -> " << formatOptional(dir.find(17))
              << " | size = " << dir.size() << "\n";

    return 0;
}