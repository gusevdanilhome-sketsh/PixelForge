#include "drawpixelcommand.h"
#include "canvas.h"

DrawPixelCommand::DrawPixelCommand(Canvas *canvas, const QPoint &pos, const QColor &newColor, QUndoCommand *parent): QUndoCommand(parent), m_canvas(canvas), m_pos(pos), m_newColor(newColor) {
    m_oldColor = canvas->pixelColor(pos);
    setText(QObject::tr("Рисование пикселя (%1, %2)").arg(pos.x()).arg(pos.y()));
}

void DrawPixelCommand::undo() {
    m_canvas->setPixelColor(m_pos, m_oldColor);
}

void DrawPixelCommand::redo() {
    m_canvas->setPixelColor(m_pos, m_newColor);
}