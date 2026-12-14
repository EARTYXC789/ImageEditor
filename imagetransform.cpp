
#include "imagetransform.h"
#include "ui_imagetransform.h"
#include "imageprocessor.h"

#include <QPixmap>
#include <QPushButton>
#include <QCheckBox>
#include <QDial>
#include <QLabel>
#include <QSignalBlocker>

ImageTransform::ImageTransform(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ImageTransform)
{
    ui->setupUi(this);

    setWindowTitle("ImageTransform");

    ui->labelPreview->setFixedSize(400, 300);
    ui->labelPreview->setAlignment(Qt::AlignCenter);

    ui->dialRotate->setRange(-180, 180);
    ui->dialRotate->setValue(0);
    ui->dialRotate->setNotchesVisible(true);

    // 鏡射執行按鈕
    connect(ui->btnExecute,
            &QPushButton::clicked,
            this,
            &ImageTransform::applyMirror);

    // 旋鈕
    connect(ui->dialRotate,
            &QDial::valueChanged,
            this,
            &ImageTransform::updatePreview);

    // 左轉 30 度
    connect(ui->btnLeft30,
            &QPushButton::clicked,
            this,
            &ImageTransform::rotateLeft30);

    // 右轉 30 度
    connect(ui->btnRight30,
            &QPushButton::clicked,
            this,
            &ImageTransform::rotateRight30);

    // 重設
    connect(ui->btnReset,
            &QPushButton::clicked,
            this,
            &ImageTransform::resetTransform);

    // 套用
    connect(ui->btnApply,
            &QPushButton::clicked,
            this,
            &QDialog::accept);

    // 取消
    connect(ui->btnCancel,
            &QPushButton::clicked,
            this,
            &QDialog::reject);

    ui->btnApply->setEnabled(false);
}

ImageTransform::~ImageTransform()
{
    delete ui;
}

// 接收主視窗傳來的圖片
void ImageTransform::setImage(
    const QImage &image)
{
    sourceImage = image;

    resetTransform();
}

// 將處理結果傳回主視窗
QImage ImageTransform::getResult() const
{
    return resultImage;
}

// 鏡射
void ImageTransform::applyMirror()
{
    horizontal =
        ui->checkHorizontal->isChecked();

    vertical =
        ui->checkVertical->isChecked();

    updatePreview();
}

// 左轉 30 度
void ImageTransform::rotateLeft30()
{
    ui->dialRotate->setValue(
        ui->dialRotate->value() - 30);
}

// 右轉 30 度
void ImageTransform::rotateRight30()
{
    ui->dialRotate->setValue(
        ui->dialRotate->value() + 30);
}

// 更新預覽
void ImageTransform::updatePreview()
{
    if (sourceImage.isNull())
        return;

    int angle = ui->dialRotate->value();

    ui->labelAngle->setText(
        QString::number(angle) + "°");

    // 每次從來源影像重新運算
    QImage image = ImageProcessor::flip(
        sourceImage,
        horizontal,
        vertical);

    resultImage = ImageProcessor::rotate(
        image, angle);

    ui->btnApply->setEnabled(
        !resultImage.isNull());

    if (resultImage.isNull()) {
        ui->labelPreview->clear();
        return;
    }

    QPixmap pixmap =
        QPixmap::fromImage(resultImage);

    pixmap.setDevicePixelRatio(1.0);

    // 小型像素測試圖使用最近鄰顯示
    Qt::TransformationMode mode =
        resultImage.width() < 32
                || resultImage.height() < 32
            ? Qt::FastTransformation
            : Qt::SmoothTransformation;

    ui->labelPreview->setPixmap(
        pixmap.scaled(
            ui->labelPreview->size(),
            Qt::KeepAspectRatio,
            mode));
}

// 重設所有轉換
void ImageTransform::resetTransform()
{
    horizontal = false;
    vertical = false;

    ui->checkHorizontal->setChecked(false);
    ui->checkVertical->setChecked(false);

    const QSignalBlocker blocker(ui->dialRotate);

    ui->dialRotate->setValue(0);

    updatePreview();
}
