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
