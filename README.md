# Tube U
Prototype indépendant pour Wii U. Le fichier Aroma affiche uniquement un écran de diagnostic. La lecture se fait sur Mac via le lecteur intégré YouTube.

Avec Python 3, ouvrir Tube U.command sur le Mac puis saisir l’adresse affichée dans le navigateur Wii U sur le même réseau privé. Ne pas partager le lien. Ctrl+C arrête le serveur.

Chaque push sur main déclenche la compilation et une release GitHub. Avec GitHub CLI connecté au dépôt, lancer MAJ SD.command sur Mac avec une seule carte Wii U montée. Le script vérifie la somme SHA-256 et conserve la version précédente en .bak. Aucune mise à jour autonome sur la console.

Modèle Makefile issu de https://github.com/devkitPro/wiiu-examples/tree/master/templates/application_make
