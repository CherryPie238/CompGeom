#include "Canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <cmath>

DrawingWidget::DrawingWidget(QWidget *parent) : QWidget(parent), draggingIndex(-1) {
    setMouseTracking(true);
}

void DrawingWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Рисуем треугольники
    painter.setPen(QPen(Qt::blue, 1));
    for (const auto &t : triangles) {
        painter.drawLine(QPointF(t.a.x, t.a.y), QPointF(t.b.x, t.b.y));
        painter.drawLine(QPointF(t.b.x, t.b.y), QPointF(t.c.x, t.c.y));
        painter.drawLine(QPointF(t.c.x, t.c.y), QPointF(t.a.x, t.a.y));
    }

    // Рисуем точки
    painter.setPen(Qt::black);
    painter.setBrush(Qt::black);
    for (const auto &p : points) {
        painter.drawEllipse(QPointF(p.x, p.y), 5, 5);
    }
}

void DrawingWidget::mousePressEvent(QMouseEvent* event) {
    QPointF pos = event->position();
    draggingIndex = -1;

    // Проверяем, кликнули ли на существующую точку
    for (int i = 0; i < points.size(); ++i) {
        if (std::hypot(points[i].x - pos.x(), points[i].y - pos.y()) < 5) {
            draggingIndex = i;
            break;
        }
    }

    // Если не кликнули на точку, добавляем новую
    if (draggingIndex == -1) {
        points.append({pos.x(), pos.y()});
        if (autoUpdate) rebuildTriangulation();
        update();
        draggingIndex = -1; // сбрасываем, чтобы новая точка не "прилипла"
    }
}

void DrawingWidget::mouseMoveEvent(QMouseEvent* event) {
    if (draggingIndex != -1) {
        QPointF pos = event->position();
        points[draggingIndex] = {pos.x(), pos.y()};
        if (autoUpdate) rebuildTriangulation();
        update();
    }
}

void DrawingWidget::mouseReleaseEvent(QMouseEvent*) {
    draggingIndex = -1; // отпускаем любую перетаскиваемую точку
}

void DrawingWidget::rebuildTriangulation() {
    // Явное копирование в std::vector для совместимости с любой версией Qt
    std::vector<Point> stdPoints;
    stdPoints.reserve(points.size());
    for (const auto &p : points) {
        stdPoints.push_back(p);
    }

    std::vector<Triangle> temp = Geometry::delaunayTriangulation(stdPoints);

    triangles.clear();
    triangles.reserve(temp.size());
    for (const auto &t : temp) {
        triangles.append(t);
    }

    update();
}
