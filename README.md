# Tube U · édition expérimentale pour Aroma

HOME ouvre le menu système. Si la console refuse cette demande, Tube U demande à quitter. Sur l’accueil, − ou le bouton tactile Quitter renvoie au menu Wii U. Depuis le clavier, B puis −.

Au lancement, le GamePad et la télé affichent la sélection. X ou Rechercher ouvre le clavier sur le GamePad. B revient à l’accueil. Croix et A pour naviguer, ZL pour effacer une lettre, X pour une espace, Y pour changer la casse, − pour vider le champ et + pour chercher. Les touches de la rangée du bas sont aussi tactiles.

Les trois films sont des raccourcis fixes, pas des recommandations personnalisées. Les recherches et les vidéos ouvrent le navigateur Wii U. Le rendu a été vérifié avec le code de l’interface sur ordinateur. La lecture YouTube, le son de lancement, la synchronisation tactile et les mises à jour restent à vérifier sur la console. L’application ne contient pas de lecteur natif.

## Installation et mise à jour

Extraire Tube-U-SD.zip à la racine de la SD ou placer Tube-U.wuhb dans wiiu/apps/Tube-U/. La recherche de mises à jour est manuelle pour isoler les problèmes de connexion au démarrage. L ou un appui sur la barre de version en haut à droite vérifie ou installe la version proposée. En cas d’échec, noter les codes réseau et HTTP. R annule avant écriture. Fermer puis relancer après installation. Ne pas couper l’alimentation pendant le remplacement. Si la permutation est interrompue, restaurer Tube-U.wuhb.bak en Tube-U.wuhb. Le téléchargement est limité à 12 Mio et vérifié par HTTPS et SHA-256 avant et après écriture. La somme n’est pas une signature indépendante.

## Compilation

Voir .github/workflows/build.yml pour les versions et commandes. Générer les ressources avec scripts/art.py et scripts/roots.py avant make. tests/preview.c écrit trois images RGB de 854 × 480 avec le même moteur de rendu que l’application. Les tests de mise à jour sur Mac utilisent un dossier temporaire.

## Crédits

Vignettes des films libres de Blender Foundation (CC BY 3.0, redimensionnées à l’affichage) : [Big Buck Bunny](https://www.youtube.com/watch?v=aqz-KE-bpKQ), [Sintel](https://www.youtube.com/watch?v=eRsGyueVLvQ), [Tears of Steel](https://www.youtube.com/watch?v=R6MlUcmOul8). [Licence](https://creativecommons.org/licenses/by/3.0/). Modèle Makefile de [devkitPro](https://github.com/devkitPro/wiiu-examples/tree/master/templates/application_make).
