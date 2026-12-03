# v0.9.9-beta.1 â€” intÃ©gration expÃ©rimentale

Base expressÃ©ment validÃ©e : v0.9.8, source 6e795d12a2ca4183dca5a69d49cebd2a9bc0954f. Branche experiment/v0.9.9-ground-weapons ; aucune promotion stable.

## Objectif et critÃ¨re de rÃ©ussite

Construire un candidat installable rÃ©unissant le routage des commandes manette et les points d'entrÃ©e des futures actions au sol/lÃ¢cher. RÃ©ussite de cette Ã©tape : compilation et contrÃ´les automatisÃ©s, affectations persistantes simples/combinÃ©es, aucune modification des primitives natives validÃ©es. Cela ne satisfait pas encore l'objectif final des deux actions natives.

## Disponible dans ce candidat

Onglet Experimental : activation manette optionnelle (dÃ©sactivÃ©e par dÃ©faut), index XInput 0 Ã  3, affectations par action, bouton simple ou modificateur maintenu. Les actions existantes utilisent leur chemin sÃ©mantique habituel, sans simulation clavier. Utiliser Save controller settings pour sauvegarder ces nouvelles sections ; les rÃ©glages personnels existants sont conservÃ©s. Une manette exposÃ©e via XInput est nÃ©cessaire. Le jeu reÃ§oit toujours ses propres entrÃ©es.

Le bouton principal dÃ©clenche une seule fois ; une combinaison valide prime sur le bouton simple. Les affectations exactement identiques sont refusÃ©es. Connexion/reconnexion et activation ne rejouent pas un bouton dÃ©jÃ  maintenu. Les commandes de jeu sont ignorÃ©es pendant l'affichage du menu ou sans joueur prÃªt ; le raccourci de menu reste disponible. Les contrÃ´les clavier et AUTO existants restent en place.

## Incomplet : pas de crÃ©ation au sol ni de lÃ¢cher

Les boutons Test ground request et Test drop request vÃ©rifient seulement l'acheminement et affichent explicitement que le traitement natif est indisponible. Ils ne crÃ©ent, ne suppriment et ne dÃ©placent aucune arme. Les affectations manette correspondantes ont cette mÃªme limite. Aucun appui F n'est simulÃ©. Le consommateur natif de l'Ã©change et les contrats de possession/identitÃ© doivent encore Ãªtre Ã©tablis avant raccordement.

## Validation restant Ã  faire

Tester en histoire et Tac Sim : connexion, maintien, reconnexion, simple/combinaison, sauvegarde/rechargement, commandes manuelles et AUTO aprÃ¨s arrivÃ©e/mort. Aucun rÃ©sultat de jeu n'est encore acquis pour cette version. Les tests CPU et le smoke test du menu ne constituent pas une validation en jeu.

## Livraison et retour arriÃ¨re

ZIP : dxgi.dll et QProtocol.asi seulement, Ã  la racine ; documentation sur GitHub, aucun INI distribuÃ©. Garder la paire validÃ©e et l'INI personnel avant tout essai. CompatibilitÃ© EXE et vÃ©rifications natives conservÃ©es : aucune adaptation aveugle Ã  une nouvelle mise Ã  jour. Pas d'installation ni lancement automatique pendant cette prÃ©paration.

## Résultat de construction du 3 décembre

CONSTRUIT / CONTRÔLÉ / EXPÉRIMENTAL, non validé en jeu. Source gelée `5e6e10762d464820cc4fc4e75bd2a93646c3d6f7`, build complète [47134756112](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/47134756112) réussie. Publication bêta [47135234621](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/47135234621). [ZIP direct](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.1/Q-Protocol_v0.9.9-beta.1.zip), 639265 octets, SHA-256 `6f3fd59c33bf5f6dbcd06442f8d6a923d7c656bcb01f176851fe7ed25bdcaf42`.

Contrôles CPU des entrées, UI réelle Experimental, sauvegarde/relecture des nouvelles sections et conservation de l'INI existant réussis. Vérifications natives/AUTO/updater/DXGI et paquet AMD64 à deux fichiers réussis. L'updater existant découvre la bêta depuis build 43 avec beta activé, télécharge et vérifie le ZIP publié ; build 44 n'est pas reproposée et le canal stable exclut la bêta. Ce contrôle utilise la copie privée conservée de l'EXE pris en charge ; le chemin d'installation historique n'existe plus lors de cette reprise, donc la compatibilité avec une installation actuelle n'est pas établie. Aucune mise à jour des RVA ni désactivation des gardes.

Voir `evidence/v0.9.9-beta.1-verification.json`. Étape suivante : établir le consommateur natif de l'échange pour réaliser réellement dépôt/lâcher ; ne pas assimiler les commandes de diagnostic à ces fonctions.
