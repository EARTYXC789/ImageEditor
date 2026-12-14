#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "imageprocessor.h"
#include "imagetransform.h"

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
#include <QTransform>
#include <QDialog>
#include <QVBoxLayout>
#include <QScrollBar>
#include <QMouseEvent>
#include <QRubberBand>
#include <QShortcut>
#include <QKeySequence>
#include <QtMath>
#include <cmath>


namespace {
// 限制預覽面積與單邊尺寸；只限制顯示，不改變實際影像。
constexpr double MaxPreviewPixels = 64000000.0;
constexpr double MaxPreviewSide = 32767.0;

double maximumPreviewZoom(const QImage &image)
{
    if (image.isNull())
        return 1.0;

    const double w = image.width();
    const double h = image.height();
    return qMin(8.0, qMin(std::sqrt(MaxPreviewPixels / (w * h)),
                          MaxPreviewSide / qMax(w, h)));
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Image Editor");

    // 建立中央圖片顯示元件
    imageLabel = new QLabel;
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumSize(0, 0);
    imageLabel->setText("請使用 File > Open Image 開啟圖片");

    // 將 QLabel 放進 QScrollArea
    ui->scrollArea->setWidgetResizable(false);
    ui->scrollArea->setWidget(imageLabel);

    // 新增以下兩行
    ui->scrollArea->setAlignment(Qt::AlignCenter);
    imageLabel->adjustSize();

    // 安裝滑鼠事件過濾器
    imageLabel->installEventFilter(this);

    imageLabel->setScaledContents(false);
    imageLabel->setFrameStyle(QFrame::NoFrame);
    imageLabel->setMargin(0);
    imageLabel->setContentsMargins(0, 0, 0, 0);

    // 建立裁剪選取框
    rubberBand = new QRubberBand(
        QRubberBand::Rectangle, imageLabel);

    rubberBand->setAttribute(
        Qt::WA_TransparentForMouseEvents);

    rubberBand->hide();

    QShortcut *cancelShortcut =
        new QShortcut(QKeySequence(Qt::Key_Escape), this);

    connect(cancelShortcut, &QShortcut::activated,
            this, &MainWindow::cancelCrop);

    // 檔案 QAction 的 Signal / Slot
    connect(ui->actionOpen_Image, &QAction::triggered,
            this, &MainWindow::openImage);

    connect(ui->actionSave, &QAction::triggered,
            this, &MainWindow::saveImage);

    connect(ui->actionSave_As, &QAction::triggered,
            this, &MainWindow::saveImageAs);

    connect(ui->actionExport, &QAction::triggered,
            this, &MainWindow::exportImage);

    connect(ui->actionExit, &QAction::triggered,
            this, &QWidget::close);

    // 影像處理 QAction
    connect(ui->actionCrop, &QAction::triggered,
            this, &MainWindow::cropImage);

    connect(ui->actionRotate_Right_90, &QAction::triggered,
            this, &MainWindow::rotateImage);

    // 左側工具按鈕也使用既有 QAction
    connect(ui->btnCrop, &QPushButton::clicked,
            ui->actionCrop, &QAction::trigger);

    connect(ui->btnRotate, &QPushButton::clicked,
            ui->actionRotate_Right_90, &QAction::trigger);

    connect(ui->actionZoom_In, &QAction::triggered,
            this, &MainWindow::zoomIn);

    connect(ui->actionZoom_Out, &QAction::triggered,
            this, &MainWindow::zoomOut);

    // 選單、工具列與側邊按鈕共用同一個 QAction
    connect(ui->actionImageTransform, &QAction::triggered,
            this, &MainWindow::openTransform);

    connect(ui->btnTransform, &QPushButton::clicked,
            ui->actionImageTransform, &QAction::trigger);

    connect(ui->btnZoomIn, &QPushButton::clicked,
            this, &MainWindow::zoomIn);

    connect(ui->btnZoomOut, &QPushButton::clicked,
            this, &MainWindow::zoomOut);

    connect(ui->btnCenterImage, &QPushButton::clicked,
            this, &MainWindow::centerImage);

    connect(ui->actionUndo,
            &QAction::triggered,
            this,
            &MainWindow::undo);

    ui->actionUndo->setEnabled(false);

    statusBar()->showMessage("Ready");

}

MainWindow::~MainWindow()
{
    delete ui;
}


//----------------------------------------------------------------------

void MainWindow::openImage()
{
    cancelCrop();
    // 1. 開啟檔案選擇視窗
    QString path = QFileDialog::getOpenFileName(
        this,
        "Open Image",
        QString(),
        "Images (*.png *.jpg *.jpeg *.bmp)"
        );

    // 2. 使用者取消選擇
    if (path.isEmpty())
        return;

    // 3. 交給 ImageProcessor 讀取影像
    QImage image = ImageProcessor::loadImage(path);

    // 4. 檢查是否成功讀取
    if (image.isNull()) {
        QMessageBox::warning(
            this,
            "Error",
            "無法開啟圖片"
            );

        return;
    }

    originalImage = image;
    currentImage = image;
    currentFilePath = path;

    zoomFactor = 1.0;

    // 清除上一張圖片的復原紀錄
    undoHistory.clear();

    ui->actionUndo->setEnabled(false);

    // 6. 更新視窗
    refreshImage();

    // 7. 顯示狀態
    statusBar()->showMessage("圖片開啟成功", 3000);
}

//----------------------------------------------------------------------

void MainWindow::refreshImage()
{
    // 更換影像、縮放或復原時，舊選取範圍失效。
    cancelCrop();

    if (currentImage.isNull())
        return;

    // 復原或旋轉可能改變尺寸，重新檢查預覽倍率上限。
    zoomFactor = qMin(zoomFactor, maximumPreviewZoom(currentImage));

    QImage preview = ImageProcessor::resizeImage(currentImage, zoomFactor);
    QPixmap pixmap = QPixmap::fromImage(preview);

    if (pixmap.isNull()) {
        // 不保留舊預覽，以免使用錯誤座標進行裁剪。
        imageLabel->setText("無法建立圖片預覽");
        imageLabel->setFixedSize(imageLabel->sizeHint());
        statusBar()->showMessage("無法建立圖片預覽", 3000);
        return;
    }

    pixmap.setDevicePixelRatio(1.0);
    imageLabel->setPixmap(pixmap);
    imageLabel->setFixedSize(pixmap.size());

    statusBar()->showMessage(
        QString("%1 x %2 px | Zoom: %3%")
            .arg(currentImage.width())
            .arg(currentImage.height())
            .arg(zoomFactor * 100, 0, 'f', 1));
}

//----------------------------------------------------------------------

void MainWindow::cropImage()
{
    if (currentImage.isNull() || imageLabel->pixmap().isNull())
        return;

    if (cropMode) {
        cancelCrop();
        return;
    }

    cropMode = true;

    imageLabel->setCursor(Qt::CrossCursor);

    statusBar()->showMessage(
        "請使用滑鼠拖曳選取裁剪範圍");
}

void MainWindow::rotateImage()
{
    if (currentImage.isNull())
        return;

    QImage result =
        ImageProcessor::rotate(currentImage, 90);

    commitImage(result);
}

//----------------------------------------------------------------------

bool MainWindow::writeImage(
    const QString &path, int quality)
{
    if (currentImage.isNull())
        return false;

    QImageWriter writer(path);

    if (quality >= 0)
        writer.setQuality(quality);

    if (!writer.write(currentImage)) {
        QMessageBox::warning(
            this, "Save Error", writer.errorString());
        return false;
    }

    statusBar()->showMessage("圖片已儲存", 3000);
    return true;
}

//----------------------------------------------------------------------

void MainWindow::saveImage()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Save", "請先開啟圖片");
        return;
    }

    if (currentFilePath.isEmpty()) {
        saveImageAs();
        return;
    }

    writeImage(currentFilePath);
}

