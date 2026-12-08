# VR-09 : la chambre partagée de deux enfants

**But en trois lignes** : rebâtir en réalité virtuelle, à l'échelle 1, la chambre réelle
que partagent deux enfants, pour qu'Israel (10 ans) et ses parents essaient les meubles
(lit superposé, armoire, bureau) avant de réaménager. Les portes et tiroirs s'ouvrent avec
leur débattement réel et les collisions sont signalées. Tout fonctionne dans le simulateur,
sans casque.

## Version du kit
NKXR (Nkentseu), kit Jenga construit le **2026-11-07 23:07**, Jenga 2.10.2,
Windows x86_64, clang 18, libc++ statique (Debug et Release).

## Construire et lancer
Le kit NKXR (dossier `NKXR/` du kit, Windows, clang 18) n'est pas copié dans le dépôt. Avec Jenga :
1. `jenga workspace VR09` puis `jenga project piece --kind console --lang C++` créent le workspace et le projet.
2. Dans le `.jenga` du workspace : `loadkit("NKXR")`. Dans le projet `piece` : `usenkxr()` et `files(["src/piece/main.cpp"])`.
3. `jenga build --config Release`, puis lancer l'exécutable produit.

`src/piece/main.cpp` ouvre une session NKXR simulée sans fenêtre, place la tête au centre de la pièce, relève les deux yeux
(position et projection de chacun), puis affiche le temps d'image (600 images après 30 de chauffe). Le rendu des murs
demandera le kit de rendu (NKRenderer), au jalon suivant.

## Vérifier les calculs du jalon 1 (sans le moteur)
```
clang++ -std=c++17 -Wall -Wextra tests/test_s1.cpp -o test_s1 && ./test_s1
```

## Vidéo
Lien ajouté au jalon 6.
