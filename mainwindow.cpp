
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "imageprocessor.h"
#include "imagetransform.h"
#include "histogramdialog.h"

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
#include <QImageWriter>
#include <QInputDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QScrollArea>
#include <QStatusBar>
#include <QScrollBar>
#include <QMouseEvent>
#include <QRubberBand>
#include <QShortcut>
#include <QKeySequence>
#include <QDialog>
#include <QtMath>
#include <cmath>

namespace {

// 限制預覽面積與單邊尺寸
constexpr double MaxPreviewPixels = 64000000.0;
constexpr double MaxPreviewSide = 32767.0;

double maximumPreviewZoom(const QImage &image)
{
    if (image.isNull())
        return 1.0;

    const double w = image.width();
    const double h = image.height();

    return qMin(
        8.0,
        qMin(
            std::sqrt(MaxPreviewPixels / (w * h)),
            MaxPreviewSide / qMax(w, h)));
}

}

// ==================================================
// 建構函數
// ==================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 使用 Qt Designer 建立的圖片顯示元件
    imageLabel = ui->imageLabel;
    imageLabel->adjustSize();

    // 安裝滑鼠事件過濾器
    imageLabel->installEventFilter(this);

    // 建立裁剪選取框
    rubberBand = new QRubberBand(
        QRubberBand::Rectangle,
        imageLabel);

    rubberBand->setAttribute(
        Qt::WA_TransparentForMouseEvents);

    rubberBand->hide();

    // ESC 取消裁剪
    QShortcut *cancelShortcut =
        new QShortcut(
            QKeySequence(Qt::Key_Escape),
            this);

    connect(cancelShortcut,
            &QShortcut::activated,
            this,
            &MainWindow::cancelCrop);

    // ==============================================
    // 檔案操作
    // ==============================================

    connect(ui->actionOpen_Image,
            &QAction::triggered,
            this,
            &MainWindow::openImage);

    connect(ui->actionSave,
            &QAction::triggered,
            this,
            &MainWindow::saveImage);

    connect(ui->actionSave_As,
            &QAction::triggered,
            this,
            &MainWindow::saveImageAs);

    connect(ui->actionExport,
            &QAction::triggered,
            this,
            &MainWindow::exportImage);

    connect(ui->actionExit,
            &QAction::triggered,
            this,
            &QWidget::close);

    // ==============================================
    // 影像處理
    // ==============================================

    connect(ui->actionCrop,
            &QAction::triggered,
            this,
            &MainWindow::cropImage);

    connect(ui->actionRotate_Right_90,
            &QAction::triggered,
            this,
            &MainWindow::rotateImage);

    connect(ui->btnCrop,
            &QPushButton::clicked,
            ui->actionCrop,
            &QAction::trigger);

    connect(ui->btnRotate,
            &QPushButton::clicked,
            ui->actionRotate_Right_90,
            &QAction::trigger);

    connect(ui->actionZoom_In,
            &QAction::triggered,
            this,
            &MainWindow::zoomIn);

    connect(ui->actionZoom_Out,
            &QAction::triggered,
            this,
            &MainWindow::zoomOut);

    connect(ui->actionImageTransform,
            &QAction::triggered,
            this,
            &MainWindow::openTransform);

    connect(ui->btnTransform,
            &QPushButton::clicked,
            ui->actionImageTransform,
            &QAction::trigger);

    connect(ui->btnZoomIn,
            &QPushButton::clicked,
            this,
            &MainWindow::zoomIn);

    connect(ui->btnZoomOut,
            &QPushButton::clicked,
            this,
            &MainWindow::zoomOut);

    connect(ui->btnCenterImage,
            &QPushButton::clicked,
            this,
            &MainWindow::centerImage);

    connect(ui->actionUndo,
            &QAction::triggered,
            this,
            &MainWindow::undo);

    ui->actionUndo->setEnabled(false);

    // ==============================================
    // 新增灰階直方圖 QAction
    // ==============================================

    connect(ui->actionHistogram,
            &QAction::triggered,
            this,
            &MainWindow::showHistogram);

    statusBar()->showMessage("Ready");
}

// ==================================================
// 解構函數
// ==================================================

MainWindow::~MainWindow()
{
    delete ui;
}

