#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QImage>
#include <QStack>
#include <QPoint>
#include <QRect>
#include <QString>

class QLabel;
class QRubberBand;
class HistogramDialog;
namespace Ui
{
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    bool eventFilter(QObject *, QEvent *) override;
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
    void applyCrop(const QRect &);
    void undo();
    void showHistogram();

private:
    Ui::MainWindow *ui;
    void refreshImage();
    void setZoom(double);
    void cancelCrop();
    void commitImage(const QImage &);
    bool writeImage(const QString &, int quality = -1);
    QImage originalImage, currentImage;
    QString currentFilePath;
    QLabel *imageLabel = nullptr;
    double zoomFactor = 1.0;
    bool cropMode = false, selecting = false;
    QPoint startPoint;
    QRubberBand *rubberBand = nullptr;
    QStack<QImage> undoHistory;
    HistogramDialog *histogramDialog = nullptr;
};
#endif
