#include "MainWindow.h"
#include "DrawingWidget.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QToolBar>
#include <QAction>
#include <QStatusBar>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QMessageBox>
#include <QSplitter>
#include <QGridLayout>

#include <string>

#include "PlaneGeometry/Real.h"
#include "PlaneGeometry/Geometry.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_infoLabel(new QLabel(this))
    , m_resultLabel(new QLabel(this))
    , m_drawingWidget(new DrawingWidget(this))
{
    auto* splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);

    auto* leftPanel = new QWidget(this);
    auto* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(6, 6, 6, 6);

    m_infoLabel->setText(
        "ЛКМ по холсту: задайте точки A, B, затем P.\n"
        "Можно ввести координаты вручную.\n"
        );
    leftLayout->addWidget(m_infoLabel);

    auto* inputGroup = new QGroupBox("Координаты точек A, B, P", this);
    auto* gLayout = new QGridLayout(inputGroup);

    m_axEdit = new QLineEdit(inputGroup);
    m_ayEdit = new QLineEdit(inputGroup);
    m_bxEdit = new QLineEdit(inputGroup);
    m_byEdit = new QLineEdit(inputGroup);
    m_pxEdit = new QLineEdit(inputGroup);
    m_pyEdit = new QLineEdit(inputGroup);

    m_axEdit->setPlaceholderText("Ax");
    m_ayEdit->setPlaceholderText("Ay");
    m_bxEdit->setPlaceholderText("Bx");
    m_byEdit->setPlaceholderText("By");
    m_pxEdit->setPlaceholderText("Px");
    m_pyEdit->setPlaceholderText("Py");

    int row = 0;
    gLayout->addWidget(new QLabel("A:"), row, 0);
    gLayout->addWidget(m_axEdit, row, 1);
    gLayout->addWidget(m_ayEdit, row, 2);

    row++;
    gLayout->addWidget(new QLabel("B:"), row, 0);
    gLayout->addWidget(m_bxEdit, row, 1);
    gLayout->addWidget(m_byEdit, row, 2);

    row++;
    gLayout->addWidget(new QLabel("P:"), row, 0);
    gLayout->addWidget(m_pxEdit, row, 1);
    gLayout->addWidget(m_pyEdit, row, 2);

    auto* applyBtn = new QPushButton("Применить", inputGroup);
    row++;
    gLayout->addWidget(applyBtn, row, 0, 1, 3);

    leftLayout->addWidget(inputGroup);

    auto* resultGroup = new QGroupBox("Результат", this);
    auto* rLayout = new QHBoxLayout(resultGroup);

    rLayout->addWidget(new QLabel("Код результата:", this));
    m_resultLabel->setText("—");
    rLayout->addWidget(m_resultLabel);
    rLayout->addStretch(1);

    leftLayout->addWidget(resultGroup);
    leftLayout->addStretch(1);

    splitter->addWidget(leftPanel);

    splitter->addWidget(m_drawingWidget);
    splitter->setStretchFactor(1, 1);

    setCentralWidget(splitter);

    auto* toolbar = addToolBar("Инструменты");
    auto* resetAction = toolbar->addAction("Сброс");
    connect(resetAction, &QAction::triggered, m_drawingWidget, &DrawingWidget::reset);

    statusBar()->showMessage("Готово");

    connect(m_drawingWidget, &DrawingWidget::classificationChanged,
            this, &MainWindow::onClassificationChanged);

    connect(applyBtn, &QPushButton::clicked,
            this, &MainWindow::applyInputPoints);

    setWindowTitle("Point vs Segment — Новый UI");
}

PlaneGeometry::Point2D MainWindow::parsePoint(const QString& xStr,
                                              const QString& yStr,
                                              bool& ok) const
{
    ok = true;
    PlaneGeometry::Point2D p{0,0};

    try {
        std::string xs = xStr.trimmed().toStdString();
        std::string ys = yStr.trimmed().toStdString();

        if (!xs.empty())
            p.x = static_cast<PlaneGeometry::Real>(std::stold(xs));
        else
            ok = false;

        if (!ys.empty())
            p.y = static_cast<PlaneGeometry::Real>(std::stold(ys));
        else
            ok = false;
    } catch (...) {
        ok = false;
    }

    return p;
}

void MainWindow::applyInputPoints()
{
    bool okA = false, okB = false, okP = false;
    auto A = parsePoint(m_axEdit->text(), m_ayEdit->text(), okA);
    auto B = parsePoint(m_bxEdit->text(), m_byEdit->text(), okB);
    auto P = parsePoint(m_pxEdit->text(), m_pyEdit->text(), okP);

    if (!okA || !okB || !okP) {
        QMessageBox::warning(this, tr("Ошибка ввода"),
                             tr("Не удалось корректно разобрать координаты.Проверьте формат чисел (используйте точку как разделитель)."));
        return;
    }

    m_drawingWidget->setPointsFromInput(A, B, P);
}

void MainWindow::onClassificationChanged(int orientation, bool hasSegment, bool pointOnSegment)
{
    if (!hasSegment) {
        statusBar()->showMessage(tr("Сначала задайте отрезок двумя точками A и B."));
        m_resultLabel->setText("—");
        return;
    }

    QString status;
    QString resText;

    if (!pointOnSegment && orientation == 0) {
        status = tr("Точка коллинеарна прямой AB, но лежит вне отрезка.");
        resText = "0";
    } else if (orientation > 0) {
        status = tr("Результат: 1 (точка слева от направленного отрезка AB)");
        resText = "1";
    } else if (orientation < 0) {
        status = tr("Результат: -1 (точка справа от направленного отрезка AB)");
        resText = "-1";
    } else {
        status = tr("Результат: 0 (точка лежит на отрезке)");
        resText = "0";
    }

    statusBar()->showMessage(status);
    m_resultLabel->setText(resText);
}
