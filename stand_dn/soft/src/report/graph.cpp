#include "include/report/graph.h"

Graph * Graph::p_instance = 0;
GraphDestroyer Graph::destroyer;

GraphDestroyer::~GraphDestroyer() {
    delete p_instance;
}

void GraphDestroyer::initialize( Graph* p ) {
    p_instance = p;
}

Graph *Graph::getInstance() {
    qDebug() << "Graph::getInstance()";
    if(!p_instance)     {
        p_instance = new Graph();
        destroyer.initialize( p_instance);
        qDebug() << "Graph instance had created";
    }
    else {
        qDebug() << "Graph is the same";
    }
    return p_instance;
}

Graph::Graph()
{
    qDebug() << "Graph()";
}

Graph::~Graph()
{
    //qDebug() << "~Graph()";
}

void Graph::createFile(DataDnPlot *data)
{
    QwtPlotMarker *lineMarker1;
    QwtPlotMarker *lineMarker2;
    QwtPlotMarker *lineMarker3;
    QwtPlotGrid *grid;
    QwtLegend *legend;

    lineMarker1 = new QwtPlotMarker;
    lineMarker2 = new QwtPlotMarker;
    lineMarker3 = new QwtPlotMarker;
    grid = new QwtPlotGrid;
    legend = new QwtLegend;

    this->resize( 1000, 720 ); // Установка размеров виджета
    this->setPalette(QPalette (QPalette::Background, Qt::white)); // Фон виджета

    // Добавление кривых(ой) на график
    QwtPlotCurve *curve[data->freqSize];
    for (int fr = 0; fr < data->freqSize; fr++) {
        curve[fr] = new QwtPlotCurve();
        curve[fr]->setTitle( QString::number(data->freq[fr],'f',1) + " МГц" );
        curve[fr]->setPen( QPen(Qt::GlobalColor( Qt::red + fr ), 1, Qt::SolidLine) ); // цвет и толщина кривой
        curve[fr]->setRawSamples( data->angle, data->power[fr], data->angleSize );
        curve[fr]->attach( this ); // Отображение кривой на графике
    }

    // Маркеры линии
    lineMarker1->setLineStyle(QwtPlotMarker::HLine);
    lineMarker1->setLinePen(QPen(Qt::black, 1, Qt::DashLine));
    lineMarker1->setYValue(-3);
    lineMarker1->setLabelAlignment(Qt::AlignRight | Qt::AlignBottom);
    lineMarker1->setLabel(QString("минус 3 дБ от максимального уровня"));
    lineMarker1->attach(this);

    lineMarker2->setLineStyle(QwtPlotMarker::HLine);
    lineMarker2->setLinePen(QPen(Qt::black, 1, Qt::SolidLine));
    lineMarker2->setYValue(0);
    lineMarker2->attach(this);

    lineMarker3->setLineStyle(QwtPlotMarker::VLine);
    lineMarker3->setLinePen(QPen(Qt::black, 1, Qt::SolidLine));
    lineMarker3->setXValue(0);
    lineMarker3->attach(this);

//    // Маркеры кривой
////    QwtSymbol *symbol = new QwtSymbol( QwtSymbol::Ellipse,
////        QBrush( Qt::yellow ), QPen( Qt::red, 2 ), QSize( 8, 8 ) );
////    curve->setSymbol( symbol );

    // Добавление сетки на график
    grid->setMajorPen(QPen( Qt::gray, 0, Qt::SolidLine )); // Цвет и толщина основных линий
    grid->setMinorPen(QPen( Qt::gray, 0, Qt::DotLine )); // Цвет и толщина дополнительных линий
    grid->enableYMin(true); // Дополнительные линии оси Y
    grid->enableXMin(true); // Дополнительные линии оси X
    grid->attach( this ); // Отображение сетки на графике

    // Отображение легенды
    this->insertLegend(legend);

    // Надписи
    this->setTitle( data->title );
    this->setAxisTitle(QwtPlot::yLeft, "Нормированный уровень мощности, дБм");
    this->setAxisTitle(QwtPlot::xBottom, data->xLabel);
    this->setAxisScale(QwtPlot::yLeft,-50,3,5); // Границы оси Y
    this->setAxisScale(QwtPlot::xBottom,-60,60,5); // Границы оси X

    this->replot(); // Принудительная прорисовка графика
    QPixmap px = this->grab(); // Захват изображения графика с виджита
    QMatrix matrix; // Вспомогательная матрица
    matrix.rotate( -90 ); // Поворот вспомогательной матрицы
    px = px.transformed( matrix ); // Запихивание изображения в повёрнутую матрицу

    // Удаление элементов виджета
    for (int fr = 0; fr < data->freqSize; fr++) {
        delete curve[fr];
    }

    delete legend;
    delete grid;
    delete lineMarker1;
    delete lineMarker2;
    delete lineMarker3;

    px.save(data->file); // Сохранение изображения графика в файл
}
