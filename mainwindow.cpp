#include "mainwindow.h"
#include "canvaswidget.h"
#include "Canvas.h"

#include <QUndoStack>
#include <QUndoView>
#include <QToolBar>
#include <QAction>
#include <QColorDialog>
#include <QMessageBox>
#include <QDockWidget>

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), m_currentColor(Qt::black) {
    setWindowTitle(tr("PixelForge - Минимальный прототип"));

    // 1. Создаём холст (например, 400x400)
    m_canvas = new Canvas(QSize(400, 400), this);

    // 2. Создаём стек Undo/Redo
    m_undoStack = new QUndoStack(this);

    // 3. Создаём виджет для рисования
    m_canvasWidget = new CanvasWidget(m_canvas, m_undoStack, this);
    setCentralWidget(m_canvasWidget);

    // 4. Настраиваем панель инструментов
    QToolBar *toolBar = addToolBar(tr("Инструменты"));

    // Действия Undo/Redo
    m_undoAction = m_undoStack->createUndoAction(this, tr("Отменить"));
    m_undoAction->setShortcut(QKeySequence::Undo);
    toolBar->addAction(m_undoAction);

    m_redoAction = m_undoStack->createRedoAction(this, tr("Повторить"));
    m_redoAction->setShortcut(QKeySequence::Redo);
    toolBar->addAction(m_redoAction);

    toolBar->addSeparator();

    // Выбор цвета
    QAction *colorAction = toolBar->addAction(tr("Цвет"));
    connect(colorAction, &QAction::triggered, this, &MainWindow::chooseColor);

    // Очистка холста
    QAction *clearAction = toolBar->addAction(tr("Очистить"));
    connect(clearAction, &QAction::triggered, this, &MainWindow::clearCanvas);

    // Опционально: отображение истории команд (можно открыть как dock)
    QUndoView *undoView = new QUndoView(m_undoStack);
    QDockWidget *dock = new QDockWidget(tr("История команд"), this);
    dock->setWidget(undoView);
    addDockWidget(Qt::RightDockWidgetArea, dock);
}

void MainWindow::chooseColor() {
    QColor color = QColorDialog::getColor(m_currentColor, this, tr("Выбор цвета рисования"));
    if (color.isValid()) {
        m_currentColor = color;
        m_canvasWidget->setDrawingColor(color);
    }
}

void MainWindow::clearCanvas() {
    if (QMessageBox::question(this, tr("Очистка"), tr("Очистить весь холст? Это действие можно отменить.")) == QMessageBox::Yes) {
        // Для очистки тоже можно создать команду, но для простоты сделаем прямо
        m_canvas->clear();
        m_undoStack->clear(); // очищаем историю после полной очистки (или можно сделать UndoCommand)
    }
}