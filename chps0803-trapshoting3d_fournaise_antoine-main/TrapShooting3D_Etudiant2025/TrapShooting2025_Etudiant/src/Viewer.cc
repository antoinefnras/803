#include "Viewer.h"
#include "Mesh.h"
#include "PhongMaterial.h"

#include <QInputDialog>


#include <QScreen>
#include <iostream>
#include <QFile>
#include <QTextStream>
#include <QColor>
#include <QRegularExpression>
#include "ART/ArtTracker.h"


#define DEFAULTREADINGDATAPORT    5000
#define DEFAULTREADINGSERVERPORT 50110


Viewer::Viewer(char choice, const QMap<QString, QString> &params)
    : TrackingViewer( choice, params)
{
    m_dataPort = DEFAULTREADINGDATAPORT;
    m_serverPort = DEFAULTREADINGSERVERPORT;
    m_serverHost = ("192.168.95.31");
    m_tracker = nullptr;
    this->m_trackCamera = false;


    /// TODO - Instantiation du tracker répondant à la demande de l'utilisateur
    /// this->m_tracker = ???
    /// Si le tracker n'a pas pu est instantiée alors le message "m_tracker not allocated" est affiché et l'application est fermée
    ///
    /// TODO - Instantiation du tracker répondant à la demande de l'utilisateur

    switch (choice)
    {
    case 'A':
        m_tracker = new ArtTracker(this, m_serverHost, m_serverPort, m_dataPort);
        break;

    default:
        m_tracker = nullptr;
        break;
    }
    if (!m_tracker)
    {
        qDebug() << "m_tracker not allocated";
        exit(EXIT_FAILURE);
    }
}


Viewer::~Viewer()
{
    /// --- TODO : Un peu de menage ....

}






void Viewer::doTraveling( const QVector3D & t )
{
    /// TODO - effectue le traveling demandé, de direction t.

    this->update();
}


void Viewer::pause(bool ok)
{
    /// TODO - Pause ou relance le tracking
    ///


}

void Viewer::setTimerInterval(int i)
{
    if ( m_tracker )
    {
        this->m_tracker->stop();
        this->m_tracker->setReadFrequency(i);
        this->m_tracker->start();
    }
    Q_UNUSED( i );

}

// méthode spécifique à ArtDrawer, changement du port UDP pour la lecture des informations
void Viewer::changePort(int newPort)
{
    /// TODO - à compléter
    /// ...
    m_dataPort = static_cast<ushort>(newPort);

    ArtTracker* artTracker = dynamic_cast<ArtTracker*>(m_tracker);
    if (artTracker)
    {
        artTracker->changePort(m_dataPort);
    }
    else
    {
        qDebug() << "Viewer::changePort : tracker non instancié";
    }
}


void Viewer::createSceneEntities()
{
    qDebug() << " createSceneEntities .... ";
/// --- TODO : Ajout des géométries
/// ...
    addGeometry("cube",   new Geometry(":/3d/cube.obj") );
    addGeometry("sphere", new Geometry(":/3d/sphere.obj"));


/// --- TODO : Ajout des Materials
/// ...
    // Création du matériau PhongMaterial pour la cibl

    PhongMaterial* phongMat = new PhongMaterial(
        QColor::fromRgbF(0.3f,0.3f,0.3f),
        QColor::fromRgbF(1.0f,1.0f,1.0f),
        210000.0f
        );

/// --- TODO : Création des mesh
/// ...
    // Création du mesh m_targetAvatar à partir de la géométrie sphère
    Mesh* sphereMesh = new Mesh(getGeometry("sphere"), phongMat);
    sphereMesh->setMaterial(phongMat);
    m_targetAvatar = sphereMesh;
    m_ball = new BallTarget(m_targetAvatar, 1, QVector3D(200, 0, 0), ballSize);
    m_targets.push_back(m_ball);

    createSpiralScene(m_targetAvatar);


/// -------------- Ne pas modifier après ce code

// Ajout de la lumière de base
    m_lights.push_back( PointLight( getCamera()->getPosition() +
                                    getCamera()->getRightDir()*100.f  +
                                    getCamera()->getUpDir()*100.f, Qt::white ) );
    qDebug() << " fin createSceneEntities ";
}


