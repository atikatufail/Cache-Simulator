#include "cache.h"

Cache::Cache() {
    rng.seed(std::random_device{}());
}

bool Cache::isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int Cache::log2Int(int n) {
    int r = 0;
    while (n > 1) {
        n >>= 1;
        r++;
    }
    return r;
}

bool Cache::configure(int cacheSizeBytes_, int blockSizeBytes_, int associativity_, Policy policy_) {
    if (!isPowerOfTwo(cacheSizeBytes_) || !isPowerOfTwo(blockSizeBytes_) || !isPowerOfTwo(associativity_)) {
        configured = false;
        return false;
    }
    if (blockSizeBytes_ > cacheSizeBytes_) {
        configured = false;
        return false;
    }

    int ns = cacheSizeBytes_ / (blockSizeBytes_ * associativity_);
    if (ns < 1 || !isPowerOfTwo(ns)) {
        configured = false;
        return false;
    }

    cacheSizeBytes = cacheSizeBytes_;
    blockSizeBytes = blockSizeBytes_;
    associativity = associativity_;
    numSets = ns;
    offsetBits = log2Int(blockSizeBytes);
    indexBits = log2Int(numSets);
    policy = policy_;

    sets.assign(numSets, std::vector<CacheLine>(associativity));
    configured = true;
    reset();
    return true;
}

void Cache::reset() {
    for (auto &set : sets) {
        for (auto &line : set) {
            line.valid = false;
            line.tag = 0;
            line.lastUsed = 0;
            line.insertTime = 0;
        }
    }
    hits = 0;
    misses = 0;
    evictions = 0;
    clock = 0;
}

int Cache::chooseVictim(int setIdx) {
    auto &lines = sets[setIdx];

    if (policy == Policy::Random) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(lines.size()) - 1);
        return dist(rng);
    }

    int victim = 0;
    uint64_t best = (policy == Policy::LRU) ? lines[0].lastUsed : lines[0].insertTime;
    for (int i = 1; i < static_cast<int>(lines.size()); ++i) {
        uint64_t val = (policy == Policy::LRU) ? lines[i].lastUsed : lines[i].insertTime;
        if (val < best) {
            best = val;
            victim = i;
        }
    }
    return victim;
}

AccessResult Cache::access(uint64_t address, bool /*isWrite*/) {
    AccessResult result;
    if (!configured || numSets <= 0) {
        return result;
    }

    clock++;

    int setIdx = static_cast<int>((address >> offsetBits) & static_cast<uint64_t>(numSets - 1));
    uint64_t tag = address >> (offsetBits + indexBits);

    result.setIndex = setIdx;
    result.tag = tag;

    auto &lines = sets[setIdx];

    // Check for a hit.
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        if (lines[i].valid && lines[i].tag == tag) {
            lines[i].lastUsed = clock;
            hits++;
            result.hit = true;
            result.way = i;
            return result;
        }
    }

    // Miss: try to find an empty line first (no eviction needed).
    misses++;
    result.hit = false;

    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        if (!lines[i].valid) {
            lines[i].valid = true;
            lines[i].tag = tag;
            lines[i].lastUsed = clock;
            lines[i].insertTime = clock;
            result.way = i;
            result.evicted = false;
            return result;
        }
    }

    // Set is full: evict according to the configured policy.
    int victim = chooseVictim(setIdx);
    lines[victim].valid = true;
    lines[victim].tag = tag;
    lines[victim].lastUsed = clock;
    lines[victim].insertTime = clock;

    evictions++;
    result.evicted = true;
    result.evictedWay = victim;
    result.way = victim;
    return result;
}
