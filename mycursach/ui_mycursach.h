/********************************************************************************
** Form generated from reading UI file 'mycursach.ui'
********************************************************************************/

#ifndef UI_MYCURSACH_H
#define UI_MYCURSACH_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_mycursachClass
{
public:
    QMenuBar* menuBar;
    QToolBar* mainToolBar;
    QWidget* centralWidget;
    QStatusBar* statusBar;

    void setupUi(QMainWindow* mycursach)
    {
        if (mycursach->objectName().isEmpty())
            mycursach->setObjectName("mycursach");
        mycursach->resize(600, 400);
        menuBar = new QMenuBar(mycursach);
        menuBar->setObjectName("menuBar");
        mycursach->setMenuBar(menuBar);
        mainToolBar = new QToolBar(mycursach);
        mainToolBar->setObjectName("mainToolBar");
        mycursach->addToolBar(mainToolBar);
        centralWidget = new QWidget(mycursach);
        centralWidget->setObjectName("centralWidget");
        mycursach->setCentralWidget(centralWidget);
        statusBar = new QStatusBar(mycursach);
        statusBar->setObjectName("statusBar");
        mycursach->setStatusBar(statusBar);

        retranslateUi(mycursach);

        QMetaObject::connectSlotsByName(mycursach);
    } // setupUi

    void retranslateUi(QMainWindow* mycursach)
    {
        mycursach->setWindowTitle(QCoreApplication::translate("mycursach", "mycursach", nullptr));
    } // retranslateUi

};

namespace Ui {
    class mycursach : public Ui_mycursachClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MYCURSACH_H