// ==================================================
// 開啟圖片
// ==================================================

void MainWindow::openImage()
{
    cancelCrop();

    QString path = QFileDialog::getOpenFileName(
        this,
        "Open Image",
        QString(),
        "Images (*.png *.jpg *.jpeg *.bmp)");

    // 使用者取消
    if (path.isEmpty())
        return;

    QImage image =
        ImageProcessor::loadImage(path);

    // 檢查是否成功讀取
    if (image.isNull()) {

        QMessageBox::warning(
            this,
            "Error",
            "無法開啟圖片");

        return;
    }

    // 保存來源影像與編輯影像
    originalImage = image;
    currentImage = image;

    currentFilePath = path;

    zoomFactor = 1.0;

    // 清除上一張圖片的復原紀錄
    undoHistory.clear();

    ui->actionUndo->setEnabled(false);

    // 成功開圖後啟用直方圖
    ui->actionHistogram->setEnabled(true);

    // 更新主視窗
    refreshImage();

    // 若直方圖視窗已開啟，立即刷新
    if (histogramDialog &&
        histogramDialog->isVisible()) {

        histogramDialog->setHistogram(
            ImageProcessor::calcHistogram(
                originalImage));
    }

    statusBar()->showMessage(
        "圖片開啟成功", 3000);
}

// ==================================================
// 更新圖片預覽
// ==================================================

void MainWindow::refreshImage()
{
    cancelCrop();

    if (currentImage.isNull())
        return;

    zoomFactor = qMin(
        zoomFactor,
        maximumPreviewZoom(currentImage));

    QImage preview =
        ImageProcessor::resizeImage(
            currentImage,
            zoomFactor);

    QPixmap pixmap =
        QPixmap::fromImage(preview);

    if (pixmap.isNull()) {

        imageLabel->setText(
            "無法建立圖片預覽");

        imageLabel->setFixedSize(
            imageLabel->sizeHint());

        statusBar()->showMessage(
            "無法建立圖片預覽", 3000);

        return;
    }

    pixmap.setDevicePixelRatio(1.0);

    imageLabel->setPixmap(pixmap);

    imageLabel->setFixedSize(
        pixmap.size());

    statusBar()->showMessage(
        QString("%1 x %2 px | Zoom: %3%")
            .arg(currentImage.width())
            .arg(currentImage.height())
            .arg(zoomFactor * 100, 0, 'f', 1));
}

// ==================================================
// 裁剪圖片
// ==================================================

void MainWindow::cropImage()
{
    if (currentImage.isNull() ||
        imageLabel->pixmap().isNull())
        return;

    if (cropMode) {

        cancelCrop();

        return;
    }

    cropMode = true;

    imageLabel->setCursor(
        Qt::CrossCursor);

    statusBar()->showMessage(
        "請使用滑鼠拖曳選取裁剪範圍");
}

// ==================================================
// 旋轉圖片
// ==================================================

void MainWindow::rotateImage()
{
    if (currentImage.isNull())
        return;

    QImage result =
        ImageProcessor::rotate(
            currentImage, 90);

    commitImage(result);
}

// ==================================================
// 寫入圖片
// ==================================================

bool MainWindow::writeImage(
    const QString &path,
    int quality)
{
    if (currentImage.isNull())
        return false;

    QImageWriter writer(path);

    if (quality >= 0)
        writer.setQuality(quality);

    if (!writer.write(currentImage)) {

        QMessageBox::warning(
            this,
            "Save Error",
            writer.errorString());

        return false;
    }

    statusBar()->showMessage(
        "圖片已儲存", 3000);

    return true;
}

// ==================================================
// 儲存圖片
// ==================================================

void MainWindow::saveImage()
{
    if (currentImage.isNull()) {

        QMessageBox::information(
            this,
            "Save",
            "請先開啟圖片");

        return;
    }

    if (currentFilePath.isEmpty()) {

        saveImageAs();

        return;
    }

    writeImage(currentFilePath);
}

// ==================================================
// 另存圖片
// ==================================================

