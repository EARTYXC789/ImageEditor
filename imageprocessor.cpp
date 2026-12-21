#include "imageprocessor.h"
#include <QImageReader>
#include <QTransform>
#include <QtMath>
#include <cmath>

QImage ImageProcessor::loadImage(const QString &path)
{
    QImageReader reader(path);
    reader.setAutoTransform(true);
    return reader.read();
}

QImage ImageProcessor::resizeImage(const QImage &im, double scale)
{
    if (im.isNull() || scale <= 0)
        return {};
    return im.scaled(qMax(1, qRound(im.width() * scale)), qMax(1, qRound(im.height() * scale)),
                     Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

QImage ImageProcessor::rotate(const QImage &im, double angle)
{
    if (im.isNull())
        return {};
    if (angle == 0)
        return im;
    QTransform t;
    t.rotate(angle);
    if (qFuzzyIsNull(std::fmod(angle, 90.0)))
        return im.transformed(t, Qt::FastTransformation);
    return im.convertToFormat(QImage::Format_ARGB32).transformed(t, Qt::SmoothTransformation);
}

QImage ImageProcessor::flip(const QImage &im, bool h, bool v)
{
    if (!h && !v)
        return im;
    Qt::Orientations d;
    if (h)
        d |= Qt::Horizontal;
    if (v)
        d |= Qt::Vertical;
    return im.flipped(d);
}

QImage ImageProcessor::crop(const QImage &im, const QRect &r)
{
    QRect a = r.normalized().intersected(im.rect());
    if (a.isEmpty())
        return {};
    return im.copy(a);
}

ImageProcessor::Histogram ImageProcessor::calcHistogram(const QImage &im)
{
    Histogram bins{};
    if (im.isNull())
        return bins;
    for (int y = 0; y < im.height(); ++y)
        for (int x = 0; x < im.width(); ++x)
            ++bins[qGray(im.pixelColor(x, y).rgb())];
    return bins;
}
