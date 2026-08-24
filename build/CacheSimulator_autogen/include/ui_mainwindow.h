/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainVLayout;
    QGroupBox *groupConfig;
    QHBoxLayout *configHLayout;
    QFormLayout *configFormLayout;
    QLabel *labelCacheSize;
    QSpinBox *spinCacheSize;
    QLabel *labelBlockSize;
    QSpinBox *spinBlockSize;
    QLabel *labelAssoc;
    QSpinBox *spinAssociativity;
    QLabel *labelPolicy;
    QComboBox *comboPolicy;
    QVBoxLayout *buttonsVLayout;
    QPushButton *btnLoadTrace;
    QPushButton *btnRun;
    QPushButton *btnStep;
    QPushButton *btnReset;
    QGroupBox *groupTrace;
    QVBoxLayout *traceVLayout;
    QTextEdit *textTrace;
    QGroupBox *groupStats;
    QHBoxLayout *statsHLayout;
    QLabel *labelHits;
    QLabel *labelMisses;
    QLabel *labelEvictions;
    QGroupBox *groupLog;
    QVBoxLayout *logVLayout;
    QTextEdit *textLog;
    QGroupBox *groupVisualizer;
    QVBoxLayout *visVLayout;
    QTableWidget *tableCache;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1000, 800);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        mainVLayout = new QVBoxLayout(centralwidget);
        mainVLayout->setObjectName("mainVLayout");
        groupConfig = new QGroupBox(centralwidget);
        groupConfig->setObjectName("groupConfig");
        configHLayout = new QHBoxLayout(groupConfig);
        configHLayout->setObjectName("configHLayout");
        configFormLayout = new QFormLayout();
        configFormLayout->setObjectName("configFormLayout");
        labelCacheSize = new QLabel(groupConfig);
        labelCacheSize->setObjectName("labelCacheSize");

        configFormLayout->setWidget(0, QFormLayout::LabelRole, labelCacheSize);

        spinCacheSize = new QSpinBox(groupConfig);
        spinCacheSize->setObjectName("spinCacheSize");
        spinCacheSize->setMinimum(16);
        spinCacheSize->setMaximum(1048576);
        spinCacheSize->setSingleStep(16);
        spinCacheSize->setValue(1024);

        configFormLayout->setWidget(0, QFormLayout::FieldRole, spinCacheSize);

        labelBlockSize = new QLabel(groupConfig);
        labelBlockSize->setObjectName("labelBlockSize");

        configFormLayout->setWidget(1, QFormLayout::LabelRole, labelBlockSize);

        spinBlockSize = new QSpinBox(groupConfig);
        spinBlockSize->setObjectName("spinBlockSize");
        spinBlockSize->setMinimum(1);
        spinBlockSize->setMaximum(4096);
        spinBlockSize->setValue(64);

        configFormLayout->setWidget(1, QFormLayout::FieldRole, spinBlockSize);

        labelAssoc = new QLabel(groupConfig);
        labelAssoc->setObjectName("labelAssoc");

        configFormLayout->setWidget(2, QFormLayout::LabelRole, labelAssoc);

        spinAssociativity = new QSpinBox(groupConfig);
        spinAssociativity->setObjectName("spinAssociativity");
        spinAssociativity->setMinimum(1);
        spinAssociativity->setMaximum(1024);
        spinAssociativity->setValue(1);

        configFormLayout->setWidget(2, QFormLayout::FieldRole, spinAssociativity);

        labelPolicy = new QLabel(groupConfig);
        labelPolicy->setObjectName("labelPolicy");

        configFormLayout->setWidget(3, QFormLayout::LabelRole, labelPolicy);

        comboPolicy = new QComboBox(groupConfig);
        comboPolicy->addItem(QString());
        comboPolicy->addItem(QString());
        comboPolicy->addItem(QString());
        comboPolicy->setObjectName("comboPolicy");

        configFormLayout->setWidget(3, QFormLayout::FieldRole, comboPolicy);


        configHLayout->addLayout(configFormLayout);

        buttonsVLayout = new QVBoxLayout();
        buttonsVLayout->setObjectName("buttonsVLayout");
        btnLoadTrace = new QPushButton(groupConfig);
        btnLoadTrace->setObjectName("btnLoadTrace");

        buttonsVLayout->addWidget(btnLoadTrace);

        btnRun = new QPushButton(groupConfig);
        btnRun->setObjectName("btnRun");

        buttonsVLayout->addWidget(btnRun);

        btnStep = new QPushButton(groupConfig);
        btnStep->setObjectName("btnStep");

        buttonsVLayout->addWidget(btnStep);

        btnReset = new QPushButton(groupConfig);
        btnReset->setObjectName("btnReset");

        buttonsVLayout->addWidget(btnReset);


        configHLayout->addLayout(buttonsVLayout);


        mainVLayout->addWidget(groupConfig);

        groupTrace = new QGroupBox(centralwidget);
        groupTrace->setObjectName("groupTrace");
        traceVLayout = new QVBoxLayout(groupTrace);
        traceVLayout->setObjectName("traceVLayout");
        textTrace = new QTextEdit(groupTrace);
        textTrace->setObjectName("textTrace");

        traceVLayout->addWidget(textTrace);


        mainVLayout->addWidget(groupTrace);

        groupStats = new QGroupBox(centralwidget);
        groupStats->setObjectName("groupStats");
        statsHLayout = new QHBoxLayout(groupStats);
        statsHLayout->setObjectName("statsHLayout");
        labelHits = new QLabel(groupStats);
        labelHits->setObjectName("labelHits");

        statsHLayout->addWidget(labelHits);

        labelMisses = new QLabel(groupStats);
        labelMisses->setObjectName("labelMisses");

        statsHLayout->addWidget(labelMisses);

        labelEvictions = new QLabel(groupStats);
        labelEvictions->setObjectName("labelEvictions");

        statsHLayout->addWidget(labelEvictions);


        mainVLayout->addWidget(groupStats);

        groupLog = new QGroupBox(centralwidget);
        groupLog->setObjectName("groupLog");
        logVLayout = new QVBoxLayout(groupLog);
        logVLayout->setObjectName("logVLayout");
        textLog = new QTextEdit(groupLog);
        textLog->setObjectName("textLog");
        textLog->setReadOnly(true);

        logVLayout->addWidget(textLog);


        mainVLayout->addWidget(groupLog);

        groupVisualizer = new QGroupBox(centralwidget);
        groupVisualizer->setObjectName("groupVisualizer");
        visVLayout = new QVBoxLayout(groupVisualizer);
        visVLayout->setObjectName("visVLayout");
        tableCache = new QTableWidget(groupVisualizer);
        tableCache->setObjectName("tableCache");

        visVLayout->addWidget(tableCache);


        mainVLayout->addWidget(groupVisualizer);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1000, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Interactive Parameterized Cache Simulator", nullptr));
        groupConfig->setTitle(QCoreApplication::translate("MainWindow", "Configuration & Control Panel", nullptr));
        labelCacheSize->setText(QCoreApplication::translate("MainWindow", "Cache Size (bytes):", nullptr));
        labelBlockSize->setText(QCoreApplication::translate("MainWindow", "Block Size (bytes):", nullptr));
        labelAssoc->setText(QCoreApplication::translate("MainWindow", "Associativity:", nullptr));
        labelPolicy->setText(QCoreApplication::translate("MainWindow", "Replacement Policy:", nullptr));
        comboPolicy->setItemText(0, QCoreApplication::translate("MainWindow", "LRU", nullptr));
        comboPolicy->setItemText(1, QCoreApplication::translate("MainWindow", "FIFO", nullptr));
        comboPolicy->setItemText(2, QCoreApplication::translate("MainWindow", "Random", nullptr));

        btnLoadTrace->setText(QCoreApplication::translate("MainWindow", "Load Trace...", nullptr));
        btnRun->setText(QCoreApplication::translate("MainWindow", "Run Simulation", nullptr));
        btnStep->setText(QCoreApplication::translate("MainWindow", "Step", nullptr));
        btnReset->setText(QCoreApplication::translate("MainWindow", "Reset", nullptr));
        groupTrace->setTitle(QCoreApplication::translate("MainWindow", "Trace Editor", nullptr));
        textTrace->setPlainText(QCoreApplication::translate("MainWindow", "R 0x1000\n"
"W 0x1004\n"
"R 0x2000\n"
"R 0x1000", nullptr));
        groupStats->setTitle(QCoreApplication::translate("MainWindow", "Statistics Dashboard", nullptr));
        labelHits->setText(QCoreApplication::translate("MainWindow", "Hits: 0", nullptr));
        labelMisses->setText(QCoreApplication::translate("MainWindow", "Misses: 0", nullptr));
        labelEvictions->setText(QCoreApplication::translate("MainWindow", "Evictions: 0", nullptr));
        groupLog->setTitle(QCoreApplication::translate("MainWindow", "Execution Log", nullptr));
        groupVisualizer->setTitle(QCoreApplication::translate("MainWindow", "Cache Visualizer", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
