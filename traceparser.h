#ifndef TRACEPARSER_H
#define TRACEPARSER_H

#include <QString>
#include <vector>
#include <cstdint>

// One parsed line of a memory trace: an operation and a hex address.
struct TraceEntry {
    char op;            // 'R' for read, 'W' for write
    uint64_t address;   // Memory address
};

// Parses raw trace text (as typed/pasted into the Trace Editor) into
// a list of TraceEntry objects. Ignores blank lines and gracefully
// skips malformed lines instead of crashing.
class TraceParser {
public:
    static std::vector<TraceEntry> parse(const QString &text);

private:
    // Attempts to parse a single non-empty line. Returns false if malformed.
    static bool parseLine(const QString &line, TraceEntry &out);
};

#endif // TRACEPARSER_H
