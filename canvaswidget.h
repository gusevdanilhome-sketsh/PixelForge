#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QPoint>
#include <QColor>

class Canvas;
class QUndoStack;

class CanvasWidget : public QWidget {
    Q_OBJECT

    public:
        explicit CanvasWidget(Canvas *canvas, QUndoStack *undoStack, QWidget *parent = nullptr);

        void setDrawingColor(const QColor &color);
        QColor drawingColor() const;

    protected:
        void paintEvent(QPaintEvent *event) override;
        void mousePressEvent(QMouseEvent *event) override;
        void mouseMoveEvent(QMouseEvent *event) override;
        void mouseReleaseEvent(QMouseEvent *event) override;

    private slots:
        void onPixelChanged(const QPoint &pos);
        void onCanvasCleared();

    private:
        void drawPixelAt(const QPoint &pos);

        Canvas *m_canvas;
        QUndoStack *m_undoStack;
        QColor m_drawingColor;
        bool m_isDrawing;
        QPoint m_lastPoint;
};

#endif // CANVASWIDGET_H