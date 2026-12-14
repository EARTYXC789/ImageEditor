
#ifndef IMAGETRANSFORM_H
#define IMAGETRANSFORM_H

#include <QDialog>
#include <QImage>

namespace Ui {
class ImageTransform;
}

class ImageTransform : public QDialog
{
    Q_OBJECT

public:
    explicit ImageTransform(QWidget *parent = nullptr);
    ~ImageTransform();

    void setImage(const QImage &image);
    QImage getResult() const;

private slots:
    void applyMirror();
    void updatePreview();
    void rotateLeft30();
    void rotateRight30();
    void resetTransform();

private:
    Ui::ImageTransform *ui;

    QImage sourceImage;
    QImage resultImage;

    bool horizontal = false;
    bool vertical = false;
};

#endif
