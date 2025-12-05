/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QStatusBar *statusbar_2;
    QWidget *centralwidget_2;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *leftLayout;
    QPushButton *btnCreateSecond;
    QPushButton *btnFinalizeSecond;
    QPushButton *btnCompute;
    QPushButton *btnClear;
    QRadioButton *rbIntersect;
    QRadioButton *rbUnion;
    QRadioButton *rbDifference;
    QSpacerItem *verticalSpacer;
    QWidget *canvasPlaceholder;
    QStatusBar *statusbar_3;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        statusbar_2 = new QStatusBar(centralwidget);
        statusbar_2->setObjectName("statusbar_2");
        statusbar_2->setGeometry(QRect(10, 60, 3, 22));
        centralwidget_2 = new QWidget(centralwidget);
        centralwidget_2->setObjectName("centralwidget_2");
        centralwidget_2->setGeometry(QRect(100, 60, 546, 302));
        horizontalLayout = new QHBoxLayout(centralwidget_2);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        leftLayout = new QVBoxLayout();
        leftLayout->setObjectName("leftLayout");
        btnCreateSecond = new QPushButton(centralwidget_2);
        btnCreateSecond->setObjectName("btnCreateSecond");

        leftLayout->addWidget(btnCreateSecond);

        btnFinalizeSecond = new QPushButton(centralwidget_2);
        btnFinalizeSecond->setObjectName("btnFinalizeSecond");

        leftLayout->addWidget(btnFinalizeSecond);

        btnCompute = new QPushButton(centralwidget_2);
        btnCompute->setObjectName("btnCompute");

        leftLayout->addWidget(btnCompute);

        btnClear = new QPushButton(centralwidget_2);
        btnClear->setObjectName("btnClear");

        leftLayout->addWidget(btnClear);

        rbIntersect = new QRadioButton(centralwidget_2);
        rbIntersect->setObjectName("rbIntersect");
        rbIntersect->setChecked(true);

        leftLayout->addWidget(rbIntersect);

        rbUnion = new QRadioButton(centralwidget_2);
        rbUnion->setObjectName("rbUnion");

        leftLayout->addWidget(rbUnion);

        rbDifference = new QRadioButton(centralwidget_2);
        rbDifference->setObjectName("rbDifference");

        leftLayout->addWidget(rbDifference);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        leftLayout->addItem(verticalSpacer);


        horizontalLayout->addLayout(leftLayout);

        canvasPlaceholder = new QWidget(centralwidget_2);
        canvasPlaceholder->setObjectName("canvasPlaceholder");
        canvasPlaceholder->setMinimumSize(QSize(400, 300));

        horizontalLayout->addWidget(canvasPlaceholder);

        horizontalLayout->setStretch(1, 1);
        statusbar_3 = new QStatusBar(centralwidget);
        statusbar_3->setObjectName("statusbar_3");
        statusbar_3->setGeometry(QRect(100, 60, 3, 22));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnCreateSecond->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214 \320\262\321\202\320\276\321\200\320\276\320\271", nullptr));
        btnFinalizeSecond->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\262\320\265\321\200\321\210\320\270\321\202\321\214 \320\262\321\202\320\276\321\200\320\276\320\271", nullptr));
        btnCompute->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\277\320\276\320\273\320\275\320\270\321\202\321\214 \320\276\320\277\320\265\321\200\320\260\321\206\320\270\321\216", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        rbIntersect->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\321\201\320\265\321\207\320\265\320\275\320\270\320\265", nullptr));
        rbUnion->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\212\320\265\320\264\320\270\320\275\320\265\320\275\320\270\320\265", nullptr));
        rbDifference->setText(QCoreApplication::translate("MainWindow", "\320\240\320\260\320\267\320\275\320\276\321\201\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
