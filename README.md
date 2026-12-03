# Super Pixel Smash — Jeu de combat de plateforme 2D en C/C++

Jeu de combat d'arène en 2D (style *Platform Fighter*) jusqu'à **4 joueurs** (humains ou IA), développé en **C/C++** à l'**ESIEA** à partir d'un moteur personnalisé combinant **SDL3**, **Box2D** et une architecture **ECS (EnTT)**.

---

## Présentation et fonctionnalités

* **Système de combat à éjection :** Chaque combattant accumule un pourcentage de dégâts (`ejectionScore`) qui augmente la puissance de projection subie jusqu'à l'expulsion hors de l'arène.
* **Personnages jouables et variantes :** Plusieurs combattants dotés d'animations dédiées, d'attaques enchaînées (combos 1-2-3, attaques aériennes, attaques Smash chargées, coups spéciaux, esquives/roulades et boucliers) :
  * *Fire Knight*
  * *Water Priestess*
  * *Bird*
  * Support configuré pour *Leaf Ranger* et *Metal Bladekeeper*
* **Modes de jeu et arènes :**
  * **Modes :** Temps limité (*Limited Time*) ou Vies limitées (*Limited Lives*), en solo contre CPU ou en multijoueur local jusqu'à 4 joueurs / équipes.
  * **Arènes :** *Star Fields* et *Rocky Pass*.
  * **Objets dynamiques :** Apparition configurable de bombes, potions de soin et tornades sur le terrain.
* **Interface complète :** HUD en temps réel (pourcentages d'éjection et chronomètre), menu pause animé et écran de fin de partie détaillant les statistiques de chaque joueur (dégâts infligés, dégâts subis, K.O., expulsions).

---

## Architecture technique

* **Gestion des entités & physique :** Architecture **ECS** propulsée par **EnTT** couplée au moteur physique **Box2D** avec filtrage de collisions par masques binaires (`CATEGORY_TEAM_0..3`, `CATEGORY_PROJECTILE`, `CATEGORY_TERRAIN`, `CATEGORY_ITEM`, `CATEGORY_ATTACK`).
* **Gestionnaire de ressources & animations (`game_assets.cpp`, `game_common.cpp`) :** Chargement des feuilles de sprites (*sprite sheets*), effets visuels (particules, auras, impacts, explosions), bruitages (SFX) et musiques d'ambiance.
* **Interfaces utilisateur (`ui_stage_hud.cpp`, `ui_finish_page.cpp`, `ui_pause_menu.cpp`) :** Mise en page par grilles adaptatives (`UIGridLayout`), transitions en fondu (`UIFadeDef`) et navigation au clavier/manette/souris.

---

## Compilation et exécution

### Sous Windows (Visual Studio)

**Prérequis :**
* [Visual Studio](https://visualstudio.microsoft.com/) avec la charge de travail *Développement Desktop en C++*
* [CMake](https://cmake.org/download/)

**Étapes :**
1. Cloner le dépôt : `git clone https://github.com/Jules-Masson/super-pixel-smash.git`
2. Renommer le fichier `build_vs.txt` en `build_vs.bat` et l'exécuter (ou générer la solution manuellement via `cmake .. -G "Visual Studio 17 2022" -A x64` dans un dossier `_build_vs`).
3. Ouvrir la solution générée dans `_build_vs/` avec Visual Studio, compiler en mode **Release** ou **Debug**, puis lancer le projet `application`.

### Sous Linux

1. Installer CMake et les dépendances de développement SDL3 : `sudo apt install cmake`
2. Générer et compiler le projet :
   `mkdir -p _build_linux/debug && cd _build_linux/debug && cmake ../.. -DCMAKE_BUILD_TYPE=Debug && cmake --build .`
3. Lancer l'exécutable : `../../_bin/Debug/application`

---

## Auteurs & Crédits

* **Développement du jeu :** Matteo Lebarbier & Jules Masson — Projet de fin d'année à l'ESIEA
* **Moteur de jeu & Basecode :** Arnaud Bannier & Nicolas Bodin (sous licence MIT — voir `LICENSE.md`)
* **Bibliothèques tierces :** SDL3, SDL3_image, SDL3_mixer, SDL3_ttf, Box2D, ImGui, EnTT
