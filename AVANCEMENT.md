# Avancement — Projet Labyrinthe C++

**Rendu : 7 décembre 2026, 23 h 59** — une archive `.zip`.
Sources du sujet : `sources/Introduction_Cpp_v7.pdf` (slides 29 à 32) et consignes du prof.
Cours associé pour les bonus : `sources/Depth First - Breadth First - A_.pdf`.

Les stories se font **dans l'ordre**. Une case ne se coche que lorsque le critère
d'acceptation est vérifié en lançant le programme, pas seulement quand ça compile.

---

## Ce qui est déjà fait

- [x] Découpage en `main.cpp`, `maze.h`, `maze.cpp`, `agent.h`, `agent.cpp`
- [x] `Maze` : constructeur par défaut, constructeur par paramètres (lecture du `.mz` avec `>>`)
- [x] `Maze` : repérage de l'entrée (2), de la sortie (3) et de l'agent (4) à la lecture
- [x] `Maze::afficherAscii()` : affichage de base (`#`, `.`, `E`, `S`, `A`)
- [x] `Maze` : distances euclidienne et de Manhattan agent → sortie
- [x] `Maze` : getters `getDimX`, `getDimY`, `getCase(x, y)`, `getEntree`
- [x] `Agent` : 3 constructeurs (défaut, paramètres, copie), get/set de `x` et `y`

## Problèmes constatés dans le code actuel

À corriger en Epic 0, sinon tout le reste est bâti sur du sable.


3. `asciiMap` (`maze.h:15`) n'est jamais rempli : le sujet demande pourtant un
   « tableau 1D des traductions en ascii art ».
4. `source.mz` ne contient pas de `4` : `agent` vaut `-1`, donc les distances affichées
   sont calculées sur une position fausse.
5. Pas de `Makefile` (livrable obligatoire).

---

## Epic 0 — Remise en état

- [x] **0.1 Makefile** — compile `maze.cpp`, `agent.cpp`, `main.cpp` en `.o` puis en exécutable `maze`.
  *Critère :* `make` produit `./maze` ; `make clean` supprime `.o` et exécutable ; modifier
  `maze.h` puis `make` recompile bien les fichiers qui l'incluent.
- [x] **0.2 Chargement robuste** — chemin correct vers `source.mz` (ou nom passé en argument :
  `./maze sources/source.mz`), test d'ouverture et de lecture, message d'erreur clair.
  *Critère :* avec un mauvais nom de fichier, le programme affiche une erreur et s'arrête ;
  avec le bon, le labyrinthe s'affiche identique au fichier.
- [ ] **0.3 Labyrinthes de n'importe quelle taille** (bonus, fait tôt car il change la
  structure de `Maze`, sur laquelle tout le reste s'appuie).
  - `int map[21 * 12]` et `char asciiMap[21 * 12]` deviennent des `std::vector<int>` et
    `std::vector<char>`, redimensionnés à la lecture (`map.resize(dimX * dimY)`).
  - Format `.mz` révisé : une première ligne `largeur hauteur`, puis la grille.
  - Le constructeur devient `Maze(std::string filename)` : les dimensions viennent du fichier,
    plus des paramètres.
  - Rétrocompatibilité : si la première ligne contient plus de 2 nombres (ancien format),
    déduire `dimX` du nombre de valeurs de la première ligne et `dimY` du nombre de lignes
    (`std::getline` + `std::istringstream`). Attention : la ligne 9 de `source.mz` se termine
    par un espace, le découpage avec `>>` l'ignore sans problème.
  - Créer `sources/source_v2.mz` (même labyrinthe, avec en-tête) et un petit labyrinthe de
    test d'une autre taille, par exemple 7 × 5.
  *Critère :* `source.mz`, `source_v2.mz` et le 7 × 5 se chargent et s'affichent tous
  correctement ; un fichier dont la grille ne correspond pas à l'en-tête est refusé avec
  un message d'erreur.
  *Difficulté :* modérée, de l'ordre d'une à deux heures. Le seul piège est de n'utiliser
  nulle part 21 ou 12 en dur : toujours `dimX`, `dimY` et l'indice `y * dimX + x`.
- [ ] **0.4 Remplir `asciiMap` au chargement** — la traduction chiffre → caractère se fait
  une fois dans le constructeur, et `afficherAscii()` affiche `asciiMap`.
  *Critère :* l'affichage est identique à avant, mais passe par `asciiMap`.

## Epic 1 — Classe `Maze` complète (obligatoire)

- [ ] **1.1 Placer l'agent** — au départ, l'agent est posé sur l'entrée (le `.mz` n'a pas de 4).
  Méthode du genre `setAgent(x, y)` qui met à jour `agent` et `asciiMap`.
  *Critère :* l'affichage montre `A` sur l'entrée ; les distances affichées valent
  bien celles de l'entrée à la sortie (calcul à la main sur `source.mz`).
- [ ] **1.2 Interroger une case** — `estLibre(x, y)` (pas un mur, dans les limites),
  `estSortie(x, y)`.
  *Critère :* un bord, un mur, une case vide et la sortie donnent les bonnes réponses.
- [ ] **1.3 Affichage ascii soigné** — murs, entrée, sortie, agent, cases déjà visitées
  (trace du parcours). Viser « le plus beau labyrinthe possible » (cf. capture slide 30).
  *Critère :* on distingue à l'œil les 5 éléments ; l'agent et sa trace sont visibles.

## Epic 2 — Agent et exploration (obligatoire)

