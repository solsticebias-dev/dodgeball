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
