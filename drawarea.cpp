#include "drawarea.h"
#include <QPainter>
#include <QMouseEvent>

DrawArea::DrawArea(QWidget *parent)
    : QOpenGLWidget(parent), time(), context(Context())
{

    QObject::connect(&(this->time), &QTimer::timeout,
                     this, &DrawArea::animate);
    time.start(16);

}

void DrawArea::paintEvent(QPaintEvent *e){
    QPainter p(this);
    p.fillRect(rect(),QBrush(Qt::white));


    for(int i=0; i<this->context.nbParticles; i++){
        QRectF target(
            this->context.particles[i]->pos.x - this->context.particles[i]->radius, this->context.particles[i]->pos.y - this->context.particles[i]->radius,
            2.0F*this->context.particles[i]->radius, 2.0F*this->context.particles[i]->radius);
        p.setPen(Qt::red);
        p.setBrush(QBrush(Qt::red));
        p.drawEllipse(target);
}
}
void DrawArea::mouseDoubleClickEvent(QMouseEvent* event)
{
    this->context.createParticle(Vec2{event->position().x(),event->position().y()});
        update();




    update();
}

void DrawArea::animate(){
    this->context.updatePhysicalSystem();

    update();
}
