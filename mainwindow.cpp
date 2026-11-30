#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "imageprocessor.h"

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


    statusBar()->showMessage("Ready");

}

MainWindow::~MainWindow()
{
    delete ui;
}


//----------------------------------------------------------------------

void MainWindow::openImage()
{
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

    // 5. 更新目前的影像資料
    currentImage = image;
    currentFilePath = path;

    // 6. 更新視窗
    refreshImage();

    // 7. 顯示狀態
    statusBar()->showMessage("圖片開啟成功", 3000);
}

//----------------------------------------------------------------------

void MainWindow::refreshImage()
{
    if (currentImage.isNull())
        return;

    QPixmap pixmap = QPixmap::fromImage(currentImage);

    imageLabel->setPixmap(pixmap);
    imageLabel->resize(pixmap.size());
}

//----------------------------------------------------------------------

void MainWindow::cropImage()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Crop", "請先開啟圖片");
        return;
    }

    bool ok = false;

    int width = QInputDialog::getInt(
        this, "Crop", "裁剪寬度（像素）",
        (currentImage.width() + 1) / 2,
        1, currentImage.width(), 1, &ok);

    if (!ok)
        return;

    int height = QInputDialog::getInt(
        this, "Crop", "裁剪高度（像素）",
        (currentImage.height() + 1) / 2,
        1, currentImage.height(), 1, &ok);

    if (!ok)
        return;

    int x = (currentImage.width() - width) / 2;
    int y = (currentImage.height() - height) / 2;

    currentImage = currentImage.copy(
        x, y, width, height);

    refreshImage();
}

void MainWindow::rotateImage()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Rotate", "請先開啟圖片");
        return;
    }

    QTransform transform;
    transform.rotate(90);

    currentImage = currentImage.transformed(transform);

    refreshImage();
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

void MainWindow::zoomIn()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Zoom In", "請先開啟圖片"
            );

        return;
    }

    QImage result =
        ImageProcessor::resizeImage(currentImage, 2.0);

    showResult(result);
}

void MainWindow::zoomOut()
{
    if (currentImage.isNull()) {
        QMessageBox::information(
            this, "Zoom Out", "請先開啟圖片"
            );

        return;
    }

    QImage result =
        ImageProcessor::resizeImage(currentImage, 0.5);

    showResult(result);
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