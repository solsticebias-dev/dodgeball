# Dodgeball : Camp contre Camp

## But
Jeu 2D de balle au prisonnier : deux camps séparés par une ligne. Deux joueurs en réseau local dirigent chacun un camp, avec des coéquipiers tenus par l'ordinateur.

## Règles
- Chaque camp lance le ballon sur les adversaires.
- Un joueur touché sans avoir rattrapé le ballon va en prison, derrière le camp adverse.
- Un joueur qui rattrape le ballon au bon moment n'est pas touché.
- En prison, on se libère en touchant un adversaire (règles de lancer propres à la prison).
- Le joueur donne des ordres simples aux coéquipiers : se replier, s'écarter, se resserrer.

## Victoire
Le camp adverse est entièrement en prison.

## Défaite
Tous les joueurs de mon camp sont en prison.

## Mode à deux
Réseau local : une machine héberge la partie, l'autre la rejoint par son adresse. Si le ballon est rattrapé chez l'un et le joueur touché chez l'autre, l'hôte tranche et les deux écrans montrent la même chose.

## Ce que le sujet ajoute
- Animations du lancer et du rattrapage : élan, saut, plongeon.
- Coéquipiers qui esquivent.
- Sons : choc du ballon, cris, un son par prisonnier et par libération.
- Prison avec ses propres règles de lancer et de libération.
