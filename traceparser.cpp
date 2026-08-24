#include "traceparser.h"
#include <QStringList>
#include <QRegularExpression>

std::vector<TraceEntry> TraceParser::parse(const QString &text) {
    std::vector<TraceEntry> entries;
    const QStringList lines = text.split('\n');

    for (const QString &rawLine : lines) {
        QString line = rawLine.trimmed();
        if (line.isEmpty()) {
            continue; // Ignore blank lines
        }

        TraceEntry entry{};
        if (parseLine(line, entry)) {
            entries.push_back(entry);
        }
        // Malformed lines are silently skipped rather than crashing.
    }

    return entries;
}

bool TraceParser::parseLine(const QString &line, TraceEntry &out) {
    // Split on any run of whitespace to tolerate extra/trailing spaces.
    static const QRegularExpression ws("\\s+");
    QStringList tokens = line.split(ws, Qt::SkipEmptyParts);

    if (tokens.size() != 2) {
        return false;
    }

    QString opStr = tokens[0].trimmed().toUpper();
    QString addrStr = tokens[1].trimmed();

    if (opStr != "R" && opStr != "W") {
        return false;
    }

    bool ok = false;
    uint64_t address = addrStr.toULongLong(&ok, 16);
    if (!ok) {
        return false;
    }

    out.op = opStr.at(0).toLatin1();
    out.address = address;
    return true;
}
