#include "mainwindow.h"
#include "ui_mainwindow.h"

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

    statusBar()->showMessage("Ready");

}

MainWindow::~MainWindow()
{
    delete ui;
}


//----------------------------------------------------------------------

void MainWindow::openImage()
{
    QString path = QFileDialog::getOpenFileName(
        this,
        "Open Image",
        QString(),
        "Images (*.png *.jpg *.jpeg *.bmp)"
        );

    if (path.isEmpty())
        return;

    QImage image;

    if (!image.load(path)) {
        QMessageBox::warning(
            this, "Error", "無法開啟圖片");
        return;
    }

    currentImage = image;
    currentFilePath = path;

    refreshImage();

    statusBar()->showMessage("圖片開啟成功", 3000);
}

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
