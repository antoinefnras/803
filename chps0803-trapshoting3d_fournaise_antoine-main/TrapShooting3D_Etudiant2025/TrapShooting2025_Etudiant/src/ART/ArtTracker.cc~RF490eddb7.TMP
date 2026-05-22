#include "ART/ArtTracker.h"
#include "../SDK/DTrack/DTrackDataTypes.h"
#include <QMatrix4x4>

QVector3D toVector3D( double * v )
{
    return QVector3D( static_cast<float>(v[0]),
                      static_cast<float>(v[1]),
                      static_cast<float>(v[2]) );
}
QVector3D toVector3D( float * v )
{
    return QVector3D( v[0],
                      v[1],
                      v[2] );
}

// rot is column-wise
// QMatrix3x3 is row-wise
QQuaternion toQQuaternion( const float * rot )
{
    QQuaternion q;

    float matrix[3][3];
    int k,m,n;

    k=m=n=0;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++];
    n=0;m++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++];
    n=0;m++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++];
    n=0;m++;

    QMatrix3x3 qtM;
    qtM(0,0) = rot[ 0];    qtM(0,1) = rot[ 3];    qtM(0,2) = rot[ 6];
    qtM(1,0) = rot[ 1];    qtM(1,1) = rot[ 4];    qtM(1,2) = rot[ 7];
    qtM(2,0) = rot[ 2];    qtM(2,1) = rot[ 5];    qtM(2,2) = rot[ 8];

//    qtM(0,0) = rot[ 0];    qtM(0,1) = rot[ 1];    qtM(0,2) = rot[ 2];
//    qtM(1,0) = rot[ 3];    qtM(1,1) = rot[ 4];    qtM(1,2) = rot[ 5];
//    qtM(2,0) = rot[ 6];    qtM(2,1) = rot[ 7];    qtM(2,2) = rot[ 8];

    q = QQuaternion::fromRotationMatrix( qtM );
    q.normalize();

    return q;
}

QQuaternion toQQuaternion( const double * rot )
{
    QQuaternion q;

    float matrix[3][3];
    int k,m,n;

    k=m=n=0;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++];
    n=0;m++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++];
    n=0;m++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++]; n++;
    matrix[m][n] = rot[k++];
    n=0;m++;

    QMatrix3x3 qtM;
    qtM(0,0) = rot[ 0];    qtM(0,1) = rot[ 3];    qtM(0,2) = rot[ 6];
    qtM(1,0) = rot[ 1];    qtM(1,1) = rot[ 4];    qtM(1,2) = rot[ 7];
    qtM(2,0) = rot[ 2];    qtM(2,1) = rot[ 5];    qtM(2,2) = rot[ 8];

//    qtM(0,0) = rot[ 0];    qtM(0,1) = rot[ 1];    qtM(0,2) = rot[ 2];
//    qtM(1,0) = rot[ 3];    qtM(1,1) = rot[ 4];    qtM(1,2) = rot[ 5];
//    qtM(2,0) = rot[ 6];    qtM(2,1) = rot[ 7];    qtM(2,2) = rot[ 8];

    q = QQuaternion::fromRotationMatrix( qtM );
    q.normalize();

    return q;
}




int  ArtTracker::idBody     = 0;        // id de la cible de tête dans la salle
int  ArtTracker::idFlystick = 0;        // id du flystick dans la salle

ArtTracker::ArtTracker(QObject *parent, const std::string& serverHost, ushort serverPort, ushort port)
    : Tracker(parent),

    /// --- TODO : Implémenter le constructeur
    /// Réaliser le bind, positionner la lecture en continue.
    /// Connecter le signal de fin au slot readData
    m_dtrack(nullptr),
    m_isBound(false)
{
    m_serverHost = serverHost;
    m_serverPort = serverPort;
    m_dataPort   = port;

    // Bind au tracker ART
    m_isBound = dobind(serverHost, serverPort, port);

    if (!m_isBound)
    {
        m_log = "ArtTracker: bind failed";
        return;
    }

    connect(&m_timer, &QTimer::timeout, this, &ArtTracker::readData);
    m_timer.start(10);
}


ArtTracker::~ArtTracker()
{
    /// TODO - libération mémoire
    if (m_timer.isActive())
        m_timer.stop();

    delete m_dtrack;
    m_dtrack = nullptr;
}

bool ArtTracker::dobind(const std::string &serverHost, ushort serverPort, ushort port)
{
    /// TODO - initialisation de dTrack (cf SDK de DTrackSDK
    ///        Retourne vrai si l'initialisation s'est bien passée, faux sinon
    if (m_dtrack)
    {
        delete m_dtrack;
        m_dtrack = nullptr;
    }

    m_dtrack = new DTrackSDK(serverHost, serverPort);

    if (!m_dtrack)
        return false;

    // Initialisation UDP
    if (!m_dtrack->isLocalDataPortValid())
    {
        m_log = "DTrack init failed";
        return false;
    }

    m_dataPort = port;

    return true;
}


void ArtTracker::changePort(ushort port)
{
    /// TODO - Changement du port du tracker
    ///        Pendant le changement, la lecture des données doit être interrompue.
    /// ...
    m_timer.stop();

    m_dataPort = port;
    m_isBound = dobind(m_serverHost, m_serverPort, m_dataPort);

    if (m_isBound)
        m_timer.start(10);
}

QString ArtTracker::decodeDTrackError( DTrackSDK  * dTrack )
{
   QString msg;

   if ( dTrack->getLastDataError() == DTrackSDK::ERR_TIMEOUT  )
   {
       msg = "--- timeout while waiting for udp data\n";
   }
   else if ( dTrack->getLastDataError() == DTrackSDK::ERR_NET )
   {
       msg = "--- error while receiving udp data\n";
   }
   else if ( dTrack->getLastDataError() == DTrackSDK::ERR_PARSE )
   {
       msg = "--- error while parsing udp data\n";
   }

   return msg;
}



void  ArtTracker::readData()
{
    /// Reinit du msg
    m_log = "";

    /// --- TOTO : Recupération des données, stocké le résultat dans res
    bool res = false;

    if (m_dtrack)
        res = m_dtrack->receive();

    // Si les données sont cohérentes, alors le traitement est réalisé
    if (!res)
    {
       ///  --- TODO : Gestion des erreurs.
       ///  Le message d'erreur sera préfixé pour la mention "ArtTracker::readData  : "
       QString err = decodeDTrackError(m_dtrack);

       m_log = "ArtTracker::readData : " + err;
       return;

    }
    else
    {

        /// TODO - standard body : camera - position de l'utilisateur
        const DTrackSDK_Datatypes::DTrack_Body_Type_d* body = m_dtrack->getBody(idBody);
        if (body && body->quality >= 0) {

            m_head.position = toVector3D(const_cast<double*>(body->loc));
            m_head.orientation = toQQuaternion(body->rot);
        }
        else
        {
            m_log += "ArtTracker::readData : Head body not valid\n";
        }

        /// TODO - A.R.T. Flystick : main virtuelle
        ///        Même si l'utilisateur n'interagit pas, le déplacement de l'avatar de la main doit être visible
        ///        L'interaction est demandée par l'intermédiaire des boutons du flystick
    }

}

