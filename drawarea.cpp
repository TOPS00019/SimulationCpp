#include "drawarea.h"
#include <QPainter>
#include <QMouseEvent>

DrawArea::DrawArea(QWidget *parent)
    : QOpenGLWidget(parent), time(), context(Context())
{
    setFocusPolicy(Qt::StrongFocus);

    QObject::connect(&(this->time), &QTimer::timeout,
                     this, &DrawArea::animate);
    time.start(16);

}

void DrawArea::paintEvent(QPaintEvent *e){
    QPainter p(this);
    p.fillRect(rect(),QBrush(Qt::white));
    double nbParticles = this->context.particles.size();
    double nbPlans = this->context.rectangleColliders.size();

    for(int i=0; i<nbParticles; i++){
        QRectF target(
            this->context.particles[i].pos.x - this->context.particles[i].radius, this->context.particles[i].pos.y - this->context.particles[i].radius,
            2.0F*this->context.particles[i].radius, 2.0F*this->context.particles[i].radius);
        p.setPen(Qt::red);
        p.setBrush(QBrush(Qt::red));
        p.drawEllipse(target);
    }
    for(int i=0; i<nbPlans; i++){
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::black);
        QPolygonF rectangle;
        Vec2 p1 = this->context.rectangleColliders[i].corners[0];
        Vec2 p2 = this->context.rectangleColliders[i].corners[1];
        Vec2 p3 = this->context.rectangleColliders[i].corners[2];
        Vec2 p4 = this->context.rectangleColliders[i].corners[3];

        QPointF a1(p1.x, p1.y);
        QPointF a2(p2.x, p2.y);
        QPointF a3(p3.x, p3.y);
        QPointF a4(p4.x, p4.y);

        rectangle << a1 << a2 << a3 << a4;
        p.drawPolygon(rectangle);

    }

}
void DrawArea::mouseDoubleClickEvent(QMouseEvent* event)
{

    if(event->button() == Qt::LeftButton){
        this->context.createParticle(Vec2{event->position().x(),event->position().y()});
    }
    else if(event->button() == Qt::RightButton){
        this->context.createLinkedParticles(4, Vec2{event->position().x(),event->position().y()});
    }





    update();
}


void DrawArea::keyPressEvent(QKeyEvent *event){
    if(event->key() == Qt::Key_Space){
        this->context.createLinkedParticles(4, Vec2{20,20});
        printf("space clicked\n");
    }

    update();

}



void DrawArea::animate(){
    this->context.updatePhysicalSystem();

    update();
}
