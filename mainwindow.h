#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "cache.h"
#include "traceparser.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// Main application window: wires the Configuration, Trace Editor, and
// Results/Visualizer panels to the Cache simulation logic.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoadTrace();   // Opens a file dialog and loads trace text into the editor
    void onRun();          // Runs the entire trace from a fresh cache state
    void onStep();          // Processes just the next trace line
    void onReset();         // Clears cache state, statistics, and the log

private:
    Ui::MainWindow *ui;
    Cache cache;
    std::vector<TraceEntry> trace;
    int stepIndex = 0;

    // Reads spinboxes/combo box, validates them, and configures the cache.
    // Shows a QMessageBox and returns false on any validation failure.
    bool configureCache();

    // Runs one access through the cache and updates log/stats/visualizer.
    void processEntry(const TraceEntry &entry);

    // Rebuilds the QTableWidget grid from the current cache state.
    // highlightSet/highlightWay (if >= 0) get a distinct background color.
    void refreshVisualizer(int highlightSet = -1, int highlightWay = -1);

    // Updates the Hits/Misses/Evictions labels from the cache's counters.
    void refreshStats();

    // Appends a line to the execution log and scrolls to the bottom.
    void appendLog(const QString &line);
};

#endif // MAINWINDOW_H
