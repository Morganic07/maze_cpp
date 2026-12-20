# Avancement — Projet Labyrinthe C++

**Rendu 1 : 7 décembre 2026, 23 h 59** — une archive `.zip` (epics 0 à 3 + rendu).
**Rendu 2 : 20 décembre 2026, 23 h 59** — une archive `.zip` (epic 5, parcours en profondeur).
Sources du sujet : `docs/Introduction_Cpp_v7.pdf` (slides 29 à 32), consignes du prof
`docs/CONSIGNES SUPPLEMENTAIRES1.txt` (rendu 1) et `docs/CONSIGNES SUPPLEMENTAIRES2.txt` (rendu 2).
Cours associé : `docs/Depth First - Breadth First - A_.pdf`.

Les stories se font **dans l'ordre**. Une case ne se coche que lorsque le critère
d'acceptation est vérifié en lançant le programme, pas seulement quand ça compile.

---

## Parti pris : code rudimentaire

Le code doit rester simple, au niveau d'un lycéen. On suppose que tout fonctionne :
le fichier `.mz` existe et il est parfait, les coordonnées passées aux méthodes sont
toujours valides. Pas de `try`/`catch`, pas de message d'erreur, pas de contrôle de format.

Seule exception : `estLibre` vérifie que la case est dans le labyrinthe. L'entrée et la
sortie sont sur le bord, et sans ce test l'agent lirait en dehors du tableau.

---

## Epic 0 — Remise en état

- [X]  **0.1 Makefile** — compile `maze.cpp`, `agent.cpp`, `main.cpp` en `.o` puis en exécutable `maze`.
  *Critère :* `make` produit `./maze` ; `make clean` supprime `.o` et exécutable ; modifier
  `maze.h` puis `make` recompile bien les fichiers qui l'incluent.
- [X]  **0.2 Chargement** — le chemin `sources/source.mz` est écrit en dur dans `main`.
  *Critère :* `./maze` affiche le labyrinthe à l'identique du fichier.
- [X]  **0.4 Remplir `asciiMap` au chargement** — la traduction chiffre → caractère se fait
  une fois dans le constructeur, et `afficherAscii()` affiche `asciiMap`.
  *Critère :* l'affichage est identique à avant, mais passe par `asciiMap`.

## Epic 1 — Classe `Maze` complète (obligatoire)

- [X]  **1.1 Placer l'agent** — au départ, l'agent est posé sur l'entrée (le `.mz` n'a pas de 4).
  Méthode `dessinerAgent(x, y)` qui met à jour `map` et `asciiMap`.
  *Critère :* l'affichage montre `A` sur l'entrée ; les distances affichées valent
  bien celles de l'entrée à la sortie (calcul à la main sur `source.mz`).
