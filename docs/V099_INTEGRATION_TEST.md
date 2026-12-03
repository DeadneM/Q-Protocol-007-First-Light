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

## Résultat de construction du 3 décembre

CONSTRUIT / CONTRÔLÉ / EXPÉRIMENTAL, non validé en jeu. Source gelée `5e6e10762d464820cc4fc4e75bd2a93646c3d6f7`, build complète [47134756112](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/47134756112) réussie. Publication bêta [47135234621](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/47135234621). [ZIP direct](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.1/Q-Protocol_v0.9.9-beta.1.zip), 639265 octets, SHA-256 `6f3fd59c33bf5f6dbcd06442f8d6a923d7c656bcb01f176851fe7ed25bdcaf42`.

Contrôles CPU des entrées, UI réelle Experimental, sauvegarde/relecture des nouvelles sections et conservation de l'INI existant réussis. Vérifications natives/AUTO/updater/DXGI et paquet AMD64 à deux fichiers réussis. L'updater existant découvre la bêta depuis build 43 avec beta activé, télécharge et vérifie le ZIP publié ; build 44 n'est pas reproposée et le canal stable exclut la bêta. Ce contrôle utilise la copie privée conservée de l'EXE pris en charge ; le chemin d'installation historique n'existe plus lors de cette reprise, donc la compatibilité avec une installation actuelle n'est pas établie. Aucune mise à jour des RVA ni désactivation des gardes.

Voir `evidence/v0.9.9-beta.1-verification.json`. Étape suivante : établir le consommateur natif de l'échange pour réaliser réellement dépôt/lâcher ; ne pas assimiler les commandes de diagnostic à ces fonctions.
