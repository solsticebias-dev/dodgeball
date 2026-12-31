# Décisions

## Décision 1 (S1) : mode à deux joueurs
- Problème : comment les deux joueurs jouent-ils ensemble ?
- Option A : deux machines en réseau local.
- Option B : deux joueurs sur une même machine.
- Choix : option A, réseau local.
- Raison : le sujet demande que chacun joue sur sa machine et que l'hôte tranche les conflits (ballon rattrapé d'un côté, joueur touché de l'autre). Repli sur l'option B si le réseau n'est pas disponible dans le kit ou bloque trop ; la raison sera alors écrite ici.

## Décision 2 (S2) : comment stocker les acteurs de la logique
- Problème : comment représenter joueurs, coéquipiers et ballon dans regles/ ?
- Option A : tableau fixe de 16 acteurs, sans allocation.
- Option B : conteneur du moteur (NkVector) pour un nombre variable d'acteurs.
- Choix : option A pour S2.
- Raison : la logique doit rester séparée de l'écran, du son et du réseau, et se rejouer à l'identique. Un tableau fixe est simple à tester et ne peut pas fuir en mémoire. On passera à NkVector si le nombre d'acteurs devient variable (plus de coéquipiers).

## Décision 3 (S4) : sauvegarde en mémoire d'abord
- Problème : par où commencer la sauvegarde et la reprise après fermeture brutale ?
- Option A : écrire directement un fichier avec les fonctions du moteur.
- Option B : écrire et relire d'abord dans un tampon en mémoire, avec numéro de version, puis brancher le fichier.
- Choix : option B.
- Raison : la logique reste séparée de l'écran, du son et du réseau, et se teste en console sans disque. Le format et la version sont ainsi prouvés par un test avant de toucher aux fichiers. Pour la fermeture brutale, on écrira ensuite dans un fichier temporaire puis on le renommera, pour qu'une coupure ne laisse jamais un fichier à moitié écrit.

## Décision 4 (S5) : deux joueurs sur la même machine
- Problème : comment jouer à deux pour les essais de la semaine 5 ?
- Option A : deux machines en réseau local avec le module réseau du moteur.
- Option B : deux joueurs sur une même machine, chacun avec ses touches.
- Choix : option B pour la version livrée en S5.
- Raison : une fenêtre jouable n'existe pas encore et le réseau demande en plus la synchronisation de l'hôte, la gestion des messages perdus et la mesure de latence. Avec la logique déjà séparée de l'écran, le passage au réseau reste possible plus tard sans réécrire les règles. Les essais avec des personnes hors de la classe se font ainsi sur un seul ordinateur.
