
#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QImage>
#include <QString>
#include <QRect>

class ImageProcessor
{
public:
    static QImage loadImage(const QString &path);

    static QImage resizeImage(
        const QImage &image,
        double scale);

    static QImage rotate(
        const QImage &image,
        double angle);

    static QImage flip(
        const QImage &image,
        bool horizontal,
        bool vertical);

    static QImage crop(
        const QImage &image,
        const QRect &rect);
};

#endif // IMAGEPROCESSOR_H
