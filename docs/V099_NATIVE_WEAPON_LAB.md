# v0.9.9-beta.2 — essais natifs de dépôt et de lâcher

Base validée v0.9.8 ; commandes manette de beta.1 conservées comme intégration expérimentale, sans validation en jeu acquise. Branche experiment/v0.9.9-ground-weapons ; build interne 45. Aucun changement stable ni installation automatique.

## Objectif et critère de réussite

Permettre au mainteneur de comparer des opérations natives concrètes, et non des boutons de diagnostic sans action. Chaque clic produit au plus une création ou une demande native. Réussite en jeu : arme visible au sol, récupérable et inventaire cohérent, en histoire et Tac Sim ; absence de régression des dons instantanés et d'AUTO. Publication d'un événement, handle ou disparition d'inventaire ne prouve pas cette réussite.

## Quatre essais

- G1 : création via le spawner existant, finalisation native inchangée, puis événement de placement monde 0x19D si son objet exact peut encore être confirmé. Peut échouer lorsque la finalisation d'origine invalide l'objet ; aucun rejeu.
- G2 : même création, mais finalisation ordinaire pour cet objet expérimental exactement identifié dans sa propre tâche, puis événement 0x19D. Registre de propriété séparé d'AUTO pour éviter les collisions de tickets. Le hook et les primitives validés restent inchangés.
- D1 : sélection de l'arme équipée par la table native inventaire+E0, avec l'identifiant humanoïde issu de character+200. Présence de cette même arme exigée dans l'inventaire du runtime player courant, registre IItem et générations recoupés. Publication de l'événement monde 0x19D avec son ID courant ; aucune copie créée par le mod.
- D2 : même sélection et mêmes contrôles, puis paquet HumanDrop natif de cinq entiers dans le conteneur +8C0 du gestionnaire 0x06453D40. Format/provenance issus du producteur natif ; l'usage pour le joueur reste EXPÉRIMENTAL. Le plan IA observé exécutait TryUnequip avant Drop : ce test isolé peut donc ne rien faire. Aucun contexte IA fabriqué, aucun appel de vtable inventé, aucune simulation F.

## Analyse nouvelle et limites

L'événement 0x19D contient 48 octets : ID IItem à +0, rotation quaternion à +16, position à +32. Le constructeur du contexte 0x014A2F00 enregistre son transfert de requêtes à 0x00593EB0. Le lecteur 0x01AC4FE0 est appelé à 0x01AB937A ; la boucle de traitement à 0x01AB93C0 utilise l'ID, passe par le traitement de propriété à 0x016E7C90 et transmet rotation/position au composant monde via 0x0079EC20. Ces observations établissent un trajet natif à essayer, pas sa réussite de récupération.

Le getter étudié à 0x015C49E6 utilise la table +E0 avec l'identifiant de character+200 établi dans 0x016E6110. C'est un domaine distinct du runtime player ID. La lecture vérifie ensuite l'appartenance à ce dernier pour éviter de déposer l'arme d'un autre acteur.

Position candidate : base commune aux relevés histoire/Tac Sim, axe local +Y projeté sur le plan horizontal, distance réglable 0,5–3 m et hauteur au-dessus de l'origine de Bond 0,1–0,8 m. Rotation identité. Pas de rayon vers le sol ni test de mur : ce n'est pas encore un placement corrigé au terrain. Transformations sales, non finies ou incohérentes refusées.

## Isolation et contrôles

Activation explicite Arm native experiments, désactivée à chaque lancement. Une demande à la fois, expiration liée à session/identité, pas d'essai pendant un don en cours, délai minimal entre essais et aucun rejeu après invocation native. Les appels s'effectuent dans le tick gameplay existant. Préimages exactes supplémentaires exigées sur toutes les nouvelles routines et sites critiques ; faute native désactive les expériences pour le processus. Un crash natif reste possible dans une version expérimentale et ne peut pas être exclu par SEH.

Aucun changement des primitives de don, AUTO, sessions, ASM, DX12/DXGI, updater ou INI par défaut. Les champs expérimentaux de méthode/distance sont temporaires. INI personnel conservé. ZIP uniquement dxgi.dll et QProtocol.asi ; documentation dans le dépôt.

## Essai à faire

Onglet Experimental : activer les essais. Laisser le Q-Pistol configuré ou choisir une arme dans Discovery puis Use selected Discovery weapon. Sur terrain plat dégagé, essayer G1 une fois, fermer le menu et observer ; essayer ensuite G2 séparément. Pour D1 puis D2, tenir une arme ordinaire récupérable et observer le retrait des mains, l'inventaire, la présence au sol puis le ramassage. Ne pas enchaîner des clics pour forcer un résultat ; conserver le message et le log WORLD LAB. Comparer les munitions, la casse et les dons F3/F4/AUTO après l'essai. Ne pas utiliser une sauvegarde importante pour les premiers essais.

Statut avant CI : IMPLÉMENTÉ / EXPÉRIMENTAL, non construit ni validé en jeu à ce stade. Compatibilité limitée à l'EXE sauvegardé f92c0e8600aa3b692a437f2c0795068f509db1a73a4794b619e6d60bd5d35c43 ; installation actuelle à localiser séparément.

## Construction et publication vérifiées

CONSTRUIT / CONTRÔLÉ / EXPÉRIMENTAL, non validé en jeu. Source gelée `c6f4fc775cb47cd148604e874e664bd81d23ad6c`. Build complète [47422919066](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/47422919066) et publication [47423324184](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/47423324184) réussies. 13 contrôles CPU de lecture/possession/transformation, contrôles manette, UI réelle et persistance, invariants natifs/AUTO/ASM/GPU/updater réussis. Ces tests n'exécutent pas les nouvelles opérations dans le jeu.

[ZIP direct v0.9.9-beta.2](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.2/Q-Protocol_v0.9.9-beta.2.zip), 647701 octets, SHA-256 `40a5c69363d835be436d8b2b4a7d0c07eb1bfb4cf36ed2261c7725478cbfb03e`. CRC, deux binaires AMD64 à la racine et empreintes concordantes entre artifact et ZIP public. L'updater non modifié découvre build 45 depuis build 44 avec beta activé, vérifie le téléchargement et extrait vers un dossier privé ; build courante non reproposée et canal stable excluant cette bêta. Test effectué avec la copie conservée de l'EXE pris en charge, sans lancement ni changement de fichier du jeu. Le chemin actuel du jeu n'a pas été fourni ; aucune installation annoncée. Main et Latest restent v0.9.8.

Voir `evidence/v0.9.9-beta.2-verification.json`. Suite : essais séparés G1/G2/D1/D2, comparaison des logs WORLD LAB et du résultat réel, puis ne retenir que les méthodes acceptées par le mainteneur. D2 nécessite toujours de vérifier le rôle du déséquipement préalable.
