#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "qcustomplot.h"
#include "muParser.h"

mu::Parser f,g;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton, SIGNAL(clicked()),this,SLOT(plot()));
    connect(ui->sumabtn, SIGNAL(clicked()),this,SLOT(suma()));
    connect(ui->restabtn, SIGNAL(clicked()),this,SLOT(resta()));
    connect(ui->multbtn, SIGNAL(clicked()),this,SLOT(mult()));
    connect(ui->divbtn, SIGNAL(clicked()),this,SLOT(div()));
    connect(ui->areabtn, SIGNAL(clicked()),this,SLOT(area()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::plot()
{
    ui->consola->setReadOnly(true);
    try{
        f.SetExpr(ui->fx->text().toStdWString());
    }
    catch(mu::ParserError &e){
        ui->consola->append("Error: función 'f(x)' inválida" + QString(e.GetMsg().c_str()));
        return;
    }
    try{
        g.SetExpr(ui->gx->text().toStdWString());
    }
    catch(mu::ParserError &e){
        ui->consola->append("Error: función 'g(x)' inválida" + QString(e.GetMsg().c_str()));
        return;
    }
    int N = ui->plot_N->text().toInt();
    x.resize(N);
    y.resize(N);
    gx.resize(N);
    gy.resize(N);

    xmax = ui->plot_max->text().toDouble();
    xmin = ui->plot_min->text().toDouble();
    double dx = (xmax - xmin) / (double)N;
    double var,gvar;
    f.DefineVar(L"x", &var);
    g.DefineVar(L"x", &gvar);
    for(int i=0; i<N;i++){
        x[i] = xmin + (dx * (double)i);
        var = x[i];
        try{
        y[i] = f.Eval();
        }
        catch(mu::ParserError &e) {
            ui->consola->append("Error evaluando función fx: " + QString(e.GetMsg().c_str()));
            return;
        }
        if (std::isinf(y[i])) {
            ui->consola->append("'y' es infinito en 'x' de fx= " + QString::number(x[i]));
            y[i] = std::numeric_limits<double>::quiet_NaN();
            continue;
        }

        if (std::isnan(y[i])) {
            ui->consola->append("Advertencia: error de sintaxis en x de fx= " + QString::number(x[i]));
            y[i] = std::numeric_limits<double>::quiet_NaN();
            continue;
        }
    }

    for(int i=0; i<N;i++){
        gx[i] = xmin + (dx * (double)i);
        gvar = gx[i];
    try{
        gy[i] = g.Eval();
    }
    catch(mu::ParserError &e) {
        ui->consola->append("Error evaluando función gx: " + QString(e.GetMsg().c_str()));
        return;
    }
    if (std::isinf(gy[i])) {
        ui->consola->append("'y' es infinito en 'x' de gx: " + QString::number(gx[i]));
        gy[i] = std::numeric_limits<double>::quiet_NaN();
        continue;
    }

    if (std::isnan(gy[i])) {
        ui->consola->append("Advertencia: error de sintaxis en x de gx: " + QString::number(gx[i]));
        gy[i] = std::numeric_limits<double>::quiet_NaN();
        continue;
    }
    }
    ui->grafico->clearGraphs();
    ui->grafico->addGraph();
    ui->grafico->addGraph();
    ui->grafico->graph(0)->setData(x, y);
    ui->grafico->graph(1)->setData(gx, gy);
    ui->grafico->graph(0)->rescaleAxes();
    ui->grafico->graph(1)->rescaleAxes();
    ui->grafico->graph(0)->setPen(QPen(QColor(255, 182, 193), 3));
    ui->grafico->graph(1)->setPen(QPen(QColor(148, 0, 211)));
    ui->grafico->replot();
}
void MainWindow::suma(){
    QVector<double> sumx, sumy;
    for(int i=0;i<x.size();i++){
        sumx.push_back(x[i]+gx[i]);
        sumy.push_back(y[i]+gy[i]);
    }
    ui->grafico->clearGraphs();
    ui->grafico->addGraph();
    ui->grafico->graph(0)->setData(sumx, sumy);
    ui->grafico->graph(0)->rescaleAxes();
    ui->grafico->graph(0)->setPen(QPen(Qt::red));
    ui->grafico->replot();
}
void MainWindow::resta(){
    QVector<double> resx, resy;
    for(int i=0;i<x.size();i++){
        resx.push_back(x[i]-gx[i]);
        resy.push_back(y[i]-gy[i]);
    }
    ui->grafico->clearGraphs();
    ui->grafico->addGraph();
    ui->grafico->graph(0)->setData(resx, resy);
    ui->grafico->graph(0)->rescaleAxes();
    ui->grafico->graph(0)->setPen(QPen(Qt::red));
    ui->grafico->replot();
}
void MainWindow::mult(){
    QVector<double> multx, multy;
    for(int i=0;i<x.size();i++){
        multx.push_back(x[i]+gx[i]);
        multy.push_back(y[i]+gy[i]);
    }
    ui->grafico->clearGraphs();
    ui->grafico->addGraph();
    ui->grafico->graph(0)->setData(multx, multy);
    ui->grafico->graph(0)->rescaleAxes();
    ui->grafico->graph(0)->setPen(QPen(Qt::red));
    ui->grafico->replot();
}
void MainWindow::div(){
    QVector<double> divx, divy;
    for(int i=0;i<x.size();i++){
        divx.push_back(x[i]+gx[i]);
        divy.push_back(y[i]+gy[i]);
    }
    ui->grafico->clearGraphs();
    ui->grafico->addGraph();
    ui->grafico->graph(0)->setData(x, y);
    ui->grafico->graph(0)->rescaleAxes();
    ui->grafico->graph(0)->setPen(QPen(Qt::red));
    ui->grafico->replot();
}
double MainWindow::interpolar(const QVector<double> &gx, const QVector<double> &gy, double x)
{
    for (int i = 0; i < gx.size() - 1; i++)
    {
        if (x >= gx[i] && x <= gx[i+1])
        {
            double x0 = gx[i];
            double x1 = gx[i+1];
            double y0 = gy[i];
            double y1 = gy[i+1];
            return y0 + (x - x0) * ((y1 - y0) / (x1 - x0));
        }
    }
    return NAN;
}
void MainWindow::area()
{
    double xizq = ui->Xizq->text().toDouble();
    double xder = ui->Xder->text().toDouble();
    int izq_i = -1;
    int der_i = -1;
    QVector<double> vx,vy,vnose;
    if(xder<xizq){
        ui->consola->append("Su 'X' derecha es mayor a la izquierda");
    }
    if(xder-xizq < 2){
        ui->consola->append("Puntos muy cerca como para analizar");
    }

    for (int i = 0; i < gx.size(); i++) {
        if (gx[i] >= xizq && izq_i == -1) izq_i = i;//encontrar en que posicion del vector comienza el x que pidieron
        if (gx[i] >= xder && der_i == -1) der_i = i;//lo mismo que lo de arriba pero por derecha jiji
        if(izq_i==-1 || der_i==-1){
            if(xizq>xmax){
                ui->consola->append("Tu X izquierda es mayor a los valores de X dados en la funcion");
            }
            if(xder<xmin){
                ui->consola->append("Tu X derecha es menor a los valores de X dados en la funcion");
            }
        }
    }
    double areaTotal = 0.0;
    double paso = gx[1] - gx[0];
    for (double x1 = xizq; x1 < xder; x1 += paso)
    {
        double y1 = interpolar(gx, gy, x1);
        double y2 = interpolar(gx, gy, x1 + paso);
        if (std::isnan(y1) || std::isnan(y2))
            break;  // por si el último paso se pasa de vivo
        double area = (y1 + y2) / 2.0 * paso;
        areaTotal = areaTotal + area;
        vx.push_back(x1);
        vy.push_back(y1);
        vnose.push_back(0); //para hacer una linea recta debajo para el grafico del area
    }
    ui->area->setText(QString::number(areaTotal));
    ui->grafico->clearGraphs();
    ui->grafico->addGraph();
    ui->grafico->addGraph();
    ui->grafico->graph(0)->setData(vx, vy);
    ui->grafico->graph(1)->setData(vx, vnose);
    ui->grafico->graph(0)->setPen(QPen(Qt::red));
    ui->grafico->graph(1)->setPen(QPen(Qt::blue));
    ui->grafico->graph(0)->setBrush(QColor(255, 0, 0, 70));
    ui->grafico->graph(0)->setChannelFillGraph(ui->grafico->graph(1));
    ui->grafico->graph(0)->rescaleAxes();
    ui->grafico->graph(1)->rescaleAxes();
    ui->grafico->replot();
}

