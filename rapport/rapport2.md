# Rapport maze Morgane Pina ID4 : rendu 2

## Usage de l'IA

- comprendre des notions
- m'aider à avec la boucle du parcours en profondeur
- m'aider à mettre en page ce rapport

J'ai relu, questionné et simplifié/modifié par moi même les bouts de code générés par IA. Je suis entièrement capable de les expliquer à la ligne près.

## Fichiers

- `maze.h` / `maze.cpp` : classe Maze. Lit le fichier .mz, garde la carte, l'affiche en ascii, dit si une case est libre ou si c'est la sortie.
- `agent.h` / `agent.cpp` : classe Agent. Position, exploration aléatoire, et parcours en profondeur avec les listes ouvert et fermé.
- `main.cpp` : lance 100 explorations aléatoires, puis un parcours en profondeur, et affiche les résultats des deux l'un sous l'autre.

## Choix d'implémentation

- **Tableau à une dimension** : la case (x, y) est à l'indice `y*dimX + x`, et dans l'autre sens `x = indice % dimX`, `y = indice / dimX`. Ouvert et fermé rangent les cases par cet indice.
- **ouvert et fermé** : deux tableaux `int[21*12]` avec chacun son compteur (`nbcaseouvert`, `nbcaseferme`). Ouvert contient les cases repérées pas encore traitées, fermé les cases déjà traitées. Au départ, ouvert contient l'entrée et fermé est vide.
- **Pile** : ouvert marche comme une pile, on retire toujours la dernière case ajoutée. C'est ce qui fait aller l'agent au bout d'un couloir avant de revenir à la dernière bifurcation.
- **Boucle** (`explorationProfondeur`) : tant que la sortie n'est pas trouvée, on retire la dernière case d'ouvert, on y pose l'agent, on teste si c'est la sortie ; sinon elle va dans fermé, et on ajoute à ouvert ses voisins libres qui ne sont ni dans ouvert ni dans fermé, dans l'ordre haut, bas, gauche, droite.
- **Pas d'optimisation**, comme demandé : `dansOuvert` et `dansFerme` parcourent toute la liste avec une boucle `for`, la sortie est testée quand la case est retirée d'ouvert, il n'y a ni récursion ni heuristique.
- **Déterministe** : pas de hasard, le parcours est toujours le même. Un seul lancement suffit.
- **Animation** : avec `animer = true`, le labyrinthe est redessiné à chaque case traitée. Dans un cul-de-sac, l'agent saute directement à la dernière case laissée dans ouvert.

## Indicateur et comparaison

```
PARCOURS ALEATOIRE (100 tests) :                     PARCOURS PROFONDEUR :
nb de pas          : moyenne 6932, max 44359, min 253  nb de cases dans ouvert : 3
nb cases diff. exp.: moyenne 104,  max 114,   min 51   nb de cases dans fermé  : 48
                                                       nb d'etats explores     : 51
```

La sortie, testée dès qu'elle est retirée d'ouvert, n'est comptée dans aucune des deux listes. Aucune case n'est comptée deux fois.

* [ ]  Les deux mesures ne se comptent pas de la même façon : pour l'aléatoire, ce sont les cases différentes visitées par l'agent ; pour le parcours en profondeur, ouvert + fermé compte aussi 3 cases repérées mais jamais visitées

## Bonus

- Toute la logique de l'agent est dans `agent.h` / `agent.cpp` (coordonnées, observation, tirage aléatoire, ouvert et fermé, choix de la prochaine case).
- Animation des deux explorations, activable par le paramètre `animer`.
