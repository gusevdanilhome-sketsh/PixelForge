#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Canvas;
class CanvasWidget;
class QUndoStack;
class QUndoView;
class QToolBar;

class MainWindow: public QMainWindow {
    Q_OBJECT

    public:
        explicit MainWindow(QWidget *parent = nullptr);

    private slots:
        void chooseColor();
        void clearCanvas();

    private:
        Canvas *m_canvas;
        CanvasWidget *m_canvasWidget;
        QUndoStack *m_undoStack;

        QColor m_currentColor;
        QAction *m_undoAction;
        QAction *m_redoAction;
};

#endif // MAINWINDOW_H