#ifndef GRAPH_H
#define GRAPH_H

#include <qwt_plot.h>
#include <qwt_plot_grid.h>
#include <qwt_plot.h>
#include <qwt_plot_grid.h>
#include <qwt_legend.h>
#include <qwt_plot_curve.h>
#include <qwt_symbol.h>
#include <qwt_plot_marker.h>

#include "include/data/dataDnPlot.h"
#include <windows.h>

class Graph;  // Опережающее объявление

class GraphDestroyer // Класс - уничтожитель Graph
{
  private:
    Graph* p_instance;
  public:
    ~GraphDestroyer();
    void initialize( Graph* p );
};

class Graph : public QwtPlot
{
    Q_OBJECT

private:
  static Graph* p_instance;
  static GraphDestroyer destroyer;

protected:
  Graph();
  Graph( const Graph* );
  Graph* operator=( Graph* );
  ~Graph();
  friend class GraphDestroyer;

public:
  static Graph *getInstance();

public slots:
    void createFile(DataDnPlot *data);
};

#endif // GRAPH_H