void MainWindow::saveImageAs()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Save As", "請先開啟圖片");
        return;
    }

    QString selectedFilter;

    QString path = QFileDialog::getSaveFileName(
        this,
        "Save As",
        currentFilePath,
        "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)",
        &selectedFilter
        );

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

//----------------------------------------------------------------------

void MainWindow::exportImage()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Export", "請先開啟圖片");
        return;
    }

    QFileInfo info(currentFilePath);

    QString suggestedPath =
        info.absolutePath() + "/" +
        info.completeBaseName() + "_export.png";

    QString selectedFilter;

    QString path = QFileDialog::getSaveFileName(
        this,
        "Export Image",
        suggestedPath,
        "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)",
        &selectedFilter
        );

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
    QString suffix = QFileInfo(path).suffix().toLower();

    if (suffix == "jpg" || suffix == "jpeg") {
        bool ok = false;

        quality = QInputDialog::getInt(
            this, "JPEG Quality",
            "品質（1-100）",
            90, 1, 100, 1, &ok);

        if (!ok)
            return;
    }

    if (writeImage(path)) {
        QMessageBox::information(
            this, "Export",
            "輸出成功，可以繼續編輯圖片。");
    }
}

//----------------------------------------------------------------------

void MainWindow::setZoom(double factor)
{
    if (currentImage.isNull())
        return;

    const double upper = maximumPreviewZoom(currentImage);
    const double lower = qMin(0.1, upper);
    const double next = qBound(lower, factor, upper);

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

void MainWindow::showResult(const QImage &image)
{
    if (image.isNull()) {
        QMessageBox::warning(
            this, "Error", "影像處理失敗"
            );

        return;
    }

    // 建立新視窗
    QDialog *dialog = new QDialog(this);

    dialog->setWindowTitle("處理結果");

    dialog->setAttribute(Qt::WA_DeleteOnClose);

    // 建立 Layout
    QVBoxLayout *layout = new QVBoxLayout(dialog);

    // 建立影像顯示元件
    QLabel *label = new QLabel;

    label->setAlignment(Qt::AlignCenter);

    QPixmap pixmap = QPixmap::fromImage(image);

    label->setPixmap(pixmap);
    label->resize(pixmap.size());

    // 建立捲動區域
    QScrollArea *scrollArea = new QScrollArea;

    scrollArea->setWidgetResizable(false);
    scrollArea->setAlignment(Qt::AlignCenter);
    scrollArea->setWidget(label);

    layout->addWidget(scrollArea);

    // 限制初始視窗大小
    dialog->resize(
        qMin(image.width() + 40, 900),
        qMin(image.height() + 40, 700)
        );

    // 顯示視窗
    dialog->show();
}

//----------------------------------------------------------------------

void MainWindow::openTransform()
{
    if (currentImage.isNull())
        return;

    cancelCrop();

    ImageTransform dialog(this);
    dialog.setImage(currentImage);

    if (dialog.exec() == QDialog::Accepted) {
        QImage result = dialog.getResult();

        if (!result.isNull()) {
            commitImage(result);
        }
    }
}

void MainWindow::centerImage()
{
    if (currentImage.isNull())
        return;

    ui->scrollArea->setAlignment(Qt::AlignCenter);

    auto *h = ui->scrollArea->horizontalScrollBar();
    auto *v = ui->scrollArea->verticalScrollBar();

    h->setValue(h->minimum() + (h->maximum() - h->minimum()) / 2);
    v->setValue(v->minimum() + (v->maximum() - v->minimum()) / 2);
}


bool MainWindow::eventFilter(
    QObject *watched, QEvent *event)
{
    if (watched == imageLabel && cropMode) {

        // 按下滑鼠
        if (event->type() == QEvent::MouseButtonPress) {

            auto *mouse =
                static_cast<QMouseEvent *>(event);

            if (mouse->button() == Qt::RightButton) {
                cancelCrop();
                return true;
            }

            if (mouse->button() == Qt::LeftButton) {

                startPoint = mouse->position().toPoint();
                if (!imageLabel->rect().contains(startPoint))
                    return true;

                selecting = true;

                rubberBand->setGeometry(
                    QRect(startPoint, QSize(1, 1)));

                rubberBand->show();

                return true;
            }
        }

        // 移動滑鼠
        if (event->type() == QEvent::MouseMove
            && selecting) {

            auto *mouse =
                static_cast<QMouseEvent *>(event);

            if (!(mouse->buttons() & Qt::LeftButton)) {
                cancelCrop();
                return true;
            }

            QRect area(
                startPoint,
                mouse->position().toPoint());

            rubberBand->setGeometry(
                area.normalized()
                    .intersected(imageLabel->rect()));

            return true;
        }

        // 放開滑鼠
        if (event->type() == QEvent::MouseButtonRelease
            && selecting) {

            auto *mouse =
                static_cast<QMouseEvent *>(event);

            if (mouse->button() == Qt::LeftButton) {

                QPoint endPoint =
                    mouse->position().toPoint();

                QRect area(startPoint, endPoint);

                area = area.normalized()
                           .intersected(imageLabel->rect());

                cancelCrop();

                if (startPoint != endPoint
                    && !area.isEmpty()) {
                    applyCrop(area);
                }

                return true;
            }
        }
    }

    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::cancelCrop()
{
    const bool wasActive = cropMode || selecting;
    cropMode = false;
    selecting = false;

    if (rubberBand)
        rubberBand->hide();
    if (imageLabel)
        imageLabel->unsetCursor();

    if (wasActive)
        statusBar()->clearMessage();
}


void MainWindow::applyCrop(const QRect &rect)
{
    if (currentImage.isNull() || imageLabel->pixmap().isNull())
        return;

    if (imageLabel->width() <= 0 ||
        imageLabel->height() <= 0)
        return;

    // 計算預覽與實際影像的比例
    double sx =
        double(currentImage.width())
        / imageLabel->width();

    double sy =
        double(currentImage.height())
        / imageLabel->height();

    // 轉換影像座標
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

    // 執行裁剪
    QImage result =
        ImageProcessor::crop(currentImage, area);

    commitImage(result);
}


void MainWindow::commitImage(const QImage &image)
{
    if (image.isNull())
        return;

    // 沒有變更就不儲存紀錄
    if (image == currentImage)
        return;

    // 儲存修改前的圖片
    if (!currentImage.isNull()) {

        undoHistory.push(currentImage);

        // 最多保留 20 筆紀錄
        while (undoHistory.size() > 20)
            undoHistory.removeFirst();
    }

    // 更新圖片
    currentImage = image;

    ui->actionUndo->setEnabled(
        !undoHistory.isEmpty());

    refreshImage();
}


void MainWindow::undo()
{
    cancelCrop();

    if (undoHistory.isEmpty())
        return;

    // 取出上一次的圖片
    currentImage = undoHistory.pop();

    ui->actionUndo->setEnabled(
        !undoHistory.isEmpty());

    refreshImage();

    statusBar()->showMessage(
        "已復原上一個操作", 3000);
}
