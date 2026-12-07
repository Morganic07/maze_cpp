# Rapport — Exploration aléatoire d'un labyrinthe en C++

**Nom :** ____________________ **Date :** 7 décembre 2026

## Organisation du code

- `maze.h` / `maze.cpp` : classe **Maze**. Elle lit le fichier `.mz` (constructeur par paramètres), garde la carte, affiche le labyrinthe en ascii, dit si une case est libre ou si c'est la sortie, et calcule les distances agent-sortie (euclidienne et Manhattan).
- `agent.h` / `agent.cpp` : classe **Agent**. Elle gère la position (x, y) de l'agent, l'observation des cases voisines, le tirage aléatoire de la direction, le déplacement et la boucle d'exploration.
- `main.cpp` : charge `source.mz`, pose l'agent sur l'entrée, lance 100 explorations et affiche les indicateurs.
- `Makefile` : `make` compile les trois `.cpp` et produit l'exécutable `maze`, `make clean` supprime les fichiers compilés.

## Choix d'implémentation

- **Tableau à une dimension.** Le labyrinthe (21 × 12) est rangé dans un tableau `int map[252]`. La case (x, y) est à l'indice `y*dimX + x`. Dans l'autre sens : `x = indice % dimX` et `y = indice / dimX`. Valeurs : 0 = couloir, 1 = mur, 2 = entrée, 3 = sortie, 4 = agent.
- **Affichage ascii.** Un second tableau `asciiMap` contient les caractères (`#`, `E`, `S`, `A`, espace). Il est rempli une seule fois au chargement, puis mis à jour par `dessinerAgent`, qui remet aussi l'ancienne case de l'agent à sa valeur d'origine (E, S ou couloir).
- **Simplicité.** On suppose que le fichier `.mz` est correct. La seule vérification est dans `estLibre` : la case doit être dans le labyrinthe, car l'entrée est sur le bord et l'agent regarderait sinon en dehors du tableau.
- **Agent.** À chaque pas, `observer` range dans un tableau les directions libres (`h`, `b`, `g`, `d`), `choisir` en tire une au hasard, `deplacer` change x ou y. `explorer` répète jusqu'à la sortie.
- **Aléatoire.** `srand(time(nullptr))` est appelé une seule fois au début du `main`, puis `rand() % nbdispo` donne un indice entre 0 et nbdispo − 1.
- **États explorés.** Comme dans le cours (nombre d'états dans la liste « fermé »), un état exploré est une **case différente visitée**, case de départ comprise. Un tableau `passages` compte les passages sur chaque case : le compteur n'augmente qu'au premier passage. Le nombre total de pas (retours en arrière compris) est aussi compté.
- **Déplacements.** Avec `explorer(maze, true)`, le labyrinthe est redessiné à chaque pas (`system("clear")` puis une pause de 0,05 s avec `usleep`). Avec `false`, rien ne s'affiche, ce qui permet d'enchaîner les tests.

## Indicateurs

Distance entrée-sortie : 29 cases (Manhattan), 21,1 (euclidienne).

| Indicateur | Résultat |
|---|---|
| Nombre de tests | 100 |
| Nombre moyen d'états explorés | 104,99 |
| Test avec le plus d'états explorés | test n° 3 : 114 états |
| Test avec le moins d'états explorés | test n° 23 : 58 états |

Le labyrinthe a 114 cases libres : le test maximum a donc visité **tout** le labyrinthe avant de trouver la sortie. En moyenne, l'agent aléatoire en visite 92 %. Les valeurs changent légèrement à chaque lancement, puisque les parcours sont tirés au hasard.

## Bonus

- Toute la logique de l'agent est dans `agent.h` / `agent.cpp` (coordonnées, observation, tirage aléatoire, déplacement).
- Animation des déplacements de l'agent, activable ou non par le paramètre `animer` de `explorer`.
