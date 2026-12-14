# Portage décembre — jeu 1.4.0.0, beta.3

## Base et objectif

Dernière base de jeu expressément validée : v0.9.8 (main, source 6e795d12). Le candidat reprend aussi les fonctions expérimentales G1/G2/D1/D2 et les affectations manette de v0.9.9-beta.2, sans leur attribuer une validation en jeu. Branche isolée experiment/v0.9.9-dec2026-remap ; aucune promotion stable ni installation.

Objectif de beta.3/build 46 : adapter les fonctions existantes au Steam build 27254960, EXE 1.4.0.0, SHA-256 f1fea9ff7bb4f5b8e374e688b24a66cab4655e4acdc3c86bca4205e4b0c2106b. Réussite en jeu : démarrage sans crash, joueur disponible en histoire/Tac Sim, dons F3/F4 et AUTO conservés après arrivée/mort, F1 correctement réversible, puis essais expérimentaux séparés. Une compilation ou un événement publié ne suffit pas à valider ces points.

## Changements matériels vérifiés hors jeu

- PE timestamp 0x6B182F11 et taille image 0x06E89000. Nouvelles empreintes exactes exigées avant les hooks ; aucune neutralisation du contrôle de version.
- Fonctions, singleton local, registres de joueurs/objets, descripteurs de types et tables virtuelles retrouvés par correspondance d'instructions, cibles RIP/appels, RTTI et références réfléchies ; vérification indépendante des liens de pointeurs sur le PE exact.
- La ressource du DynamicGameplaySpawnerItemEntry est maintenant à +0x128 au lieu de +0x120, confirmée par le getter natif de son slot +0x168. Le lot du spawner reste à +0x38, l'état à +0x50 ; ces offsets ne sont pas décalés globalement.
- AUTO : les méthodes ordinaires/monde se trouvent désormais aux slots +0x190 et +0x1B8. La différence de 0x28 reste identique ; le hook conserve son trajet original d'appel et le registre de possession exacte, sans écrire dans une vtable ni intercepter les armes non possédées par la demande.
- Ammo : événement 0x1E8, contexte +0x215C0, vecteur +0x21660, verrou +0x24830. Ramassage instantané : événement 0xFD, contexte +0x114B8, vecteur +0x11558. Le mode instantané 2 et les règles de réception/session restent conservés.
- LTK : décision native dans R9B au lieu de DL ; instructions de forçage de trois octets et observation de seize octets. Rejeu du calcul AND et de la branche native sans supprimer les nouveaux traitements du jeu. Restauration et rollback utilisent la longueur complète de chaque instruction.
- Hook gameplay : épilogue avec pile 0xD0 au lieu de 0x100, mêmes registres non volatils. Tests CPU exécutant réellement l'assembleur et ses canaux de retour RAX/XMM0.
- Essais monde G1/G2/D1 : événement 0x1A7, contexte +0x1CEA8 et vecteur +0x1CF48 ; paquet toujours 48 octets. Lecteur 0x01B6D5B0, boucle consommateur à 0x01B62C60, traitement de propriété à 0x01749EF0, transformation à 0x007B1960. Ces chemins restent expérimentaux quant à la récupération effective de l'arme.
- D2 : producteur HumanDrop 0x024CD240 et insertion 0x01547CC0, format 20 octets maintenu. La nécessité d'un déséquipement préalable demeure une limite de l'essai ; pas de nouvelle hypothèse de réussite.

## Contrôles

Audit privé réussi sur l'EXE sauvegardé : empreinte/PE exacts, 46 contrôles de plages d'octets, huit liens de pointeurs et les deux instructions natives LTK de trois octets. Les plages peuvent se recouper intentionnellement entre contrôle principal et hook. Fichiers EXE et captures conservés hors Git.

Le contrôle de delta compare la source à beta.2 et autorise uniquement les adresses, formats/offsets démontrés et rejouages ABI décrits ici. Menu, manette, logique de session/AUTO, confirmations d'inventaire, rendu/DXGI, updater et INI par défaut conservés. Les tests de données simulées vérifient les lectures/générations et les limites ; ils ne prouvent pas le comportement en mission.

## Livraison et validation restante

ZIP installable : uniquement dxgi.dll et QProtocol.asi à la racine, aucun INI écrasé ni README distribué ; cette documentation reste dans le dépôt. Base et paquets précédents conservés pour rollback. Pas de lancement du jeu ni installation par l'agent pendant le portage.

Statut à l'ouverture de CI : PORTÉ / CONTRÔLÉ HORS JEU / EXPÉRIMENTAL ; construction et acceptation en jeu encore à confirmer. Voir evidence/dec2026/native-map-1.4.json et tools/verify_dec2026_executable.py. Le prochain essai doit d'abord contrôler les fonctions établies, avant G1/G2/D1/D2.

## Build et publication du 11 décembre

CONSTRUIT / CONTRÔLÉ / EXPÉRIMENTAL, non validé en jeu. Source gelée `38d6d57274ad08f83fbc8dad520b85a9e83b4f55`. CI complète [48746786889](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/48746786889) et publication [48747408972](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/48747408972) réussies. Les 28 contrôles exécutant les hooks gameplay/LTK, 11 contrôles du hook AUTO et les tests existants de joueur, session, inventaire, entrée, menu/INI et updater passent. Un premier passage CI a été rejeté par le contrôle du banc AUTO, dont le tableau simulé devait être agrandi pour le nouveau slot +0x1B8 ; le passage final corrige ce banc et réussit tous les contrôles.

[ZIP direct v0.9.9-beta.3](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.3/Q-Protocol_v0.9.9-beta.3.zip), 647682 octets, SHA-256 `f6df8aa4ff89184bac18803e31684ef40d02214ce3de80a4523d17b38cdb86df`. CRC, deux binaires AMD64 à la racine, empreintes et tag/source vérifiés. L'updater non modifié découvre cette bêta depuis build 45 avec l'EXE 1.4, télécharge et vérifie le ZIP publié et l'extrait uniquement dans un dossier privé. Build 46 non reproposée ; ancien EXE et canal stable excluent cette mise à jour. Main/Latest restent v0.9.8.

Attention pratique : le client natif beta.2 installé valide l'EXE avant d'initialiser son menu/updater. Il se désactive donc avec le jeu 1.4 ; le succès du probe updater ne signifie pas que ce menu ancien reste accessible. La première installation du portage doit remplacer directement dxgi.dll et QProtocol.asi, jeu fermé, en sauvegardant la paire courante et sans toucher à l'INI personnel. Aucune installation ni lancement dans cette préparation.

Le contrôle supplémentaire du PlayerSpawner confirme que les accès runtime ID +0x1A8 et identité propriétaire +0x1AC restent présents dans les méthodes correspondantes 1.4 ; ils ne sont pas décalés avec les champs du DynamicGameplaySpawnerItemEntry. Voir `evidence/dec2026/v0.9.9-beta.3-verification.json`. Suite : confirmer démarrage/readiness et dons/AUTO/F1, puis reprendre séparément les quatre méthodes expérimentales.
