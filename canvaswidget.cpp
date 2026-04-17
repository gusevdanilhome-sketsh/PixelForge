#include "canvaswidget.h"
#include "canvas.h"
#include "drawpixelcommand.h"

#include <QUndoStack>
#include <QPainter>
#include <QMouseEvent>

CanvasWidget::CanvasWidget(Canvas *canvas, QUndoStack *undoStack, QWidget *parent): QWidget(parent), m_canvas(canvas), m_undoStack(undoStack), m_drawingColor(Qt::black), m_isDrawing(false) {
    setFixedSize(canvas->size());
    setMouseTracking(true);

    connect(m_canvas, &Canvas::pixelChanged, this, &CanvasWidget::onPixelChanged);
    connect(m_canvas, &Canvas::canvasCleared, this, &CanvasWidget::onCanvasCleared);
}

void CanvasWidget::setDrawingColor(const QColor &color) {
    m_drawingColor = color;
}

QColor CanvasWidget::drawingColor() const {
    return m_drawingColor;
}

void CanvasWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.drawImage(0, 0, m_canvas->image());
}

void CanvasWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_isDrawing = true;
        m_lastPoint = event->pos();
        drawPixelAt(event->pos());
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event) {
    if (m_isDrawing && (event->buttons() & Qt::LeftButton)) {
        // Рисуем линию между последней и текущей точкой, чтобы не было пропусков
        QPoint current = event->pos();
        QPoint delta = current - m_lastPoint;
        int steps = std::max(std::abs(delta.x()), std::abs(delta.y()));
        if (steps > 0) {
            for (int i = 0; i <= steps; ++i) {
                QPoint p = m_lastPoint + delta * i / steps;
                drawPixelAt(p);
            }
        } else {
            drawPixelAt(current);
        }
        m_lastPoint = current;
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_isDrawing = false;
    }
}

void CanvasWidget::drawPixelAt(const QPoint &pos) {
    if (!m_canvas->image().rect().contains(pos))
        return;

    QColor currentColor = m_canvas->pixelColor(pos);
    if (currentColor == m_drawingColor)
        return; // Ничего не меняется

    auto command = new DrawPixelCommand(m_canvas, pos, m_drawingColor);
    m_undoStack->push(command);
}

void CanvasWidget::onPixelChanged(const QPoint &pos) {
    // Обновляем только область вокруг изменённого пикселя
    update(QRect(pos, QSize(1, 1)));
}

void CanvasWidget::onCanvasCleared() {
    update();
}