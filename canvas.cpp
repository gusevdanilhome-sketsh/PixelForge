#include "canvas.h"

Canvas::Canvas(const QSize &size, QObject *parent): QObject(parent), m_image(size, QImage::Format_ARGB32) {
    m_image.fill(Qt::white);
}

QColor Canvas::pixelColor(const QPoint &pos) const {
    QMutexLocker locker(&m_mutex);

    if (!m_image.rect().contains(pos)) {
        return QColor();
    }

    return m_image.pixelColor(pos);
}

void Canvas::setPixelColor(const QPoint &pos, const QColor &color) {
    if (!m_image.rect().contains(pos)) {
        return;
    }

    {
        QMutexLocker locker(&m_mutex);
        m_image.setPixelColor(pos, color);
    }
    emit pixelChanged(pos);
}

QSize Canvas::size() const {
    QMutexLocker locker(&m_mutex);

    return m_image.size();
}

const QImage& Canvas::image() const {
    QMutexLocker locker(&m_mutex);
    return m_image;
}

void Canvas::clear(const QColor &color) {
    {
        QMutexLocker locker(&m_mutex);
        m_image.fill(color);
    }
    emit canvasCleared();
}
