#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QString>
#include <QRubberBand>
#include <QPoint>
#include <QRect>
#include <QEvent>
#include <QStack>

class QLabel;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    bool eventFilter(QObject *watched,
                     QEvent *event) override;

private slots:
    void openImage();
    void saveImage();
    void saveImageAs();
    void exportImage();

    void cropImage();
    void rotateImage();

    void zoomIn();
    void zoomOut();

    void openTransform();
    void centerImage();

    void applyCrop(const QRect &rect);
    void undo();

private:
    Ui::MainWindow *ui;

    void refreshImage();
    void setZoom(double factor);
    void showResult(const QImage &image);
    void cancelCrop();
    void commitImage(const QImage &image);

    bool writeImage(const QString &path, int quality = -1);

    QImage originalImage;
    QImage currentImage;

    QString currentFilePath;
    QLabel *imageLabel = nullptr;

    double zoomFactor = 1.0;

    // 滑鼠裁剪
    bool cropMode = false;
    bool selecting = false;
    QPoint startPoint;
    QRubberBand *rubberBand = nullptr;

    // 復原：最多保留 20 筆編輯前的影像
    QStack<QImage> undoHistory;
};

#endif
