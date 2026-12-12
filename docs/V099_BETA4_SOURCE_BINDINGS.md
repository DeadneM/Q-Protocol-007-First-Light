# v0.9.9-beta.4 — sources d'armes en 1.4

Base fonctionnelle acceptée : v0.9.8 sur l'ancien jeu. Candidat installé précédent : beta.3, source 38d6d57, portage 1.4. Le mainteneur confirme F1 et le menu, mais les autres fonctions ne donnent pas le résultat attendu. Le journal beta.3 confirme PLAYER PLAYABLE ; les demandes d'armes échouent avant tout spawn natif : 41 entrées RID, 42 spawners, zéro graphe lié. Il ne faut donc pas forcer PLAYER READY ni remplacer les IDs d'armes au hasard.

## Erreur et correction

Le portage beta.3 a conservé la lecture historique du vecteur spawner+0x18/+0x20 comme références de 16 octets. La boucle native 1.4 parcourt des liaisons de 24 octets : référence et génération dans les 16 premiers, composant typé en cache à +0x10. Sa vérification de cache est à 0x01843ADD, son utilisation à 0x01843B31 et son incrément de 0x18 à 0x01843DDC. Une liste d'une seule source occupe 24 octets et était rejetée par le test historique de divisibilité par 16.

Le nouveau lecteur suit le format natif, vérifie génération et vtable du composant attendu, puis relit la liaison et les bornes pour rejeter les changements pendant l'observation. Il ne confond pas reference.pointer et le composant en cache, et n'emploie pas le premier comme fallback si le cache manque. Les sources sont reliées au RID déjà découvert à +0x128 ; aucun ID de profil n'est remplacé. Deux empreintes exactes supplémentaires protègent cette structure native.

Le suivi de création demeure séparé : le lot natif à spawner+0x38 reste fait d'enregistrements de 56 octets. Le producteur 1.4 place sa référence source typée dans cet enregistrement, et ne copie pas directement les 24 octets de la liste de configuration. CaptureSpawnToken et le registre AUTO ne sont donc pas convertis arbitrairement en 24 octets.

## Objectif de cette build

Rétablir les liens de sources afin que les commandes manuelles et AUTO atteignent leurs primitives existantes. Critère en jeu : un nombre non nul de graphes cohérents, création/réception effective des trois armes du profil par F3 et AUTO, Q-Pistol silencieux compris, puis vérification F4 et F1/menu. Ce résultat n'est pas établi par la seule réussite du scanner ou des tests CPU. Garder histoire et Tac Sim comme validations distinctes, et traiter l'ammunition ainsi que le laboratoire G1/G2/D1/D2 séparément.

Les hooks ASM validés en CPU, le joueur/session, les primitives natives de création/ramassage, les bornes des demandes, le rendu, le menu, les affectations manette, l'updater et l'INI par défaut restent inchangés. Scope séparé tools/verify_dec2026_graph_scope.py ; contrôle privé sur le même EXE 1.4 avec 48 plages d'octets et huit liens de pointeurs. Les tests de données simulées incluent une vraie liaison de 24 octets dont le composant diffère de la référence brute, ainsi que les générations périmées, types incorrects et changements pendant lecture.

Statut avant CI : CORRECTION IMPLÉMENTÉE / EXPÉRIMENTAL, non validée en jeu. Build interne 47, branche experiment/v0.9.9-dec2026-remap. Paquet uniquement dxgi.dll et QProtocol.asi ; documentation sur GitHub, INI personnel conservé et paire beta.3 sauvegardable avant installation. Aucun lancement par l'agent.

## Mise à jour Steam 27297822

Le mainteneur signale une autre mise à jour avant l'installation du premier candidat beta.4. À sa demande, seule la copie EXE pré-mise à jour a été gardée pour cette opération ; aucune copie supplémentaire de mod/config n'est retenue dans ce point de sauvegarde. Le nouveau fichier reste en version 1.4.0.0, mais son SHA-256 est `1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25`, timestamp `0x6B1AE522`, Steam build 27297822. La comparaison est effectuée contre la copie EXE précédente, sans lancer ni modifier le jeu.

La compilation candidate build 47 pour Steam 27254960 avait réussi, mais n'a été ni publiée ni installée. Le candidat destiné au test reste donc nommé v0.9.9-beta.4, avec build interne 48 et compatibilité restreinte au nouvel EXE. Le correctif des sources 24 octets est conservé sans le présenter comme accepté en jeu.

Le portage additionnel compare les instructions en n'autorisant que les déplacements RIP et les cibles de branches/appels relatifs, avec identité RTTI et références réfléchies contrôlées. L'intégralité de la fonction gameplay correspondante, et pas seulement un épilogue commun, est recoupée. Les adresses des hooks, des singletons, des types et des registres sont révisées ; aucun nouveau changement de structure, de registre d'argument ou de pile n'est établi dans les trajets concernés. Les rejouages ASM, le lecteur de sources, les sessions/AUTO et le reste de l'interface sont conservés.

Audit privé sur l'EXE exact : 48 contrôles de plages, huit liens de pointeurs et les instructions de forçage LTK passent. Voir `evidence/dec2026/native-map-1.4.27297822.json`, `tools/verify_dec2026_hotfix_scope.py` et `tools/verify_dec2026_executable.py`. La validation en jeu doit reprendre sur cette nouvelle empreinte : les confirmations antérieures F1/menu ne constituent pas une acceptation de ce nouveau patch.

## 2026-12-12 — beta.4 build 48 published and installation verified

CONSTRUIT / CONTROLE / EXPERIMENTAL, not gameplay validated. Accepted behavior base remains v0.9.8. Candidate source b5048bf4e35a08712b1fe0e086ccafbaefde4e6a, branch experiment/v0.9.9-dec2026-remap. Full build 48817896600 and publication 48818659305 succeeded. Public package and actual updater download/extraction verified; stable Latest remains v0.9.8. Two-file root ZIP: 649712 bytes, SHA-256 45430f0f546917c278462c6434e50eb2e50dc593b4d544ef2d878b399636758f.

Installation receipt and independent installed hashes confirm build 48 on Steam 27297822 / EXE 1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25. Personal INI remains byte-identical. Existing beta.3 ZIP supplies rollback; no additional mod/config backup was made. No game launch by the agent. Existing journal belongs to beta.3, not beta.4.

Next test: load a controllable mission without F3/F4 and observe AUTO; if absent, press F3 once and report received weapons, including silenced Q-Pistol. Then check F4 and F1/menu. Story and Tac Sim remain separate gameplay checks. Native creation/session/AUTO logic and compatibility gates preserved; lab G1/G2/D1/D2 remains experimental. See evidence/dec2026/v0.9.9-beta.4-verification.json.

