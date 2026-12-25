# Tube U · prototype autonome
Branche de validation pour Aroma. Aucun serveur local ni ordinateur requis à l’exécution. Ce prototype lance le navigateur de la Wii U. La compatibilité de YouTube et la lecture audio/vidéo sur la console restent à vérifier. Pas de lecteur natif sur cette branche.

Sur le GamePad, toucher le clavier ou utiliser la croix et A. B efface, X insère une espace, Y change la casse et − vide le champ. Avec +, ouvrir l’accueil si le champ est vide ou rechercher le texte saisi. Pour une vidéo précise, saisir les 11 caractères de l'identifiant en respectant les majuscules et choisir Lire ID.

Validation matérielle à faire avant diffusion : affichage TV et GamePad, alignement tactile, ouverture de l'accueil, recherche, démarrage du son et de l'image, retour et relance. La compilation seule ne valide aucun de ces points.

Le workflow publie une préversion uniquement avec le marqueur [preview] sur un push de cette branche.
Modèle Makefile issu de https://github.com/devkitPro/wiiu-examples/tree/master/templates/application_make

## Mise à jour sur la console

Installer une première version compatible sous `wiiu/apps/Tube-U/Tube-U.wuhb`. Une version antérieure dépourvue du module ne peut pas se mettre à jour seule. Au démarrage, Tube U vérifie les versions publiques stables de Heivoli-dev/Tube-U en HTTPS. L confirme une version proposée ou relance la recherche. R annule avant écriture. Après installation, fermer complètement Tube U et le rouvrir.

Le téléchargement est limité à 12 Mio. Le programme contrôle le format et la somme SHA-256 de la version exacte avant puis après écriture du fichier temporaire. La somme provient du même dépôt, sans signature indépendante. Ne pas couper l’alimentation ni retirer la carte pendant la permutation. En cas de coupure entre les deux renommages, restaurer Tube-U.wuhb.bak en Tube-U.wuhb depuis la SD. Les tests Mac emploient un répertoire temporaire, sans accès à la carte.

Pour compiler, installer wiiu-curl via devkitPro, puis générer include/roots.h avec `python3 scripts/roots.py /etc/ssl/certs/ca-certificates.crt` sous Ubuntu. La CI injecte le numéro de lancement et de tentative de GitHub Actions. Seule main publie des versions stables.
