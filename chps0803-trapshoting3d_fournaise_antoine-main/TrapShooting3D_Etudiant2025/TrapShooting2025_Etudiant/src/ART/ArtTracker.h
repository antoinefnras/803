#ifndef ARTTRACKER_H
#define ARTTRACKER_H



#include "Tracking/Tracker.h"

#include "DTrack/DTrackSDK.hpp"
#include "DTrack/DTrackDataTypes.h"
#include <QObject>

class ArtTracker : public Tracker
{

private :
    static QString decodeDTrackError( DTrackSDK  * dtrack );		// décode l'erreur issu du système ART en message pour l'utilisateur


    /// TODO - Ajouter les attributs privés absents de cette ébauche de classe
    /// ...
    DTrackSDK* m_dtrack;
    bool m_isBound;
    QTimer m_timer;



public:
    static int  idBody;                      // id de la cible de tête dans la salle
    static int  idFlystick;                  // id du flystick dans la salle
    ushort         m_dataPort;
    ushort         m_serverPort;
    std::string    m_serverHost;

    ArtTracker ( QObject * parent, const std::string& serverHost, ushort serverPort, ushort port );
    ~ArtTracker() override;

    bool dobind    ( const std::string& serverHost = "192.168.95.31",
                     ushort serverPort=50110,
                     ushort port = 5000);               // Creation d'une instance de DTrack sur port

    void changePort( ushort port );               // Changement du port de connexion pour la lecture des packets UDP


public slots:
    void  readData() Q_DECL_OVERRIDE;


};

#endif // ARTTRACKER_H
