#pragma once
#include <QWidget>
#include <QVector>
#include "Core/Geometry.h"

class DrawingWidget : public QWidget {
    Q_OBJECT
public:
    explicit DrawingWidget(QWidget *parent = nullptr);

    void rebuildTriangulation(); // вручную пересчитать триангуляцию

    bool autoUpdate = false; // флаг онлайн пересчета

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QVector<Point> points;
    QVector<Triangle> triangles;
    int draggingIndex; // индекс точки, которую тянем (-1 если не тянем)
};
