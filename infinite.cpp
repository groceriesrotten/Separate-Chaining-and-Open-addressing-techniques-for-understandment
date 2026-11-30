#include <iostream>
#include <vector>
#include <functional> // std::hash
#include <string>

class BuggyHashTable {
    struct Slot { int key; std::string value; bool occupied = false; };// each bucket in the table is one slot,which hold three things key value, a flag(occupied bool)
    std::vector<Slot> table_; // size if fixed at constrcution and std::vector supports resizing but we dont reseize
    size_t count_ = 0; // running count of occupied of slots

    size_t hash(int key) const { return std::hash<int>{}(key) % table_.size(); } // example constructs temporary std::hash<int> functor and call it on key
    // % tabl_.size reduces the hash to a valid index in [0, size)
    // const so object is not modified

public:
    explicit BuggyHashTable(size_t size) : table_(size) {}
    // explicit to prevent implicit conversion
   // it has memeber intialised constucst a vector slot of size default initialzed slot. Each slot's occupied member is false due to the in class intilizer = false

    // The buggy insert. `limit` is only here so the DEMO can stop the loop
    // and show you the repeating indices. In the real bug there is no limit.
    void insert_buggy(int key, const std::string& value, size_t limit = SIZE_MAX) { // it will run forever
        size_t index = hash(key); // compute starting bucket
        size_t steps = 0; // probe counter
        while (table_[index].occupied) { // while the bucker at the index is occupied, keep going 
            if (++steps > limit) {
                std::cout << "  ... [aborted after " << limit << " probes; still full]\n";
                return;
              // if every buck is occupied and we never break out, this condition stays true forever. because linear probing 
              // only ever wraps around the same number of finite set of slot and none of them become free
              // basically there is no counter based exit
            }
            // Print only the first few and then a slice to keep output readable
            if (steps <= 6 || steps % 1000 == 0)
                std::cout << "  step " << steps << ": index " << index
                          << " occupied by key " << table_[index].key << " -> next\n";
            index = (index + 1) % table_.size(); // linear probing step because the % keeps us inside the same 5 slot and all 5 aere occupied, it always be true so the while never exits
        }
        // only reached when we find the free slot
        table_[index] = {key, value, true};
        ++count_;
        std::cout << "  inserted key " << key << " at index " << index << "\n";
    }
    // accesosrs
    size_t count() const { return count_; }
    size_t size()  const { return table_.size(); }
};

int main() {
    BuggyHashTable ht(5);   // small table so it fills fast

    std::cout << "Filling a table of size 5 (linear probing):\n";
    ht.insert_buggy(0, "a");
    ht.insert_buggy(5, "b");   // 5 % 5 = 0, collides -> goes to 1
    ht.insert_buggy(10, "c");  // 10 % 5 = 0, collides -> goes to 2
    ht.insert_buggy(15, "d");  // ... -> 3
    ht.insert_buggy(20, "e");  // ... -> 4

    std::cout << "\nTable is now full (" << ht.count() << "/" << ht.size()
              << "). Inserting key 25:\n";

    // Buggy insert with NO limit would hang here forever.
    // We pass a limit purely to demonstrate the cycle.
    ht.insert_buggy(25, "boom", /*limit=*/100000);
}
