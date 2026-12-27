#pragma once

// Reglages sonores et meilleurs scores de Dodgeball (aucune dependance au moteur).
// Format du fichier : voir FORMAT.md (section reglages).


namespace recre
{
    namespace son
    {
        constexpr int VERSION_REGLAGES = 1;
        constexpr int NB_MEILLEURS     = 5;
        // 4 octets d'en-tete + 2 octets par meilleur score.
        constexpr int TAILLE_REGLAGES  = 4 + NB_MEILLEURS * 2;

        class Reglages
        {
        public:
            Reglages() : mVolume(80), mMuet(false), mNb(0)
            {
                for (int i = 0; i < NB_MEILLEURS; ++i) mMeilleurs[i] = 0;
            }


            int  Volume() const { return mVolume; }
            bool Muet() const   { return mMuet; }
            int  VolumeEffectif() const { return mMuet ? 0 : mVolume; }

            void DefinirVolume(int v)
            {
                if (v < 0) v = 0;
                if (v > 100) v = 100;
                mVolume = v;
            }

            void DefinirMuet(bool muet) { mMuet = muet; }

            int NbMeilleurs() const { return mNb; }
            int Meilleur(int i) const { return (i >= 0 && i < mNb) ? mMeilleurs[i] : 0; }


            // Insere le score dans la liste triee (du plus grand au plus petit).
            void AjouterScore(int score)
            {
                if (score <= 0) return;
                if (score > 65535) score = 65535;

                int pos = 0;
                while (pos < mNb && mMeilleurs[pos] >= score) ++pos;
                if (pos >= NB_MEILLEURS) return;   // trop petit pour entrer

                int fin = (mNb < NB_MEILLEURS) ? mNb : NB_MEILLEURS - 1;
                for (int i = fin; i > pos; --i) mMeilleurs[i] = mMeilleurs[i - 1];
                mMeilleurs[pos] = score;
                if (mNb < NB_MEILLEURS) ++mNb;

            }

            // Retourne le nombre d'octets ecrits, ou 0 si la capacite est trop petite.
            int Sauvegarder(unsigned char* t, int capacite) const
            {
                if (t == nullptr || capacite < TAILLE_REGLAGES) return 0;
                t[0] = (unsigned char)VERSION_REGLAGES;
                t[1] = (unsigned char)mVolume;
                t[2] = mMuet ? 1 : 0;
                t[3] = (unsigned char)mNb;
                for (int i = 0; i < NB_MEILLEURS; ++i)
                {
                    t[4 + i * 2]     = (unsigned char)(mMeilleurs[i] & 0xFF);
                    t[4 + i * 2 + 1] = (unsigned char)((mMeilleurs[i] >> 8) & 0xFF);

                }
                return TAILLE_REGLAGES;
            }

            // Retourne false (sans rien changer) si la version est inconnue,
            // si les donnees sont tronquees ou hors limites.
            bool Charger(const unsigned char* t, int taille)
            {
                if (t == nullptr || taille < TAILLE_REGLAGES) return false;
                if (t[0] != VERSION_REGLAGES) return false;
                if (t[1] > 100 || t[2] > 1 || t[3] > NB_MEILLEURS) return false;

                int tmp[NB_MEILLEURS];
                for (int i = 0; i < NB_MEILLEURS; ++i)

                    tmp[i] = (int)t[4 + i * 2] | ((int)t[4 + i * 2 + 1] << 8);

                mVolume = t[1];
                mMuet   = (t[2] == 1);
                mNb     = t[3];
                for (int i = 0; i < NB_MEILLEURS; ++i) mMeilleurs[i] = tmp[i];
                return true;
            }

        private:
            int  mVolume;
            bool mMuet;
            int  mNb;
            int  mMeilleurs[NB_MEILLEURS];
        };
    }
}
