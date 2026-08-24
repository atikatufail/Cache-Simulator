#ifndef CACHELINE_H
#define CACHELINE_H

#include <cstdint>

// Represents a single line (block) inside a cache set.
struct CacheLine {
    bool valid = false;        // Whether this line currently holds valid data
    uint64_t tag = 0;          // Tag bits identifying which memory block is stored
    uint64_t lastUsed = 0;     // Timestamp of most recent access (used by LRU)
    uint64_t insertTime = 0;   // Timestamp when the block was loaded (used by FIFO)
};

#endif // CACHELINE_H