- [X]  **1.2 Interroger une case** — `estLibre(x, y)` (pas un mur, et dans le labyrinthe, car
  l'agent regarde ses voisins depuis le bord), `estSortie(x, y)`.
  *Critère :* un mur, une case vide et la sortie donnent les bonnes réponses.

## Epic 2 — Agent et exploration (obligatoire)

C'est ici que se gagne le premier bonus : faire porter toute la logique de l'agent par
`agent.h` / `agent.cpp`.

- [X]  **2.1 Observation** — l'agent récupère la liste des déplacements possibles
  (haut, bas, gauche, droite) via `maze.estLibre(...)`.
  *Critère :* sur l'entrée de `source.mz`, il ne trouve qu'une seule direction possible.
- [X]  **2.2 Tirage aléatoire de l'action** — `srand(time(nullptr))` **une seule fois** dans
  `main`, puis `rand() % nbPossibles`.
  *Critère :* deux lancements successifs donnent des parcours différents.
- [X]  **2.3 Boucle d'exploration** — de l'entrée jusqu'à la sortie, en comptant les
  **états explorés** sous leurs deux définitions :
  - **nombre de pas** : incrémenté à chaque déplacement, retours en arrière compris ;
  - **nombre de cases distinctes visitées** : un tableau `int passages[21*12]`,
    le compteur n'augmente que lorsqu'une case passe de 0 à 1 passage.
    Pas de limite de pas : la boucle tourne jusqu'à la sortie.
    *Critère :* l'agent atteint la sortie et le programme affiche les deux compteurs ;
    le nombre de cases distinctes est toujours ≤ au nombre de pas + 1 (la case de départ).
- [X]  **2.4 Affichage des déplacements** — redessiner le labyrinthe à chaque pas
  (effacement d'écran `system("clear")` + petite pause `usleep`), désactivable par le
  paramètre `animer` de `explorer`.
  *Critère :* on voit l'agent avancer en mode visuel ; en mode silencieux, rien ne s'affiche
  pendant le parcours.

## Epic 3 — Campagne de tests et indicateurs (obligatoire)

- [X]  **3.1 Lancer N explorations** — 100 tests écrits en dur dans une boucle `for` du `main`,
  mode silencieux (`explorer(maze, false)`), un nouvel agent posé sur l'entrée à chaque test.
  *Critère :* `./maze` enchaîne 100 parcours en quelques secondes.
- [X]  **3.2 Indicateurs** — sur les états explorés (cases distinctes) seulement : la moyenne,
  le test au maximum (numéro + valeur) et le test au minimum (numéro + valeur). Le nombre
  de tests (100) figure dans le rapport.
  *Critère :* la moyenne, le max et le min s'affichent après les 100 tests.

## Epic 5 — Parcours en profondeur d'abord (obligatoire, rendu 2)

Consignes : `docs/CONSIGNES SUPPLEMENTAIRES2.txt`. L'agent gère deux listes de cases :
**OUVERT** (cases repérées, pas encore traitées) et **FERME** (cases déjà traitées).
En profondeur d'abord, OUVERT se comporte comme une pile : on traite toujours la dernière
case ajoutée. Même parti pris rudimentaire : des tableaux `int` de taille 21*12 avec un
compteur, sans `std::stack` ni `std::vector`.

**Consigne du prof : NE PAS OPTIMISER le DFS ni le code.** On veut l'algorithme du cours,
écrit de la façon la plus directe, même s'il fait du travail inutile :

- recherche dans OUVERT et FERME par simple boucle `for` sur toute la liste, à chaque fois
  (pas de tableau « déjà vu » à côté pour répondre plus vite) ;
- la sortie se teste quand une case est **retirée** d'OUVERT, pas quand elle y est ajoutée
  (tester à l'ajout serait un raccourci) ;
- ordre des voisins fixe et arbitraire (haut, bas, gauche, droite), sans chercher à aller
  vers la sortie (pas de distance, pas d'heuristique) ;
- pas de fonction récursive, pas d'astuce : une boucle `while`, des tableaux, des compteurs.

Nouvelle définition à respecter : **nombre d'états explorés = nombre de cases dans OUVERT
+ nombre de cases dans FERME au moment où la sortie est trouvée.**

- [ ]  **5.1 Listes OUVERT et FERME** — dans `Agent`, deux tableaux de cases (indice
  `y*dimX + x`) avec leur taille, et deux fonctions toutes simples : `dansOuvert(c)` et
  `dansFerme(c)`, chacune une boucle `for` sur sa liste (non optimisé, voir plus haut).
  L'initialisation (OUVERT = la case de départ, FERME vide) se fait au début de
  l'exploration, pas dans le constructeur.
  *Critère :* au départ, OUVERT contient la seule case d'entrée et FERME est vide
  (affichage des deux tailles : 1 et 0).
- [ ]  **5.2 Boucle en profondeur** — tant que la sortie n'est pas trouvée : retirer la
  dernière case d'OUVERT, y poser l'agent, tester si c'est la sortie, la mettre dans FERME,
  puis ajouter à OUVERT ses voisins libres qui ne sont ni dans OUVERT ni dans FERME.
  Ordre des voisins fixe (haut, bas, gauche, droite). Aucune optimisation.
  *Critère :* l'agent atteint la sortie de `source.mz` ; deux lancements donnent
  exactement le même parcours (le parcours en profondeur n'a pas de hasard).
- [ ]  **5.3 Indicateur : états explorés** — à la sortie, afficher la taille d'OUVERT, celle
  de FERME et leur somme.
  *Critère :* les trois nombres s'affichent ; la somme est ≤ 114 (le nombre de cases
  libres de `source.mz`), et aucune case n'est comptée deux fois.
- [ ]  **5.4 Affichage du parcours** — même mécanisme que 2.4 (`system("clear")` +
  `usleep`, paramètre `animer`) : on voit l'agent passer de case en case.
  *Critère :* en mode visuel on suit la progression jusqu'à la sortie ; en mode silencieux
  rien ne s'affiche pendant le parcours.
- [ ]  **5.5 Comparaison aléatoire / profondeur** — dans `main`, garder la campagne de 100
  tests aléatoires (epic 3) et lancer un parcours en profondeur (un seul suffit, il est
  toujours identique). Afficher les deux résultats l'un sous l'autre.
  *Critère :* le programme affiche la moyenne / le max / le min de l'aléatoire et le
  nombre d'états explorés en profondeur. Le rapport précise que les deux mesures ne se
  comptent pas de la même façon (cases distinctes d'un côté, OUVERT + FERME de l'autre).
- [ ]  **5.6 Rendu 2** — rapport d'une page refait (déclaration d'usage de l'IA en
  en-tête, choix d'implémentation, OUVERT / FERME, indicateur, comparaison avec
  l'aléatoire, bonus) en PDF, et nouvelle archive `.zip` : `maze.h`, `maze.cpp`,
  `main.cpp`, `agent.h`, `agent.cpp`, `Makefile`, fichiers `.mz`, rapport. Sans `.o`,
  exécutable ni `.git`.
  *Critère :* dézipper dans un dossier vide, taper `make` puis `./maze` : ça marche du
  premier coup.

> Une fois l'Epic 5 faite, **le rendu 2 est sécurisé**. Les bonus s'ajoutent ensuite, en
> refaisant 5.6 à la fin.

---


## Rendu

- [ ]  **4.1 Commentaires** — chaque classe, méthode et bloc non évident est commenté.
- [ ]  **4.2 Rapport (1 page max)** — `rapport/rapport_1page.pdf` : rôle de chaque classe,
  choix d'implémentation (tableau 1D, affichage ascii, aléatoire, états explorés,
  déplacements), indicateurs de 3.2, captures d'écran et bonus.
- [ ]  **4.3 Archive `.zip`** — `maze.h`, `maze.cpp`, `main.cpp`, `agent.h`, `agent.cpp`,
  `Makefile`, les fichiers `.mz` (ancien et nouveau format), rapport en PDF. Sans `.o`, exécutable ni `.git`.
  *Critère :* dézipper dans un dossier vide, taper `make` puis `./maze` : ça marche du
  premier coup.


---



## Epic 6 — Bonus, par rapport intérêt / effort

- [ ]  **6.1 Entrée et sortie au hasard** (figure aussi sur la slide 29) — choisir deux cases
  du bord, non murées, avec un voisin libre, puis relancer la campagne de stats.
  *Critère :* N tests avec entrée/sortie différentes à chaque fois, stats affichées.
- [ ]  **6.2 Statistiques par état** — compteur de passages par case, affiché en carte de
  chaleur (chiffres ou couleurs ANSI) cumulée sur les N tests.
  *Critère :* la carte fait ressortir les culs-de-sac et zones les plus visitées.
- [ ]  **6.3 Plus belle IHM** — couleurs ANSI, caractères Unicode (`█`, `·`, `●`),
  légende, barre d'état (pas, distance à la sortie).
- [ ]  **6.4 Générateur de labyrinthes** (taille au choix) — algorithme de backtracking
  récursif (parcours en profondeur aléatoire), sauvegarde au format `.mz`.
  *Critère :* le fichier généré se recharge, et l'agent y trouve toujours la sortie.
- [ ]  **6.5 Proposition personnelle : comparer d'autres stratégies** — en plus de
  l'aléatoire et de la profondeur d'abord (epic 5), en s'appuyant sur le PDF
  DFS / BFS / A* : aléatoire avec mémoire (évite les cases déjà vues), largeur d'abord
  (OUVERT devient une file), A* (heuristique = distance de Manhattan, déjà codée).
  Tableau comparatif des états explorés dans le rapport.
- [ ]  **6.6 Affichage ascii soigné** (ancienne 1.3) — murs, entrée, sortie, agent, cases
  déjà visitées (trace du parcours ou cases de FERME). Viser « le plus beau labyrinthe possible » (cf. capture
  slide 30).
  *Critère :* on distingue à l'œil les 5 éléments ; l'agent et sa trace sont visibles.

---
