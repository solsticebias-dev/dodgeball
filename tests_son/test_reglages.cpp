#include "../son/Reglages.h"

using namespace recre::son;

static int gNumero = 0;

static int gPremierEchec = 0;

static void Verifie(bool ok)
{
    ++gNumero;
    if (!ok && gPremierEchec == 0) gPremierEchec = gNumero;
}

int main()
{
    // Valeurs par defaut.
    Reglages r;
    Verifie(r.Volume() == 80);
    Verifie(!r.Muet());
    Verifie(r.VolumeEffectif() == 80);

    // La coupure du son annule le volume effectif sans perdre le volume.
    r.DefinirMuet(true);
    Verifie(r.VolumeEffectif() == 0);

    Verifie(r.Volume() == 80);
    r.DefinirMuet(false);

    // Le volume reste entre 0 et 100.
    r.DefinirVolume(150);
    Verifie(r.Volume() == 100);
    r.DefinirVolume(-5);
    Verifie(r.Volume() == 0);
    r.DefinirVolume(35);
    Verifie(r.Volume() == 35);

    // Meilleurs scores : tries du plus grand au plus petit, 5 au maximum.
    Verifie(r.NbMeilleurs() == 0);
    r.AjouterScore(12);
    r.AjouterScore(30);
    r.AjouterScore(7);
    Verifie(r.Meilleur(0) == 30);
    Verifie(r.Meilleur(1) == 12);
    Verifie(r.Meilleur(2) == 7);
    r.AjouterScore(20);

    r.AjouterScore(25);
    r.AjouterScore(1);       // 6e score trop petit : ignore
    Verifie(r.NbMeilleurs() == 5);
    Verifie(r.Meilleur(4) == 7);
    r.AjouterScore(0);       // un score nul n'est pas enregistre
    Verifie(r.NbMeilleurs() == 5);

    // Sauvegarde puis relecture a l'identique.
    unsigned char tampon[TAILLE_REGLAGES];
    Verifie(r.Sauvegarder(tampon, TAILLE_REGLAGES) == TAILLE_REGLAGES);
    Verifie(tampon[0] == VERSION_REGLAGES);
    Reglages s;
    Verifie(s.Charger(tampon, TAILLE_REGLAGES));

    Verifie(s.Volume() == 35);
    Verifie(s.NbMeilleurs() == 5);
    Verifie(s.Meilleur(0) == 30);
    Verifie(s.Meilleur(4) == 7);

    // Tampon trop petit : rien n'est ecrit.
    unsigned char petit[4];
    Verifie(r.Sauvegarder(petit, 4) == 0);

    // Version inconnue : refusee, les reglages restent intacts.
    unsigned char faux[TAILLE_REGLAGES];
    for (int i = 0; i < TAILLE_REGLAGES; ++i) faux[i] = tampon[i];
    faux[0] = 99;
    Reglages t;
    Verifie(!t.Charger(faux, TAILLE_REGLAGES));
    Verifie(t.Volume() == 80 && t.NbMeilleurs() == 0);

    // Fichier tronque : refuse.
    Verifie(!t.Charger(tampon, TAILLE_REGLAGES - 1));

    // Volume hors limites dans le fichier : refuse.
    for (int i = 0; i < TAILLE_REGLAGES; ++i) faux[i] = tampon[i];
    faux[1] = 200;
    Verifie(!t.Charger(faux, TAILLE_REGLAGES));

    return gPremierEchec;
}
