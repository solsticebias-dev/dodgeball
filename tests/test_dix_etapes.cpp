#include "../regles/Regles.h"

using namespace recre;

int TestSauvegarde();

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
    return p.Possesseur() == q.Possesseur() && p.Temps() == q.Temps()
        && p.Score(Camp::A) == q.Score(Camp::A) && p.Score(Camp::B) == q.Score(Camp::B);
}

// Scenario de 10 etapes (docs/SCENARIO_TEST.md).
static void Scenario(Partie& p, bool verifier)
{
    bool ok;

    ok = p.Lancer(Camp::A, 3);
    if (verifier) { Verifie(ok); Verifie(p.BallonEnVol()); }

    p.Pas(false);
    if (verifier) { Verifie(p.Get(3).etat == Etat::EnPrison); Verifie(p.NbLibres(Camp::B) == 2); Verifie(p.Possesseur() == Camp::B); Verifie(!p.BallonEnVol()); }

    ok = p.Lancer(Camp::B, 0);
    if (verifier) Verifie(ok);

    p.Pas(true);
    if (verifier) { Verifie(p.Get(0).etat == Etat::Libre); Verifie(p.NbLibres(Camp::A) == 3); Verifie(p.Possesseur() == Camp::A); }

    ok = p.Lancer(Camp::A, 4);
    if (verifier) Verifie(ok);

    p.Pas(false);
    if (verifier) { Verifie(p.NbLibres(Camp::B) == 1); Verifie(p.Possesseur() == Camp::B); }

    ok = p.Lancer(Camp::B, 1);
    if (verifier) Verifie(ok);

    p.Pas(true);
    if (verifier) { Verifie(p.NbLibres(Camp::A) == 3); Verifie(p.Possesseur() == Camp::A); }

    ok = p.Lancer(Camp::A, 5);
    if (verifier) Verifie(ok);

    p.Pas(false);
    if (verifier)
    {
        Verifie(p.NbLibres(Camp::B) == 0);
        Verifie(p.EstTerminee());
        Verifie(p.Vainqueur() == Camp::A);
        Verifie(p.NbActeursActifs() == 6);
        Verifie(p.Score(Camp::A) == 3);   // trois touches
        Verifie(p.Score(Camp::B) == 0);
    }
}

// Test de la regle 4 : une touche met la cible en prison et augmente le score du lanceur.
static void TestToucheScore()
{
    Partie p;
    Verifie(p.Score(Camp::A) == 0);
    Verifie(p.Lancer(Camp::A, 3));
    p.Pas(false);
    Verifie(p.Get(3).etat == Etat::EnPrison);
    Verifie(p.Score(Camp::A) == 1);
    Verifie(p.Score(Camp::B) == 0);
}

// Test de la regle 2 : un rattrapage ne change ni la prison ni le score.
static void TestRattrapageSansEffet()
{
    Partie p;
    Verifie(p.Lancer(Camp::A, 3));
    p.Pas(true);
    Verifie(p.Get(3).etat == Etat::Libre);
    Verifie(p.Score(Camp::A) == 0);
}

// Test de la regle 3 : une touche libere un prisonnier du camp du lanceur.
static void TestLiberation()
{
    Partie p;
    // A touche B0 : B0 en prison.
    Verifie(p.Lancer(Camp::A, 3));
    p.Pas(false);
    // B touche A0 : A0 en prison, et B0 est libere.
    Verifie(p.Lancer(Camp::B, 0));
    p.Pas(false);
    Verifie(p.Get(0).etat == Etat::EnPrison);
    Verifie(p.Get(3).etat == Etat::Libre);
    Verifie(p.Score(Camp::B) == 1);
}

// Test de la regle 6 : un prisonnier ne peut pas etre vise.
static void TestPrisonnierNonVisable()
{
    Partie p;
    Verifie(p.Lancer(Camp::A, 3));
    p.Pas(false);                      // B0 en prison, le ballon passe a B
    Verifie(p.Lancer(Camp::B, 0));
    p.Pas(true);                       // A0 rattrape, le ballon revient a A
    Verifie(!p.Lancer(Camp::A, 3));    // B0 est en prison : cible refusee
}

int main()
{
    Partie p;
    Verifie(p.NbLibres(Camp::A) == 3);
    Verifie(p.NbLibres(Camp::B) == 3);
    Verifie(p.Possesseur() == Camp::A);

    Scenario(p, true);

    Partie q;
    Scenario(q, false);
    Verifie(MemeEtat(p, q));

    Partie r;
    Verifie(!r.Lancer(Camp::B, 0));
    Verifie(!r.Lancer(Camp::A, 1));

    TestToucheScore();
    TestRattrapageSansEffet();
    TestLiberation();
    TestPrisonnierNonVisable();

    Verifie(TestSauvegarde() == 0);
    return gPremierEchec;
}
