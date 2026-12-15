#ifndef DRAWINGAREA_H
#define DRAWINGAREA_H

#include "context.h"
#include <QOpenGLWidget>
#include <QTimer>

class DrawArea : public QOpenGLWidget

{
public:
    DrawArea(QWidget* parent);

    void paintEvent(QPaintEvent *event) override;

    void mouseDoubleClickEvent(QMouseEvent* event) override;

    void animate();

private:
    float x = 0, y = 0;
    QTimer time;
    Context context;
};

#endif
