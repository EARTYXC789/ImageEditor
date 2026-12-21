#include "histogramdialog.h"
#include "ui_histogramdialog.h"
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QtMath>
#include <algorithm>
#include <numeric>

HistogramDialog::HistogramDialog(QWidget *parent) : QDialog(parent), ui(new Ui::HistogramDialog)
{
    ui->setupUi(this);
    setModal(false);
    setAttribute(Qt::WA_DeleteOnClose, false);
    connect(ui->btnClose, &QPushButton::clicked, this, &QDialog::close);
}

HistogramDialog::~HistogramDialog()
{
    delete ui;
}

void HistogramDialog::setHistogram(const ImageProcessor::Histogram &bins)
{
    QImage chart = drawHistogram(bins);
    if (chart.isNull())
    {
        ui->histogramLabel->setText("無法建立直方圖");
        ui->infoLabel->clear();
        return;
    }
    ui->histogramLabel->setPixmap(QPixmap::fromImage(chart));
    ui->infoLabel->setText(QString("像素總數：%1 | 最高次數：%2")
                               .arg(std::accumulate(bins.begin(), bins.end(), quint64(0)))
                               .arg(*std::max_element(bins.begin(), bins.end())));
}

QImage HistogramDialog::drawHistogram(const ImageProcessor::Histogram &bins) const
{
    constexpr int left = 100, top = 25, baseline = 290, plotHeight = baseline - top,
        plotWidth = 512;
    QImage chart(640, 340, QImage::Format_RGB32);
    if (chart.isNull())
        return {};
    chart.fill(Qt::white);
    QPainter p(&chart);
    p.setPen(Qt::black);
    quint64 maxCount = *std::max_element(bins.begin(), bins.end());
    p.drawText(left, 15, "Pixel Count");
    p.drawText(300, 330, "Grayscale");
    for (int g : {0, 64, 128, 192, 255})
    {
        int x = left + g * 2;
        p.drawLine(x, baseline, x, baseline + 5);
        p.drawText(QRect(x - 20, baseline + 7, 40, 20), Qt::AlignCenter, QString::number(g));
    }
    if (maxCount > 0)
    {
        int divisions = int(qMin(maxCount, quint64(4)));
        for (int i = 0; i <= divisions; ++i)
        {
            quint64 count = (maxCount / divisions) * i + ((maxCount % divisions) * i) / divisions;
            int y = baseline - qRound(double(count) / double(maxCount) * plotHeight);
            p.setPen(QColor(220, 220, 220));
            p.drawLine(left, y, left + plotWidth, y);
            p.setPen(Qt::black);
            p.drawText(QRect(0, y - 10, left - 8, 20), Qt::AlignRight | Qt::AlignVCenter,
                       QString::number(count));
        }
        for (int g = 0; g < 256; ++g)
        {
            if (!bins[g])
                continue;
            int h = qBound(1, qRound(double(bins[g]) / double(maxCount) * plotHeight), plotHeight);
            p.fillRect(left + g * 2, baseline - h, 2, h, Qt::black);
        }
    }
    else
        p.drawText(chart.rect(), Qt::AlignCenter, "No pixel data");
    p.setPen(Qt::black);
    p.drawLine(left - 1, top, left - 1, baseline);
    p.drawLine(left - 1, baseline, left + plotWidth, baseline);
    p.end();
    return chart;
}
