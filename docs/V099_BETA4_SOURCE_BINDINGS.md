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
