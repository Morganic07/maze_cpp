# Rapport maze Morgane Pina ID4
## usage de l'ia
- comprendre des notions (tableau 1D, références, aléatoire, ...)
- m'aider avec la boucle d'exploration de l'agent. 
- m'aider à inclure des images dans ce rapport markdown + convertir ce rapport en pdf 

J'ai relu, questionné et simplifié/modifié par moi meme les bouts de code généré par IA. Je suis entièrement capable de l'expliquer à la ligne près.

## Fichiers

- `maze.h` et `maze.cpp` : classe **Maze**. Lit le fichier .mz, garde la carte, affiche le labyrinthe en ascii, dit si une case est libre ou si c'est la sortie, et calcule les distances euclidienne et Manhattan.
- `agent.h` et `agent.cpp` : classe **Agent**. Gère la position (x, y) de l'agent, l'observation des cases voisines, le tirage aléatoire de la direction, le déplacement et la boucle d'exploration.
- `main.cpp` : charge source.mz, pose l'agent sur l'entrée, lance 100 explorations et affiche les indicateurs.

## Choix d'implémentation

- **Tableau à une dimension** : le maze est rangé dans un tableau `map[252]`. La case (x, y) est à l'indice `y*dimX + x`. Dans l'autre sens : `x = indice % dimX` et `y = indice / dimX`.
- **Affichage ascii** : un second tableau `asciiMap` contient les caractères (#, E, S, A, espace). Il est rempli une seule fois au chargement, puis mis à jour par `dessinerAgent`, qui remet aussi l'ancienne case de l'agent à sa valeur d'origine (E, S ou couloir).
- **Simplicité** : on suppose que le fichier .mz est correct. La seule vérification est dans `estLibre` : la case doit être dans le maze, car l'entrée est sur le bord et l'agent regarderait sinon en dehors du tableau.
- **Agent** : à chaque pas, `observer` range dans un tableau les directions libres (h, b, g, d), `choisir` en tire une au hasard, `deplacer` change x ou y. `explorer` répète jusqu'à la sortie.
- **États explorés** : un état exploré est une case différente visitée, case de départ comprise. Un tableau `passages` compte les passages sur chaque case. Le nombre total de pas (retours en arrière compris) est aussi compté.
- **Déplacements** : avec `explorer(maze, true)`, le maze est redessiné à chaque pas. Avec `false`, on peut enchaîner les tests.

## Indicateurs

| Nombre de tests | Moyenne d'états explorés | Test au maximum | Test au minimum |
|---|---|---|---|
| 100 | 104,55 | test n° 4 : 114 états | test n° 9 : 56 états |

Le maze a 114 cases libres : le test maximum a donc visité tout le labyrinthe avant de trouver la sortie. En moyenne, l'agent aléatoire en visite 92 %. Les valeurs changent à chaque lancement, puisque les parcours sont tirés au hasard.

<div class="captures">
<figure><img src="animation.png"><figcaption>L'agent A en plein parcours</figcaption></figure>


\ 
<figure><img src="resultat.png"><figcaption>Resultats des 100 tests</figcaption></figure>
</div>

## Bonus

- Toute la logique de l'agent est dans `agent.h` / `agent.cpp` (coordonnées, observation, tirage aléatoire, déplacement).
- Animation des déplacements de l'agent, activable ou non par le paramètre `animer` de `explorer`.