void MainWindow::saveImageAs()
{
    if (currentImage.isNull()) {

        QMessageBox::information(
            this,
            "Save As",
            "請先開啟圖片");

        return;
    }

    QString selectedFilter;

    QString path = QFileDialog::getSaveFileName(
        this,
        "Save As",
        currentFilePath,
        "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)",
        &selectedFilter);

    if (path.isEmpty())
        return;

    if (QFileInfo(path).suffix().isEmpty()) {

        if (selectedFilter.startsWith("JPEG"))
            path += ".jpg";

        else if (selectedFilter.startsWith("BMP"))
            path += ".bmp";

        else
            path += ".png";
    }

    if (writeImage(path))
        currentFilePath = path;
}

// ==================================================
// 匯出圖片
// ==================================================

void MainWindow::exportImage()
{
    if (currentImage.isNull()) {

        QMessageBox::information(
            this,
            "Export",
            "請先開啟圖片");

        return;
    }

    QFileInfo info(currentFilePath);

    QString suggestedPath =
        info.absolutePath() + "/" +
        info.completeBaseName() +
        "_export.png";

    QString selectedFilter;

    QString path = QFileDialog::getSaveFileName(
        this,
        "Export Image",
        suggestedPath,
        "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)",
        &selectedFilter);

    if (path.isEmpty())
        return;

    if (QFileInfo(path).suffix().isEmpty()) {

        if (selectedFilter.startsWith("JPEG"))
            path += ".jpg";

        else if (selectedFilter.startsWith("BMP"))
            path += ".bmp";

        else
            path += ".png";
    }

    int quality = -1;

    QString suffix =
        QFileInfo(path).suffix().toLower();

    if (suffix == "jpg" || suffix == "jpeg") {

        bool ok = false;

        quality = QInputDialog::getInt(
            this,
            "JPEG Quality",
            "品質（1-100）",
            90, 1, 100, 1,
            &ok);

        if (!ok)
            return;
    }

    if (writeImage(path)) {

        QMessageBox::information(
            this,
            "Export",
            "輸出成功，可以繼續編輯圖片。");
    }
}

// ==================================================
// 縮放
// ==================================================

void MainWindow::setZoom(double factor)
{
    if (currentImage.isNull())
        return;

    const double upper =
        maximumPreviewZoom(currentImage);

    const double lower =
        qMin(0.1, upper);

    const double next =
        qBound(lower, factor, upper);

    if (qFuzzyCompare(next, zoomFactor))
        return;

    zoomFactor = next;

    refreshImage();
}

void MainWindow::zoomIn()
{
    setZoom(zoomFactor * 1.25);
}

void MainWindow::zoomOut()
{
    setZoom(zoomFactor / 1.25);
}

// ==================================================
// 幾何轉換
// ==================================================

void MainWindow::openTransform()
{
    if (currentImage.isNull())
        return;

    cancelCrop();

    ImageTransform dialog(this);

    dialog.setImage(currentImage);

    if (dialog.exec() == QDialog::Accepted) {

        QImage result =
            dialog.getResult();

        if (!result.isNull())
            commitImage(result);
    }
}

// ==================================================
// 圖片置中
// ==================================================

void MainWindow::centerImage()
{
    if (currentImage.isNull())
        return;

    ui->scrollArea->setAlignment(
        Qt::AlignCenter);

    auto *h =
        ui->scrollArea->horizontalScrollBar();

    auto *v =
        ui->scrollArea->verticalScrollBar();

    h->setValue(
        h->minimum() +
        (h->maximum() - h->minimum()) / 2);

    v->setValue(
        v->minimum() +
        (v->maximum() - v->minimum()) / 2);
}

// ==================================================
// 滑鼠事件
// ==================================================

