#include <QApplication>
#include <QVBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include "Canvas.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Delaunay Triangulation");

    QVBoxLayout* layout = new QVBoxLayout(&window);
    DrawingWidget* drawing = new DrawingWidget();
    layout->addWidget(drawing);

    QPushButton* buildButton = new QPushButton("Build Triangulation");
    layout->addWidget(buildButton);

    QCheckBox* autoCheck = new QCheckBox("Auto-update");
    layout->addWidget(autoCheck);

    QObject::connect(buildButton, &QPushButton::clicked, [=]() {
        drawing->rebuildTriangulation();
    });

    QObject::connect(autoCheck, &QCheckBox::toggled, [=](bool checked) {
        drawing->autoUpdate = checked;
    });

    window.resize(800, 600);
    window.show();

    return app.exec();
}
