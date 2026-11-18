# Préparation des trois évolutions

Base : v0.9.8 validée. Branche `experiment/v0.9.9-ground-weapons`. Aucun numéro de release ni build nouvelle n'est encore livré. Les choix ci-dessous sont le contrat de préparation, pas des fonctions déjà implémentées.

## Armes devant Bond

Ajouter une action distincte « Déposer devant Bond », depuis l'arme sélectionnée au menu. Conserver le don instantané existant et les profils AUTO/F3/F4. Le placement vise un point devant le personnage courant ; sa direction est étayée par les relevés histoire/Tac Sim. La collision, les obstacles et la hauteur du sol restent à établir avec les primitives natives. Si aucun point valide n'est établi, refuser la demande plutôt que créer sous le sol ou dans un autre contexte. Voir `V099_GROUND_WEAPONS.md`.

Réussite : bonne arme visible et récupérable devant Bond, sans ajout automatique à son inventaire ; les dons existants restent instantanés.

## Lâcher une arme

Prévoir une action « Lâcher l'arme équipée », avec commande au menu et raccourci clavier réassignable, sans occuper automatiquement une touche déjà utilisée. Identifier l'instance réellement équipée et sa possession par le joueur courant. Utiliser son transfert natif vers le monde : ne pas supprimer l'objet puis en recréer une copie, afin de préserver son état et d'éviter les doublons. Le getter d'arme équipée et le chemin natif de détachement/lâcher restent à analyser ; les noms de types repérés ne constituent pas un contrat d'appel.

Sans arme équipée, pendant un chargement ou après changement de personnage, la demande est sans effet et affiche une raison lisible. Une pression produit au plus une demande. Réussite : la même arme quitte l'équipement et devient récupérable, sans duplication ; vérifier les munitions et l'état conservés.

## Commandes manette

Intégrer les affectations à l'onglet Controls existant. Prévoir une activation explicite, des affectations réassignables et une entrée pour le dépôt et le lâcher, ainsi que les actions existantes. Conserver les raccourcis clavier et les valeurs personnelles de l'INI. Décision du mainteneur : proposer les deux modes au choix pour chaque action, bouton simple ou combinaison avec bouton modificateur maintenu. Sauvegarder le mode et les boutons choisis dans les nouvelles clés optionnelles de l'INI.

Signaler les affectations identiques ou qui se recouvrent. Lorsqu'une combinaison est reconnue, elle a priorité sur l'affectation simple correspondante dans le mod : une pression ne doit pas lancer les deux actions. Cela ne constitue pas encore une interception des commandes normales du jeu ; toute éventuelle consommation d'entrée doit être étudiée séparément et ne peut être annoncée comme fonctionnelle avant validation.

Une combinaison doit être déclenchée une seule fois par pression, puis réarmée après relâchement. La connexion/reconnexion, l'ouverture du menu ou un bouton déjà maintenu ne doivent déclencher aucune action différée. Respecter le même état joueur et les mêmes limites de demandes que le clavier. Le lecteur de manette et sa compatibilité avec le périphérique utilisé restent à vérifier ; aucune prise en charge universelle n'est annoncée.

## Ordre de préparation et de validation

1. Établir les contrats natifs du placement, du sol, de l'arme équipée et du lâcher avant tout nouvel appel.
2. Préparer les demandes corrélées au personnage/session et le traitement commun des entrées clavier/manette, sans changer les commandes validées.
3. Ajouter menu et nouvelles clés optionnelles, avec préservation des INI existants et contrôle des conflits d'affectation.
4. Construire uniquement lorsque ces chemins sont concrets et contrôlables ; distinguer tests de logique/ABI et validation réelle en histoire/Tac Sim. Isoler les essais de dépôt, lâcher et manette pour pouvoir attribuer une régression.

État : contrats fonctionnels préparés, implémentation et preuves natives encore à faire. Aucun fichier du jeu, INI personnel ou code de main modifié.

## Première analyse des actions natives

Sur l'EXE sauvegardé pris en charge, le RTTI permet de retrouver les tables candidates de `ZCLGetFirearmFromHumanoidEntity`, `ZCLGetPlayerEquippedFirearmDefinitionProperties` et `ZCLRequestThrowItem`. La présence de ces classes ne prouve pas encore quelle méthode restitue l'instance équipée ni qu'un appel peut être effectué directement.

La méthode candidate `0x015E9920` de RequestThrowItem inscrit une référence d'entité dans une file native (propriétaire lu à `0x06454ED0`, vecteur +`0x870`, compteur +`0x890`, verrou +`0x1D60`). Elle ne présente pas le format objet/position de l'événement `0x19D` du spawner. Il faut donc séparer la demande de lancer d'un objet déjà équipé et la finalisation physique d'une création. Ne pas réutiliser l'une comme substitut de l'autre.

Les listes de méthodes candidates issues d'une fenêtre de table virtuelle peuvent inclure des tables voisines ; leur appartenance et leur signature doivent être confirmées avant utilisation. Désassemblage et index de recherche conservés dans le dossier d'analyse privé. Prochaine analyse : consommateur de la file RequestThrowItem et getter d'instance équipée ; aucun nouveau relevé manuel demandé pour l'instant.
