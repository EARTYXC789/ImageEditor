#include "imageprocessor.h"

#include <QImageReader>

QImage ImageProcessor::loadImage(const QString &path)
{
    QImageReader reader(path);

    reader.setAutoTransform(true);

    return reader.read();
}

QImage ImageProcessor::resizeImage(
    const QImage &image,
    double scale)
{
    if (image.isNull() || scale <= 0)
        return QImage();

    int width = qMax(1, qRound(image.width() * scale));
    int height = qMax(1, qRound(image.height() * scale));

    return image.scaled(
        width,
        height,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );
}