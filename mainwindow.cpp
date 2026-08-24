#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    connect(ui->btnLoadTrace, &QPushButton::clicked, this, &MainWindow::onLoadTrace);
    connect(ui->btnRun, &QPushButton::clicked, this, &MainWindow::onRun);
    connect(ui->btnStep, &QPushButton::clicked, this, &MainWindow::onStep);
    connect(ui->btnReset, &QPushButton::clicked, this, &MainWindow::onReset);

    refreshStats();
    refreshVisualizer();
}

MainWindow::~MainWindow() {
    delete ui;
}

bool MainWindow::configureCache() {
    int cacheSize = ui->spinCacheSize->value();
    int blockSize = ui->spinBlockSize->value();
    int assoc = ui->spinAssociativity->value();

    if (!Cache::isPowerOfTwo(cacheSize)) {
        QMessageBox::critical(this, "Error", "Cache size must be a power of two.");
        return false;
    }
    if (!Cache::isPowerOfTwo(blockSize)) {
        QMessageBox::critical(this, "Error", "Block size must be a power of two.");
        return false;
    }
    if (!Cache::isPowerOfTwo(assoc)) {
        QMessageBox::critical(this, "Error", "Associativity must be a power of two.");
        return false;
    }

    Policy policy = Policy::LRU;
    switch (ui->comboPolicy->currentIndex()) {
        case 0: policy = Policy::LRU; break;
        case 1: policy = Policy::FIFO; break;
        case 2: policy = Policy::Random; break;
        default: policy = Policy::LRU; break;
    }

    if (!cache.configure(cacheSize, blockSize, assoc, policy)) {
        QMessageBox::critical(this, "Error", "Error: Please configure cache parameters first.");
        return false;
    }

    refreshVisualizer();
    return true;
}

void MainWindow::onLoadTrace() {
    QString path = QFileDialog::getOpenFileName(this, "Load Trace File", QString(), "Trace Files (*.txt);;All Files (*)");
    if (path.isEmpty()) {
        return; // User cancelled
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Could not open the selected trace file.");
        return;
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    ui->textTrace->setPlainText(content);

    // Loading a new trace invalidates any in-progress Step sequence.
    trace.clear();
    stepIndex = 0;
}

void MainWindow::onRun() {
    if (!configureCache()) {
        return;
    }

    std::vector<TraceEntry> parsed = TraceParser::parse(ui->textTrace->toPlainText());
    if (parsed.empty()) {
        QMessageBox::critical(this, "Error", "Error: Please load a trace file first.");
        return;
    }

    cache.reset();
    trace = parsed;
    stepIndex = 0;

    ui->textLog->clear();
    refreshStats();
    refreshVisualizer();

    for (const TraceEntry &entry : trace) {
        processEntry(entry);
        stepIndex++;
    }
}

void MainWindow::onStep() {
    if (!configureCache()) {
        return;
    }

    if (trace.empty() || stepIndex >= static_cast<int>(trace.size())) {
        std::vector<TraceEntry> parsed = TraceParser::parse(ui->textTrace->toPlainText());
        if (parsed.empty()) {
            QMessageBox::critical(this, "Error", "Error: Please load a trace file first.");
            return;
        }
        trace = parsed;
        stepIndex = 0;
    }

    if (stepIndex >= static_cast<int>(trace.size())) {
        appendLog("-- End of trace --");
        return;
    }

    processEntry(trace[stepIndex]);
    stepIndex++;
}

void MainWindow::onReset() {
    cache.reset();
    trace.clear();
    stepIndex = 0;

    ui->textLog->clear();
    refreshStats();
    refreshVisualizer();
}

void MainWindow::processEntry(const TraceEntry &entry) {
    bool isWrite = (entry.op == 'W');
    AccessResult r = cache.access(entry.address, isWrite);

    QString msg = QString("Address 0x%1 -> Set %2, Tag 0x%3 -> %4")
                      .arg(entry.address, 0, 16)
                      .arg(r.setIndex)
                      .arg(r.tag, 0, 16)
                      .arg(r.hit ? "HIT" : "MISS");

    if (!r.hit && r.evicted) {
        msg += QString(" (Evicted Line %1)").arg(r.evictedWay);
    }

    appendLog(msg);
    refreshStats();
    refreshVisualizer(r.setIndex, r.way);
}

void MainWindow::refreshVisualizer(int highlightSet, int highlightWay) {
    if (!cache.isConfigured()) {
        ui->tableCache->setRowCount(0);
        ui->tableCache->setColumnCount(0);
        return;
    }

    const auto &sets = cache.getSets();
    int numSets = cache.getNumSets();
    int ways = cache.getAssociativity();

    ui->tableCache->setRowCount(numSets);
    ui->tableCache->setColumnCount(ways);

    QStringList vHeaders, hHeaders;
    for (int s = 0; s < numSets; ++s) vHeaders << QString("Set %1").arg(s);
    for (int w = 0; w < ways; ++w) hHeaders << QString("Way %1").arg(w);
    ui->tableCache->setVerticalHeaderLabels(vHeaders);
    ui->tableCache->setHorizontalHeaderLabels(hHeaders);

    for (int s = 0; s < numSets; ++s) {
        for (int w = 0; w < ways; ++w) {
            const CacheLine &line = sets[s][w];
            QString text = line.valid
                               ? QString("V:1 Tag:0x%1").arg(line.tag, 0, 16)
                               : QString("V:0 Tag:--");

            QTableWidgetItem *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter);

            if (s == highlightSet && w == highlightWay) {
                item->setBackground(QColor(255, 235, 59)); // Highlight last accessed/evicted cell
            }

            ui->tableCache->setItem(s, w, item);
        }
    }

    ui->tableCache->horizontalHeader()->setStretchLastSection(true);
    ui->tableCache->resizeColumnsToContents();
}

void MainWindow::refreshStats() {
    ui->labelHits->setText(QString("Hits: %1").arg(cache.getHits()));
    ui->labelMisses->setText(QString("Misses: %1").arg(cache.getMisses()));
    ui->labelEvictions->setText(QString("Evictions: %1").arg(cache.getEvictions()));
}

void MainWindow::appendLog(const QString &line) {
    ui->textLog->append(line);
}
