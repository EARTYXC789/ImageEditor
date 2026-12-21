#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H
#include <QImage>
#include <QString>
#include <QRect>
#include <array>

class ImageProcessor
{
public:
    using Histogram = std::array<quint64, 256>;
    static QImage loadImage(const QString &);
    static QImage resizeImage(const QImage &, double);
    static QImage rotate(const QImage &, double);
    static QImage flip(const QImage &, bool, bool);
    static QImage crop(const QImage &, const QRect &);
    static Histogram calcHistogram(const QImage &);
};
#endif
