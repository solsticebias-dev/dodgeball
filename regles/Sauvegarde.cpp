#include "Regles.h"

namespace recre
{
    int Partie::Sauvegarder(unsigned char* t, int capacite) const
    {
        if (t == nullptr || capacite < TAILLE_SAUVEGARDE) return 0;

        t[0] = (unsigned char)VERSION_SAUVEGARDE;
        t[1] = (unsigned char)(int)mPossesseur;
        t[2] = (unsigned char)mScore[0];
        t[3] = (unsigned char)mScore[1];
        t[4] = (unsigned char)(mTemps & 0xFF);
        t[5] = (unsigned char)((mTemps >> 8) & 0xFF);
        t[6] = (unsigned char)((mTemps >> 16) & 0xFF);
        t[7] = (unsigned char)((mTemps >> 24) & 0xFF);

        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
        {
            const Acteur& a = mActeurs[i];
            const int base = 8 + i * 5;
            t[base]     = a.actif ? 1 : 0;
            t[base + 1] = (unsigned char)(int)a.genre;
            t[base + 2] = (unsigned char)(int)a.camp;
            t[base + 3] = (unsigned char)(int)a.etat;
            t[base + 4] = (unsigned char)(a.cible + 1);   // -1 devient 0
        }
        return TAILLE_SAUVEGARDE;
    }

    bool Partie::Charger(const unsigned char* t, int taille)
    {
        if (t == nullptr || taille < TAILLE_SAUVEGARDE) return false;
        if (t[0] != VERSION_SAUVEGARDE) return false;
        if (t[1] > 1) return false;

        // On lit d'abord dans un tableau temporaire : si une donnee est
        // invalide, la partie en cours reste intacte.
        Acteur tmp[NB_MAX_ACTEURS];
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
        {
            const int base = 8 + i * 5;
            if (t[base] > 1 || t[base + 1] > 2 || t[base + 2] > 1
                || t[base + 3] > 2 || t[base + 4] > NB_MAX_ACTEURS)
                return false;

            tmp[i].actif = (t[base] == 1);
            tmp[i].genre = (Genre)t[base + 1];
            tmp[i].camp  = (Camp)t[base + 2];
            tmp[i].etat  = (Etat)t[base + 3];
            tmp[i].cible = (int)t[base + 4] - 1;
        }

        mPossesseur = (Camp)t[1];
        mScore[0]   = t[2];
        mScore[1]   = t[3];
        mTemps      = (int)t[4] | ((int)t[5] << 8) | ((int)t[6] << 16) | ((int)t[7] << 24);
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
            mActeurs[i] = tmp[i];
        return true;
    }
}