// spirale d'archimède
// eq polaire : r = a. e^(b.teta)
// xM = r.cos θ et yM = r.sin θ.

void Viewer::createSpiralScene(Mesh *shape)
{
    /// TODO - Creation de la spirale de la scene via la lecture du fichier.
    ///        La spirale est constitué de cibles placées en spirale autour de l'axe Y.
    /// ...
    QFile file("spirale.txt");
    file.open(QIODevice::ReadOnly | QIODevice::Text);

    QTextStream in(&file);
    QString header = in.readLine();

    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.trimmed().isEmpty()) continue;

        QStringList fields = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        if (fields.size() < 8) continue;

        unsigned int id = fields[0].toUInt();
        float x = fields[1].toFloat();
        float y = fields[2].toFloat();
        float z = fields[3].toFloat();
        float ray = fields[4].toFloat();
        int r = fields[5].toInt();
        int g = fields[6].toInt();
        int b = fields[7].toInt();

        PhongMaterial* mat = new PhongMaterial(QColor(r,g,b), QColor(r,g,b), 100.0f);

        Mesh* mesh = new Mesh(shape->getGeometry(), mat);
        mesh->setScale(QVector3D(ray, ray, ray));
        mesh->setPosition(QVector3D(x, y, z));

        BallTarget* target = new BallTarget(mesh, id, QVector3D(x, y, z), ray);
        target->m_originalPos = QVector3D(x, y, z);
        m_targets.push_back(target);
    }

    file.close();
}

void Viewer::spiralAnim(float elapsed)
{
    /// TODO - Animation de la spirale
    /// ...

    m_coefAngleAnim += (elapsed / 150.f) *m_coefAngleSpirale;
    if (m_coefAngleAnim >= 360.f) m_coefAngleAnim -= 360.f;

    float angleRad = m_coefAngleAnim * M_PI / 180.f;

    for (Target* t : m_targets) {
        BallTarget* target = dynamic_cast<BallTarget*>(t);
        if (!target) continue;

        QVector3D pos = target->m_originalPos;
        float x = pos.x() * cos(angleRad) - pos.z() * sin(angleRad);
        float z = pos.x() * sin(angleRad) + pos.z() * cos(angleRad);
        target->setPosition(QVector3D(x, pos.y(), z));
    }
}


void Viewer::moveCamera(const QVector3D &m_ratioTA2GL, const QVector3D &m_decalOrigin)
{
    /// TODO - Déplacement de la camera
    /// ...
    if (!m_tracker) return;

    QVector3D headPos = m_tracker->getHead().position;

    QVector3D newCameraPos(
        (headPos.x() + m_decalOrigin.x()) * m_ratioTA2GL.x(),
        (headPos.y() + m_decalOrigin.y()) * m_ratioTA2GL.y(),
        (headPos.z() + m_decalOrigin.z()) * m_ratioTA2GL.z()
        );

    getCamera()->setViewMatrix(newCameraPos, QVector3D(0, 0, 0), QVector3D(0, 1, 0));
    this->update();
}

void Viewer::moveHand( const QVector3D & m_ratioTA2GL, const QVector3D & m_decalOrigin )
{
    /// TODO - Déplacement de l'avatar de la main
    /// ...
}


void Viewer::cleanDeadTarget( long long currentTime )
{
    /// TODO - Elimination des cibles mortes
    /// ...

}


void Viewer::manageInteraction( long long currentTime )
{
/// TODO - Gestion des interactions
/// ...


}

