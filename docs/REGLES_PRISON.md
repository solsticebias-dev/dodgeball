# Règles de la prison (semaine 3)

Règles que la logique doit appliquer, avec leur test dans tests/.

1. Un joueur touché sans avoir rattrapé le ballon part en prison, derrière le camp adverse.
2. Un joueur qui rattrape le ballon au bon moment n'est pas touché et son camp récupère le ballon.
3. Quand un camp touche un adversaire, un de ses prisonniers est libéré (le premier de la liste).
4. Chaque touche réussie rapporte un point au camp qui lance.
5. Un camp dont tous les joueurs sont en prison a perdu.
6. Un prisonnier ne peut pas être visé par un lancer.
7. Le ballon disparaît après chaque lancer : aucun ballon ne doit rester en vie à la fin.

Tests prévus :
- une touche met la cible en prison et augmente le score du lanceur ;
- un rattrapage ne change ni la prison ni le score ;
- une touche libère un prisonnier du camp du lanceur ;
- deux parties rejouées avec les mêmes entrées finissent dans le même état.

Suite de la semaine : dessiner les six acteurs à partir de l'état réel dans une fenêtre NKCanvas.