bool MainWindow::eventFilter(
    QObject *watched,
    QEvent *event)
{
    if (watched == imageLabel && cropMode) {

        // 按下滑鼠
        if (event->type() ==
            QEvent::MouseButtonPress) {

            auto *mouse =
                static_cast<QMouseEvent *>(event);

            if (mouse->button() ==
                Qt::RightButton) {

                cancelCrop();

                return true;
            }

            if (mouse->button() ==
                Qt::LeftButton) {

                startPoint =
                    mouse->position().toPoint();

                if (!imageLabel->rect()
                         .contains(startPoint))
                    return true;

                selecting = true;

                rubberBand->setGeometry(
                    QRect(startPoint, QSize(1, 1)));

                rubberBand->show();

                return true;
            }
        }

        // 移動滑鼠
        if (event->type() ==
                QEvent::MouseMove &&
            selecting) {

            auto *mouse =
                static_cast<QMouseEvent *>(event);

            if (!(mouse->buttons() &
                  Qt::LeftButton)) {

                cancelCrop();

                return true;
            }

            QRect area(
                startPoint,
                mouse->position().toPoint());

            rubberBand->setGeometry(
                area.normalized()
                    .intersected(
                        imageLabel->rect()));

            return true;
        }

        // 放開滑鼠
        if (event->type() ==
                QEvent::MouseButtonRelease &&
            selecting) {

            auto *mouse =
                static_cast<QMouseEvent *>(event);

            if (mouse->button() ==
                Qt::LeftButton) {

                QPoint endPoint =
                    mouse->position().toPoint();

                QRect area(
                    startPoint,
                    endPoint);

                area = area.normalized()
                           .intersected(
                               imageLabel->rect());

                cancelCrop();

                if (startPoint != endPoint &&
                    !area.isEmpty()) {

                    applyCrop(area);
                }

                return true;
            }
        }
    }

    return QMainWindow::eventFilter(
        watched, event);
}

// ==================================================
// 取消裁剪
// ==================================================

void MainWindow::cancelCrop()
{
    const bool wasActive =
        cropMode || selecting;

    cropMode = false;
    selecting = false;

    if (rubberBand)
        rubberBand->hide();

    if (imageLabel)
        imageLabel->unsetCursor();

    if (wasActive)
        statusBar()->clearMessage();
}

// ==================================================
// 執行裁剪
// ==================================================

void MainWindow::applyCrop(
    const QRect &rect)
{
    if (currentImage.isNull() ||
        imageLabel->pixmap().isNull())
        return;

    if (imageLabel->width() <= 0 ||
        imageLabel->height() <= 0)
        return;

    double sx =
        double(currentImage.width()) /
        imageLabel->width();

    double sy =
        double(currentImage.height()) /
        imageLabel->height();

    int x1 = qFloor(rect.x() * sx);

    int y1 = qFloor(rect.y() * sy);

    int x2 = qCeil(
        (rect.x() + rect.width()) * sx);

    int y2 = qCeil(
        (rect.y() + rect.height()) * sy);

    QRect area(
        x1, y1,
        x2 - x1,
        y2 - y1);

    QImage result =
        ImageProcessor::crop(
            currentImage, area);

    commitImage(result);
}

// ==================================================
// 提交影像修改
// ==================================================

void MainWindow::commitImage(
    const QImage &image)
{
    if (image.isNull())
        return;

    if (image == currentImage)
        return;

    if (!currentImage.isNull()) {

        undoHistory.push(currentImage);

        // 最多保留 20 筆紀錄
        while (undoHistory.size() > 20)
            undoHistory.removeFirst();
    }

    // 只更新編輯影像，不修改來源影像
    currentImage = image;

    ui->actionUndo->setEnabled(
        !undoHistory.isEmpty());

    refreshImage();
}

// ==================================================
// 復原
// ==================================================

void MainWindow::undo()
{
    cancelCrop();

    if (undoHistory.isEmpty())
        return;

    currentImage = undoHistory.pop();

    ui->actionUndo->setEnabled(
        !undoHistory.isEmpty());

    refreshImage();
    statusBar()->showMessage(
        "已復原上一個操作", 3000);
}

// ==================================================
// 灰階直方圖
// ==================================================

void MainWindow::showHistogram()
{
    // 未載入來源影像時直接返回
    if (originalImage.isNull())
        return;

    // 統計來源影像，不使用編輯或預覽影像
    ImageProcessor::Histogram bins =
        ImageProcessor::calcHistogram(
            originalImage);

    // 第一次使用時才建立視窗
    if (!histogramDialog) {

        histogramDialog =
            new HistogramDialog(this);
    }

    // 每次重新更新統計結果
    histogramDialog->setHistogram(bins);

    // 非模態視窗
    histogramDialog->show();

    histogramDialog->raise();

    histogramDialog->activateWindow();
}