void  Viewer::animate        ()
{
    QString msg;
	long long currentTime = getCurrentTimeMillis();


/// TODO - Animation de la spirale
/// ...

    float elapsed = static_cast<float>(currentTime - m_lastAnimTimeSystem);
    spiralAnim(elapsed);
    m_lastAnimTimeSystem = currentTime;

/// TODO - Interactions Tracker
/// ...
    if (m_tracker) {
        msg += m_tracker->getLog();
    }

/// TODO - positionnement de la camera
/// ...
    QVector3D ratioTA2GL(1.0f, 1.0f, 1.0f);
    QVector3D decalOrigin(0.0f, 0.0f, 0.0f);

    moveCamera(ratioTA2GL, decalOrigin);

/// TODO -  main primaire virtuelle
/// ...


/// TODO - Gestion des collisions
/// ...


/// TODO - Interaction
/// ...






/// ------- Ne pas modifier
/// affichage du message dans l'interface
    if ( !msg.isEmpty() )       addMessage(msg);
	m_lastAnimTimeSystem = currentTime;
}


void  Viewer::drawInformation()
{
    glColor4f(1.,1.,0., 1.0);
    QFont font( "Arial", 10);
    font.setLetterSpacing(QFont::AbsoluteSpacing, 1 );
    font.setStretch( 100 );

    // Affichage du texte 2D
    // ----------------------
    //   coord screen
    /// TODO - Ajouter l'affichage du texte 2D.
    /// ...
    int y = 0, dy = 30;

    drawText(10, 50, QString(" - nb target : %1").arg(m_targets.size()), Qt::white, font);
}


void  Viewer::drawScene()
{	
 /// --- TODO - supprimer cette ligne et reprendre la version AS2MViewer et l'appliquer si besoin
        TrackingViewer::drawScene();
}

void Viewer::drawTargets()
{
    /// --- TODO - Dessin des cibles
    /// ...
    m_lights.push_back( PointLight(
    getCamera()->getPosition() + QVector3D(-30.f, 20.f, 1.f),
    Qt::white));

    //m_ball->render(getCamera(), m_lights);
    for (auto target : m_targets)
    {
        if(target!=m_ball){
            target->render(getCamera(), m_lights);
        }
    }
}


void Viewer::drawHands()
{
    /// --- TODO - Dessin de l'avatar de la main
    /// ...
}


void Viewer::drawIemeViewInFBo( int iView, FBO * fbo )
{
    auto * cs =  getStereoCamera();
    if ( cs != nullptr )
        cs->setIView( iView );

    if ( fbo )  fbo->bind();
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // dessin des entity (grille + axe)
    foreach( Mesh * entity, getListEntityInScene() )
    {
        //m_lights.first().setPosition( entity->getPosition() - 1000*3. * getCamera()->getFrontDir());
        entity->render( getCamera(), m_lights );
    }

/// --- TODO - ajouter les affichages dédiés à ce TP

    /// --- TODO - Dessin des targets
    drawTargets();


    /// --- TODO - Dessin de l'avatar de la main
    drawHands();



/// -- Ne pas modifier
    if ( fbo )  fbo->release();


}




// Version Anaglyphe et stereo
void Viewer::drawStereo()
{
/// --- TODO - reprendre la version AS2MViewer et l'appliquer si besoin
    TrackingViewer::drawStereo();
}



// rendu monoscopic
void Viewer::drawMono()
{
 /// --- TODO - reprendre la version AS2MViewer et l'appliquer si besoin
   TrackingViewer::drawMono();
}


void Viewer::changeInteractionMode( InteractionMode m)
{
    m_interactionMode = m;
    // mettre à jour l'affichage OpenGL
    this->update();
}


void  Viewer::keyPressEvent     (QKeyEvent * event)
{
    switch( event->key() )
    {

    /// TODO - commande pour influencer l'angle de rotation de l'animation de la spirale
    /// ...
        case Qt::Key_Colon :
        {
            m_coefAngleSpirale+=0.1;
        } break;
        case Qt::Key_Exclam :
        {
            m_coefAngleSpirale-=0.1;

        }break;



    default: TrackingViewer::keyPressEvent(event);
    }

    m_renderingMode = static_cast<RenderingMode>( getCamera()->getRenderingMode() );
    qDebug() << " key : " <<  QKeySequence(event->key()).toString();

   // update();

}
