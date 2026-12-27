#include "Regles.h"

namespace recre
{
    Partie::Partie() : mPossesseur(Camp::A), mTemps(0)
    {
        mScore[0] = 0;
        mScore[1] = 0;

        // Camp A : indices 0 a 2. Camp B : indices 3 a 5.
        Creer(Genre::Joueur, Camp::A);
        Creer(Genre::Coequipier, Camp::A);
        Creer(Genre::Coequipier, Camp::A);
        Creer(Genre::Joueur, Camp::B);
        Creer(Genre::Coequipier, Camp::B);
        Creer(Genre::Coequipier, Camp::B);
    }

    int Partie::Creer(Genre genre, Camp camp)
    {
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
        {
            if (!mActeurs[i].actif)
            {
                mActeurs[i].actif = true;
                mActeurs[i].genre = genre;
                mActeurs[i].camp  = camp;
                mActeurs[i].etat  = Etat::Libre;
                mActeurs[i].cible = -1;
                return i;
            }
        }
        return -1;
    }

    void Partie::Detruire(int i)
    {
        mActeurs[i] = Acteur();
    }

    int Partie::NbLibres(Camp c) const
    {
        int n = 0;
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
        {
            const Acteur& a = mActeurs[i];
            if (a.actif && a.genre != Genre::Ballon && a.camp == c && a.etat == Etat::Libre)
                ++n;
        }
        return n;
    }

    bool Partie::BallonEnVol() const
    {
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
            if (mActeurs[i].actif && mActeurs[i].genre == Genre::Ballon)
                return true;
        return false;
    }

    int Partie::NbActeursActifs() const
    {
        int n = 0;
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
            if (mActeurs[i].actif) ++n;
        return n;
    }

    bool Partie::EstTerminee() const
    {
        return NbLibres(Camp::A) == 0 || NbLibres(Camp::B) == 0;
    }

    Camp Partie::Vainqueur() const
    {
        return NbLibres(Camp::B) == 0 ? Camp::A : Camp::B;
    }

    bool Partie::Lancer(Camp lanceur, int cible)
    {
        if (EstTerminee() || BallonEnVol()) return false;
        if (lanceur != mPossesseur) return false;
        if (cible < 0 || cible >= NB_MAX_ACTEURS) return false;

        const Acteur& c = mActeurs[cible];
        if (!c.actif || c.genre == Genre::Ballon) return false;
        if (c.camp == lanceur || c.etat != Etat::Libre) return false;
        if (NbLibres(lanceur) == 0) return false;

        int b = Creer(Genre::Ballon, lanceur);
        if (b < 0) return false;
        mActeurs[b].etat  = Etat::EnVol;
        mActeurs[b].cible = cible;
        return true;
    }

    // Une touche : la cible part en prison, le lanceur marque un point,
    // et un prisonnier du camp du lanceur est libere.
    void Partie::Toucher(Camp lanceur, Acteur& cible)
    {
        cible.etat = Etat::EnPrison;
        ++mScore[(int)lanceur];

        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
        {
            Acteur& a = mActeurs[i];
            if (a.actif && a.genre != Genre::Ballon
                && a.camp == lanceur && a.etat == Etat::EnPrison)
            {
                a.etat = Etat::Libre;
                break;
            }
        }
    }

    void Partie::Pas(bool cibleRattrape)
    {
        ++mTemps;
        for (int i = 0; i < NB_MAX_ACTEURS; ++i)
        {
            if (mActeurs[i].actif && mActeurs[i].genre == Genre::Ballon)
            {
                const Camp lanceur = mActeurs[i].camp;
                Acteur& cible = mActeurs[mActeurs[i].cible];
                const Camp campCible = cible.camp;
                if (!cibleRattrape)
                    Toucher(lanceur, cible);
                mPossesseur = campCible;    // le camp vise recupere le ballon
                Detruire(i);                // le ballon disparait
                return;
            }
        }
    }
}
