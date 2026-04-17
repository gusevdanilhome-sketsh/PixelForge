#ifndef CANVAS_H
#define CANVAS_H

#include <QObject>
#include <QImage>
#include <QColor>
#include <QSize>
#include <QMutex>

class Canvas: public QObject {
    Q_OBJECT

    public:
        explicit Canvas(const QSize &size, QObject *parent = nullptr);

        // Потокобезопасные методы доступа к пикселям
        QColor pixelColor(const QPoint &pos) const;
        void setPixelColor(const QPoint &pos, const QColor &color);

        QSize size() const;
        const QImage& image() const;

        void clear(const QColor &color = Qt::white);

    signals:
        void pixelChanged(const QPoint &pos);
        void canvasCleared();

    private:
        QImage m_image;
        mutable QMutex m_mutex;
};

#endif // CANVAS_H