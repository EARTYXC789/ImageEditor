#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QImage>
#include <QString>

class ImageProcessor
{
public:
    static QImage loadImage(const QString &path);

    // 新增
    static QImage resizeImage(
        const QImage &image,
        double scale
        );
};

#endif // IMAGEPROCESSOR_H