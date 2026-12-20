# Rapport maze Morgane Pina ID4 : rendu 2

## Modification par rapport au premier rendu

Pour l'exploration aléatoire, le premier rendu ne donnait qu'un indicateur : le **nombre de nouvelles cases découvertes**. J'ai ajouté le **nombre de pas**, et les 100 tests donnent maintenant les indicateurs pour les deux.

La raison : l'exploration aléatoire sera comparée au DFS, et cette comparaison portera sur le nombre de pas. Il fallait donc que l'exploration aléatoire mesure aussi le nombre de pas.

Concrètement, dans `main.cpp`, la boucle des 100 tests lit `getnbpas()` en plus de `getnbcases()`, et calcule la moyenne, le max et le min pour chacun des deux. Le minimum des pas part d'une très grande valeur, car contrairement au nombre de cases (au plus 252), le nombre de pas n'a pas de plafond. Le code de l'agent n'a pas changé : il comptait déjà les deux.

## usage de l'ia

- comprendre des notions
- m'aider avec la boucle d'exploration de l'agent
- m'aider à inclure des images dans ce rapport markdown + convertir ce rapport en pdf

J'ai relu, questionné et simplifié/modifié par moi meme les bouts de code généré par IA. Je suis entièrement capable de l'expliquer à la ligne près.

## Fichiers

- `maze.h` et `maze.cpp` : classe Maze. Lit le fichier .mz, garde la carte, affiche le labyrinthe en ascii, dit si une case est libre ou si c'est la sortie, et calcule les distances euclidienne et Manhattan.
- `agent.h` et `agent.cpp` : classe Agent. Gère la position (x, y) de l'agent, l'observation des cases voisines, le tirage aléatoire de la direction, le déplacement et la boucle d'exploration.
- `main.cpp` : charge source.mz, pose l'agent sur l'entrée, lance 100 explorations et affiche les indicateurs sur le nombre de pas et sur le nombre de nouvelles cases.

## Choix d'implémentation

- **Tableau à une dimension** : le maze est rangé dans un tableau `map[252]`. La case (x, y) est à l'indice `y*dimX + x`. Dans l'autre sens : `x = indice % dimX` et `y = indice / dimX`.
- **Affichage ascii** : un second tableau `asciiMap` contient les caractères (#, E, S, A, espace). Il est rempli une seule fois au chargement, puis mis à jour par `dessinerAgent`, qui remet aussi l'ancienne case de l'agent à sa valeur d'origine (E, S ou couloir).
- **Simplicité** : on suppose que le fichier .mz est correct. La seule vérification est dans `estLibre` : la case doit être dans le maze, car l'entrée est sur le bord et l'agent regarderait sinon en dehors du tableau.
- **Agent** : à chaque pas, `observer` range dans un tableau les directions libres (h, b, g, d), `choisir` en tire une au hasard, `deplacer` change x ou y. `explorer` répète jusqu'à la sortie.
- **Nombre de pas** : chaque déplacement compte pour un pas, retours en arrière compris.
- **Nombre de nouvelles cases** : une nouvelle case est une case différente visitée, case de départ comprise. Un tableau `passages` compte les passages sur chaque case ; une case est nouvelle au premier passage.
- **Pas de limite de pas** : l'agent marche au hasard jusqu'à trouver la sortie, sans plafond. Comme la sortie est accessible depuis l'entrée, il finit toujours par l'atteindre, mais le nombre de pas peut être très grand.
- **Déplacements** : avec `explorer(maze, true)`, le maze est redessiné à chaque pas. Avec `false`, on peut enchaîner les tests.

## Indicateurs

Résultat d'un lancement des 100 tests :

```
Indicateurs sur 100 tests (nombre de pas) :
Moyenne : 7051.64
Max : 36943 (test 72)
Min : 333 (test 26)

Indicateurs sur 100 tests (nombre de nouvelles cases) :
Moyenne : 106.36
Max : 114 (test 1)
Min : 51 (test 26)
```

L'écart est très grand entre le meilleur et le pire test (de 333 à 36 943 pas) : l'agent aléatoire revient souvent sur ses pas et peut tourner longtemps dans une partie du labyrinthe.

Le maze a 114 cases libres : le test maximum a donc visité tout le labyrinthe avant de trouver la sortie. En moyenne, l'agent aléatoire en visite 93 %, mais il fait environ 66 pas par nouvelle case (7051 / 106) : la plupart de ses pas le ramènent sur des cases déjà vues.

Les valeurs changent à chaque lancement, puisque les parcours sont tirés au hasard. Le nombre de pas servira de point de comparaison avec le DFS.

## Bonus

- Toute la logique de l'agent est dans `agent.h` / `agent.cpp` (coordonnées, observation, tirage aléatoire, déplacement).
- Animation des déplacements de l'agent, activable ou non par le paramètre `animer` de `explorer`.
