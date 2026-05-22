#ifndef BALLTARGET_H
#define BALLTARGET_H



#include "Target.h"

/// ==============================================================
///    BALL TARGET
/// -------------
/// Classe fille de cible 3D positionnée et
/// représentant une sphère ayant une couleur et une taille (rayon)
///
/// A écrire dans sa globalité par les étudiants

class BallTarget : public Target
{
public:
    BallTarget(Mesh *shape, unsigned int id, const QVector3D & pt, float size );
    BallTarget(Mesh *shape, unsigned int id, float x, float y, float z, float size );
    virtual ~BallTarget() override;

    virtual void render(QGLCamera *cam, const QList<PointLight> &lights) override;
    virtual bool intersect(const QVector3D &pt) const override;

    QVector3D m_originalPos;
};

#endif
