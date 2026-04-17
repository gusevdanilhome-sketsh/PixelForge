#ifndef DRAWPIXELCOMMAND_H
#define DRAWPIXELCOMMAND_H

#include <QUndoCommand>
#include <QPoint>
#include <QColor>

class Canvas;

class DrawPixelCommand: public QUndoCommand {
    public:
        explicit DrawPixelCommand(Canvas *canvas, const QPoint &pos, const QColor &newColor, QUndoCommand *parent = nullptr);

        void undo() override;
        void redo() override;

    private:
        Canvas *m_canvas;
        QPoint m_pos;
        QColor m_oldColor;
        QColor m_newColor;
};

#endif // DRAWPIXELCOMMAND_H