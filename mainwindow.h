#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QString>

class QLabel;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

private slots:
    void openImage();
    void saveImage();
    void saveImageAs();
    void exportImage();

    void cropImage();
    void rotateImage();

    void zoomIn();
    void zoomOut();

private:
    void refreshImage();
    void showResult(const QImage &image);
    bool writeImage(const QString &path, int quality = -1);

    QImage currentImage;
    QString currentFilePath;
    QLabel *imageLabel = nullptr;

};
#endif // MAINWINDOW_H
