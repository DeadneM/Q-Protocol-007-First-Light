# v0.9.9-beta.1 — intégration expérimentale

Base expressément validée : v0.9.8, source 6e795d12a2ca4183dca5a69d49cebd2a9bc0954f. Branche experiment/v0.9.9-ground-weapons ; aucune promotion stable.

## Objectif et critère de réussite

Construire un candidat installable réunissant le routage des commandes manette et les points d'entrée des futures actions au sol/lâcher. Réussite de cette étape : compilation et contrôles automatisés, affectations persistantes simples/combinées, aucune modification des primitives natives validées. Cela ne satisfait pas encore l'objectif final des deux actions natives.

## Disponible dans ce candidat

Onglet Experimental : activation manette optionnelle (désactivée par défaut), index XInput 0 à 3, affectations par action, bouton simple ou modificateur maintenu. Les actions existantes utilisent leur chemin sémantique habituel, sans simulation clavier. Utiliser Save controller settings pour sauvegarder ces nouvelles sections ; les réglages personnels existants sont conservés. Une manette exposée via XInput est nécessaire. Le jeu reçoit toujours ses propres entrées.

Le bouton principal déclenche une seule fois ; une combinaison valide prime sur le bouton simple. Les affectations exactement identiques sont refusées. Connexion/reconnexion et activation ne rejouent pas un bouton déjà maintenu. Les commandes de jeu sont ignorées pendant l'affichage du menu ou sans joueur prêt ; le raccourci de menu reste disponible. Les contrôles clavier et AUTO existants restent en place.

## Incomplet : pas de création au sol ni de lâcher

Les boutons Test ground request et Test drop request vérifient seulement l'acheminement et affichent explicitement que le traitement natif est indisponible. Ils ne créent, ne suppriment et ne déplacent aucune arme. Les affectations manette correspondantes ont cette même limite. Aucun appui F n'est simulé. Le consommateur natif de l'échange et les contrats de possession/identité doivent encore être établis avant raccordement.

## Validation restant à faire

Tester en histoire et Tac Sim : connexion, maintien, reconnexion, simple/combinaison, sauvegarde/rechargement, commandes manuelles et AUTO après arrivée/mort. Aucun résultat de jeu n'est encore acquis pour cette version. Les tests CPU et le smoke test du menu ne constituent pas une validation en jeu.

## Livraison et retour arrière

ZIP : dxgi.dll et QProtocol.asi seulement, à la racine ; documentation sur GitHub, aucun INI distribué. Garder la paire validée et l'INI personnel avant tout essai. Compatibilité EXE et vérifications natives conservées : aucune adaptation aveugle à une nouvelle mise à jour. Pas d'installation ni lancement automatique pendant cette préparation.
