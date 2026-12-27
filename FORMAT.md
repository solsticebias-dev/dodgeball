# Format de la sauvegarde

Version actuelle : 1. Taille : 88 octets (8 d'en-tête + 5 par acteur, 16 acteurs).

| Octets | Contenu |
|---|---|
| 0 | numéro de version |
| 1 | camp qui a le ballon (0 = A, 1 = B) |
| 2 à 3 | score de A, score de B |
| 4 à 7 | temps de la partie (pas de temps fixes), entier sur 4 octets, petit-boutiste |
| 8 + 5 × i | acteur i : actif (0/1), genre (0 joueur, 1 coéquipier, 2 ballon), camp, état (0 libre, 1 prison, 2 en vol), cible + 1 |

Ce que la sauvegarde conserve : tous les acteurs, la prison, le ballon en vol, le score, le temps, le camp qui a le ballon.
Ce qu'elle ne conserve pas : les réglages (volume) et les meilleurs scores, qui viendront dans un second fichier.

Lecture : une version inconnue, un fichier tronqué ou une valeur hors limites sont refusés, et la partie en cours reste intacte (test dans tests/test_sauvegarde.cpp).
Pour une future version 2, la lecture devra reconnaître le numéro 1 et le convertir.
