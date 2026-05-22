#include "BallTarget.h"

BallTarget::BallTarget(Mesh *shape, unsigned int id, const QVector3D &pt, float size)
    : Target(shape, id, pt, size)
{}

BallTarget::BallTarget(Mesh *shape, unsigned int id, float x, float y, float z, float size)
    : Target(shape, id, QVector3D(x, y, z), size)
{}

BallTarget::~BallTarget() {}

void BallTarget::render(QGLCamera *cam, const QList<PointLight> &lights)
{
    if (m_shape)
    {
        m_shape->setPosition(m_position);
        m_shape->setScale(QVector3D(m_size, m_size, m_size));
        m_shape->render(cam, lights);
    }
}

bool BallTarget::intersect(const QVector3D &pt) const
{
    return false;
}
