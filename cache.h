#ifndef CACHE_H
#define CACHE_H

#include <vector>
#include <cstdint>
#include <random>
#include "cacheline.h"

// Supported eviction/replacement policies.
enum class Policy { LRU, FIFO, Random };

// Result of a single memory access, used by the GUI to update the log,
// statistics, and visualizer grid.
struct AccessResult {
    bool hit = false;          // True if the access was a cache hit
    bool evicted = false;      // True if a valid line had to be evicted
    int setIndex = 0;          // Set that was accessed
    int way = 0;                // Line (way) that was used/filled/evicted
    int evictedWay = -1;       // Way index evicted, or -1 if none
    uint64_t tag = 0;          // Tag bits of the accessed address
};

// Core cache simulation logic (no GUI dependencies).
class Cache {
public:
    Cache();

    // Configures the cache. Returns false if parameters are invalid
    // (not powers of two, or they don't combine into a valid set count).
    bool configure(int cacheSizeBytes, int blockSizeBytes, int associativity, Policy policy);

    // Simulates one memory access (read or write) and returns the outcome.
    AccessResult access(uint64_t address, bool isWrite);

    // Clears all cache state and statistics, keeping the current configuration.
    void reset();

    bool isConfigured() const { return configured; }

    int getHits() const { return hits; }
    int getMisses() const { return misses; }
    int getEvictions() const { return evictions; }
    int getNumSets() const { return numSets; }
    int getAssociativity() const { return associativity; }
    const std::vector<std::vector<CacheLine>>& getSets() const { return sets; }

    // Utility: returns true if n is a positive power of two.
    static bool isPowerOfTwo(int n);

private:
    int cacheSizeBytes = 0;
    int blockSizeBytes = 0;
    int associativity = 0;
    int numSets = 0;
    int offsetBits = 0;
    int indexBits = 0;
    Policy policy = Policy::LRU;
    bool configured = false;

    int hits = 0;
    int misses = 0;
    int evictions = 0;
    uint64_t clock = 0;

    std::vector<std::vector<CacheLine>> sets;
    std::mt19937 rng;

    // Chooses which way within a set to evict, based on the active policy.
    int chooseVictim(int setIdx);

    // Returns log base 2 of n (n must be a power of two).
    static int log2Int(int n);
};

#endif // CACHE_H
