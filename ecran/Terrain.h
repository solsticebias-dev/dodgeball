#pragma once

// Geometrie du terrain de Dodgeball (aucune dependance au moteur).
// Disposition de gauche a droite, pour une fenetre de 1280 x 720 :
//   [ prison des B | camp A | ligne | camp B | prison des A ]
// Un joueur touche va en prison "derriere le camp adverse" : les prisonniers
// du camp B sont a gauche (derriere le camp A) et ceux du camp A a droite.

#include "../regles/Regles.h"

namespace recre
{

    namespace ecran
    {
        struct Point { float x; float y; };
        struct Zone  { float x; float y; float largeur; float hauteur; };

        constexpr float LARGEUR_FENETRE = 1280.0f;
        constexpr float HAUTEUR_FENETRE = 720.0f;
        constexpr float LARGEUR_PRISON  = 140.0f;
        constexpr float TAILLE_ACTEUR   = 48.0f;

        // Abscisse de la ligne qui separe les deux camps.
        inline float XLigne()
        {
            return LARGEUR_FENETRE / 2.0f;
        }


        // Zone du camp : le camp A est a gauche de la ligne, le camp B a droite.
        inline Zone ZoneCamp(Camp camp)
        {
            const float milieu = XLigne();
            if (camp == Camp::A)
                return Zone{ LARGEUR_PRISON, 0.0f, milieu - LARGEUR_PRISON, HAUTEUR_FENETRE };
            return Zone{ milieu, 0.0f, milieu - LARGEUR_PRISON, HAUTEUR_FENETRE };
        }

        // Zone de la prison ou vont les joueurs du camp 'prisonnier'.
        inline Zone ZonePrison(Camp prisonnier)
        {
            if (prisonnier == Camp::B)
                return Zone{ 0.0f, 0.0f, 
LARGEUR_PRISON, HAUTEUR_FENETRE };
            return Zone{ LARGEUR_FENETRE - LARGEUR_PRISON, 0.0f, LARGEUR_PRISON, HAUTEUR_FENETRE };
        }

        // Position (coin haut gauche) de l'acteur d'indice 'index' dans la logique.
        // Les acteurs 0 a 2 sont du camp A, 3 a 5 du camp B : trois places par camp.
        inline Point PositionActeur(const Acteur& acteur, int index)
        {
            if (acteur.genre == Genre::Ballon)
                return Point{ XLigne() - TAILLE_ACTEUR / 2.0f,
                              HAUTEUR_FENETRE / 2.0f - TAILLE_ACTEUR / 2.0f };

            const int place = index % 3;
            const Zone zone = (acteur.etat == 

Etat::EnPrison)
                ? ZonePrison(acteur.camp)
                : ZoneCamp(acteur.camp);

            const float x = zone.x + zone.largeur / 2.0f - TAILLE_ACTEUR / 2.0f;
            const float y = zone.hauteur * (float)(place + 1) / 4.0f - TAILLE_ACTEUR / 2.0f;
            return Point{ x, y };
        }
    }
}
