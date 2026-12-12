#include "../regles/Regles.h"

using namespace recre;

// Resultat : le programme retourne 0 si tout passe,
// sinon le numero (1, 2, 3...) de la premiere verification qui echoue.
static int gNumero = 0;
static int gPremierEchec = 0;

static void Verifie(bool ok)
{
    ++gNumero;
    if (!ok && gPremierEchec == 0) gPremierEchec = gNumero;
}

static bool MemeEtat(const Partie& p, const Partie& q)
{
    for (int i = 0; i < NB_MAX_ACTEURS; ++i)
    {
        const Acteur& a = p.Get(i);
        const Acteur& b = q.Get(i);
        if (a.actif != b.actif || a.genre != b.genre || a.camp != b.camp
            || a.etat != b.etat || a.cible != b.cible)
            return false;
    }
    return p.Possesseur() == q.Possesseur() && p.Temps() == q.Temps();
}

// Rejoue le scenario de 10 etapes sur une partie.
static void Scenario(Partie& p, bool verifier)
{
    // Camp A : acteurs 0,1,2. Camp B : acteurs 3,4,5. Le camp A a le ballon.
    bool ok;

    ok = p.Lancer(Camp::A, 3);                        // 1. A lance sur B0
    if (verifier) { Verifie(ok); Verifie(p.BallonEnVol()); }

    p.Pas(false);                                      // 2. B0 touche : prison
    if (verifier) { Verifie(p.Get(3).etat == Etat::EnPrison); Verifie(p.NbLibres(Camp::B) == 2); Verifie(p.Possesseur() == Camp::B); Verifie(!p.BallonEnVol()); }

    ok = p.Lancer(Camp::B, 0);                        // 3. B lance sur A0
    if (verifier) Verifie(ok);

    p.Pas(true);                                       // 4. A0 rattrape : pas touche
    if (verifier) { Verifie(p.Get(0).etat == Etat::Libre); Verifie(p.NbLibres(Camp::A) == 3); Verifie(p.Possesseur() == Camp::A); }

    ok = p.Lancer(Camp::A, 4);                        // 5. A lance sur B1
    if (verifier) Verifie(ok);

    p.Pas(false);                                      // 6. B1 touche : prison
    if (verifier) { Verifie(p.NbLibres(Camp::B) == 1); Verifie(p.Possesseur() == Camp::B); }

    ok = p.Lancer(Camp::B, 1);                        // 7. B lance sur A1
    if (verifier) Verifie(ok);

    p.Pas(true);                                       // 8. A1 rattrape
    if (verifier) { Verifie(p.NbLibres(Camp::A) == 3); Verifie(p.Possesseur() == Camp::A); }

    ok = p.Lancer(Camp::A, 5);                        // 9. A lance sur B2
    if (verifier) Verifie(ok);

    p.Pas(false);                                      // 10. B2 touche : camp B vide
    if (verifier)
    {
        Verifie(p.NbLibres(Camp::B) == 0);
        Verifie(p.EstTerminee());
        Verifie(p.Vainqueur() == Camp::A);
        Verifie(p.NbActeursActifs() == 6);             // aucun ballon oublie
    }
}

int main()
{
    Partie p;
    Verifie(p.NbLibres(Camp::A) == 3);
    Verifie(p.NbLibres(Camp::B) == 3);
    Verifie(p.Possesseur() == Camp::A);

    Scenario(p, true);

    // Meme scenario, meme entrees : meme etat final (rejouable a l'identique).
    Partie q;
    Scenario(q, false);
    Verifie(MemeEtat(p, q));

    // Un lancer interdit est refuse : B ne peut pas lancer, A a le ballon.
    Partie r;
    Verifie(!r.Lancer(Camp::B, 0));
    Verifie(!r.Lancer(Camp::A, 1));   // viser son propre camp est refuse

    return gPremierEchec;
}