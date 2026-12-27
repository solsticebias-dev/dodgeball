#include "../regles/Regles.h"

using namespace recre;

static bool Egales(const Partie& p, const Partie& q)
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

// Retourne 0 si tout passe, sinon le numero de la premiere verification qui echoue.
int TestSauvegarde()
{
    int n = 0;
    int echec = 0;
    auto verifie = [&](bool ok) { ++n; if (!ok && echec == 0) echec = n; };

    // Partie en cours, avec un ballon en vol au moment de la sauvegarde.
    Partie p;
    p.Lancer(Camp::A, 3);
    p.Pas(false);
    p.Lancer(Camp::B, 0);

    unsigned char tampon[TAILLE_SAUVEGARDE];
    verifie(p.Sauvegarder(tampon, TAILLE_SAUVEGARDE) == TAILLE_SAUVEGARDE);
    verifie(tampon[0] == VERSION_SAUVEGARDE);

    // Relue a l'identique.
    Partie q;
    verifie(q.Charger(tampon, TAILLE_SAUVEGARDE));
    verifie(Egales(p, q));

    // La partie reprise continue comme l'originale.
    p.Pas(true);
    q.Pas(true);
    verifie(Egales(p, q));

    // Tampon trop petit : rien n'est ecrit.
    unsigned char petit[10];
    verifie(p.Sauvegarder(petit, 10) == 0);

    // Version inconnue : refusee, la partie reste intacte.
    unsigned char faux[TAILLE_SAUVEGARDE];
    for (int i = 0; i < TAILLE_SAUVEGARDE; ++i) faux[i] = tampon[i];
    faux[0] = 99;
    Partie r;
    verifie(!r.Charger(faux, TAILLE_SAUVEGARDE));
    verifie(r.Score(Camp::A) == 0 && r.NbLibres(Camp::A) == 3);

    // Fichier tronque : refuse.
    verifie(!r.Charger(tampon, TAILLE_SAUVEGARDE - 1));

    return echec;
}
