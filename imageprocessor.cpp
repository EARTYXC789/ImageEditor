
#include "imageprocessor.h"
#include <cmath>
#include <QImageReader>
#include <QTransform>
#include <QtMath>

// 開啟圖片
QImage ImageProcessor::loadImage(
    const QString &path)
{
    QImageReader reader(path);
    reader.setAutoTransform(true);

    return reader.read();
}

// 縮放圖片
QImage ImageProcessor::resizeImage(
    const QImage &image,
    double scale)
{
    if (image.isNull() || scale <= 0)
        return QImage();

    int width =
        qMax(1, qRound(image.width() * scale));

    int height =
        qMax(1, qRound(image.height() * scale));

    return image.scaled(
        width,
        height,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);
}

// 旋轉圖片
QImage ImageProcessor::rotate(
    const QImage &image,
    double angle)
{
    if (image.isNull())
        return QImage();

    if (angle == 0)
        return image;

    QTransform transform;
    transform.rotate(angle);

    // 90 度的倍數不需要平滑插值
    if (qFuzzyIsNull(std::fmod(angle, 90.0))) {
        return image.transformed(
            transform,
            Qt::FastTransformation);
    }

    return image.convertToFormat(
                    QImage::Format_ARGB32)
        .transformed(
            transform,
            Qt::SmoothTransformation);
}

// 水平與垂直鏡射
QImage ImageProcessor::flip(
    const QImage &image,
    bool horizontal,
    bool vertical)
{
    if (!horizontal && !vertical)
        return image;

    Qt::Orientations direction;

    if (horizontal)
        direction |= Qt::Horizontal;

    if (vertical)
        direction |= Qt::Vertical;

    return image.flipped(direction);
}

// 裁剪圖片
QImage ImageProcessor::crop(
    const QImage &image,
    const QRect &rect)
{
    QRect area = rect.normalized()
    .intersected(image.rect());

    if (area.isEmpty())
        return QImage();

    return image.copy(area);
}