C'est ici que se gagne le premier bonus : faire porter toute la logique de l'agent par
`agent.h` / `agent.cpp`.

- [ ] **2.1 Observation** — l'agent récupère la liste des déplacements possibles
  (haut, bas, gauche, droite) via `maze.estLibre(...)`.
  *Critère :* sur l'entrée de `source.mz`, il ne trouve qu'une seule direction possible.
- [ ] **2.2 Tirage aléatoire de l'action** — `srand(time(nullptr))` **une seule fois** dans
  `main`, puis `rand() % nbPossibles`.
  *Critère :* deux lancements successifs donnent des parcours différents.
- [ ] **2.3 Boucle d'exploration** — de l'entrée jusqu'à la sortie, en comptant les
  **états explorés** sous leurs deux définitions :
  - **nombre de pas** : incrémenté à chaque déplacement, retours en arrière compris ;
  - **nombre de cases distinctes visitées** : un `std::vector<bool> visite(dimX * dimY)`,
    le compteur n'augmente que lorsqu'une case passe de `false` à `true`.
  Prévoir une limite de pas pour ne jamais boucler indéfiniment.
  *Critère :* l'agent atteint la sortie et le programme affiche les deux compteurs ;
  le nombre de cases distinctes est toujours ≤ au nombre de pas + 1 (la case de départ).
- [ ] **2.4 Affichage des déplacements** — redessiner le labyrinthe à chaque pas
  (effacement d'écran `"\033[2J\033[H"` + petite pause), désactivable.
  *Critère :* on voit l'agent avancer en mode visuel ; en mode silencieux, rien ne s'affiche
  pendant le parcours.

## Epic 3 — Campagne de tests et indicateurs (obligatoire)

- [ ] **3.1 Lancer N explorations** — N passé en argument (défaut 100), mode silencieux,
  le labyrinthe est réinitialisé entre deux tests.
  *Critère :* `./maze sources/source.mz 100` enchaîne 100 parcours en quelques secondes.
- [ ] **3.2 Indicateurs** — afficher : nombre de tests, puis **pour chacun des deux
  compteurs** (pas et cases distinctes) : la moyenne, le test au maximum (numéro + valeur)
  et le test au minimum (numéro + valeur).
  *Critère :* les indicateurs s'affichent pour les deux compteurs ; le minimum de pas est
  ≥ la longueur du plus court chemin.

## Epic 4 — Rendu (obligatoire)

- [ ] **4.1 Commentaires** — chaque classe, méthode et bloc non évident est commenté.
- [ ] **4.2 Rapport (1 page max)** — choix d'implémentation (tableau 1D, rôle de chaque
  classe, les deux définitions d'« état exploré », format `.mz` révisé, gestion de
  l'aléatoire) + les indicateurs de 3.2
  + captures d'écran des bonus.
- [ ] **4.3 Archive `.zip`** — `maze.h`, `maze.cpp`, `main.cpp`, `agent.h`, `agent.cpp`,
  `Makefile`, les fichiers `.mz` (ancien et nouveau format), rapport en PDF. Sans `.o`, exécutable ni `.git`.
  *Critère :* dézipper dans un dossier vide, taper `make` puis `./maze` : ça marche du
  premier coup.

> Une fois l'Epic 4 faite une première fois, **le rendu est sécurisé**. Les bonus
> s'ajoutent ensuite, en refaisant 4.2 et 4.3 à la fin.

---

## Epic 5 — Bonus, par rapport intérêt / effort

- [ ] **5.1 Entrée et sortie au hasard** (figure aussi sur la slide 29) — choisir deux cases
  du bord, non murées, avec un voisin libre, puis relancer la campagne de stats.
  *Critère :* N tests avec entrée/sortie différentes à chaque fois, stats affichées.
- [ ] **5.2 Statistiques par état** — compteur de passages par case, affiché en carte de
  chaleur (chiffres ou couleurs ANSI) cumulée sur les N tests.
  *Critère :* la carte fait ressortir les culs-de-sac et zones les plus visitées.
- [ ] **5.3 Plus belle IHM** — couleurs ANSI, caractères Unicode (`█`, `·`, `●`),
  légende, barre d'état (pas, distance à la sortie).
- [ ] **5.4 Générateur de labyrinthes** (s'appuie sur 0.3, taille au choix) — algorithme de backtracking
  récursif (parcours en profondeur aléatoire), sauvegarde au format `.mz`.
  *Critère :* le fichier généré se recharge, et l'agent y trouve toujours la sortie.
- [ ] **5.5 Proposition personnelle : comparer les stratégies** — en s'appuyant sur le
  PDF DFS / BFS / A* : agent aléatoire vs aléatoire avec mémoire (évite les cases déjà
  vues) vs BFS vs A* (heuristique = distance de Manhattan, déjà codée). Tableau
  comparatif des états explorés dans le rapport.

---

## Calendrier conseillé

| Jour | À faire |
|---|---|
| Lun 1 déc. | Epic 0 |
| Mar 2 déc. | Epic 1 |
| Mer 3 déc. | Epic 2 |
| Jeu 4 déc. | Epic 3 + Epic 4 (premier rendu complet, zippé) |
| Ven 5 – Sam 6 déc. | Bonus 5.1, 5.2, 5.3, puis 5.4 et 5.5 selon le temps |
| Dim 7 déc. | Rapport final, captures, zip, test sur dossier vierge, envoi avant 23 h 59 |
