#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QVector<double> x,gx;
    QVector<double> y,gy;
    double xmax;
    double xmin;
private slots:
    void plot();
    void suma();
    void resta();
    void mult();
    void div();
    double interpolar(const QVector<double> &gx, const QVector<double> &gy, double x1);
    void area();
};
#endif // MAINWINDOW_H
