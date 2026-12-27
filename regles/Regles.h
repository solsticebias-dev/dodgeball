#pragma once

// Logique du jeu : aucune fenetre, aucun son, aucun reseau.
// Pas de bibliotheque standard : tableaux fixes uniquement.

namespace recre
{
    constexpr int NB_MAX_ACTEURS = 16;

    // Sauvegarde : 8 octets d'en-tete + 5 octets par acteur (voir FORMAT.md).
    constexpr int VERSION_SAUVEGARDE = 1;
    constexpr int TAILLE_SAUVEGARDE  = 8 + NB_MAX_ACTEURS * 5;

    enum class Camp : int { A = 0, B = 1 };
    enum class Genre : int { Joueur = 0, Coequipier = 1, Ballon = 2 };
    enum class Etat : int { Libre = 0, EnPrison = 1, EnVol = 2 };

    // Famille d'objets : Joueur, Coequipier, Ballon.
    struct Acteur
    {
        bool  actif = false;
        Genre genre = Genre::Joueur;
        Camp  camp  = Camp::A;
        Etat  etat  = Etat::Libre;
        int   cible = -1;   // pour le ballon : indice de l'acteur vise
    };

    class Partie
    {
    public:
        Partie();

        // Cree un ballon en vol vers 'cible'. Refuse si le lancer est interdit.
        bool Lancer(Camp lanceur, int cible);

        // Fait avancer la partie d'un pas de temps fixe.
        // 'cibleRattrape' : la cible rattrape-t-elle le ballon au bon moment ?
        void Pas(bool cibleRattrape);

        // Ecrit l'etat dans 'tampon'. Retourne le nombre d'octets ecrits,
        // ou 0 si 'capacite' est trop petite.
        int  Sauvegarder(unsigned char* tampon, int capacite) const;

        // Relit un etat. Retourne false (et ne change rien) si la version est
        // inconnue, si les donnees sont tronquees ou invalides.
        bool Charger(const unsigned char* tampon, int taille);

        int   NbLibres(Camp c) const;
        bool  EstTerminee() const;
        Camp  Vainqueur() const;
        Camp  Possesseur() const { return mPossesseur; }
        bool  BallonEnVol() const;
        int   NbActeursActifs() const;
        int   Temps() const { return mTemps; }
        int   Score(Camp c) const { return mScore[(int)c]; }
        const Acteur& Get(int i) const { return mActeurs[i]; }

    private:
        int  Creer(Genre genre, Camp camp);
        void Detruire(int i);
        void Toucher(Camp lanceur, Acteur& cible);

        Acteur mActeurs[NB_MAX_ACTEURS];
        Camp   mPossesseur;
        int    mTemps;
        int    mScore[2];
    };
}
