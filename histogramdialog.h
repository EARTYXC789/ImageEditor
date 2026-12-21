#ifndef HISTOGRAMDIALOG_H
#define HISTOGRAMDIALOG_H
#include <QDialog>
#include "imageprocessor.h"

namespace Ui
{
class HistogramDialog;
}

class HistogramDialog : public QDialog
{
    Q_OBJECT
public:
    explicit HistogramDialog(QWidget *parent = nullptr);
    ~HistogramDialog() override;
    void setHistogram(const ImageProcessor::Histogram &);

private:
    Ui::HistogramDialog *ui;
    QImage drawHistogram(const ImageProcessor::Histogram &) const;
};
#endif
