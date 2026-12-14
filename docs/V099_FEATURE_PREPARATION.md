> Mise à jour du 3 décembre : candidat d’intégration v0.9.9-beta.1 en cours de construction ; voir [périmètre exact](V099_INTEGRATION_TEST.md). Les constats datés ci-dessous restent historiques. Dépôt/lâcher natifs toujours incomplets.

# Préparation des trois évolutions

## Décision du 20 novembre — action native, jamais simulation de F

Le mainteneur confirme que l'échange avec une arme au sol laisse l'ancienne arme au sol et récupérable. La touche normale est F ; cette information identifie l'interaction à étudier, elle ne définit pas l'implémentation. Instruction explicite : raccorder le mod à l'action du jeu et ne pas recopier l'appui sur une touche.

Priorité d'analyse : suivre le transfert sortant de l'échange/ramassage et isoler ses préconditions. Ne pas déclencher un ramassage arbitraire ou créer une arme factice pour provoquer indirectement un lâcher. Ne pas présumer que l'action d'échange complète fonctionne sans objet entrant ; établir le sous-chemin de dépôt de l'arme actuelle.

Clavier, menu et manette doivent uniquement produire une demande sémantique commune « déposer » ou « lâcher ». Le traitement natif corrélé au joueur reste indépendant des boutons choisis. Aucune utilisation de SendInput, de touche F synthétique ou de liaison à la touche d'interaction du jeu pour réaliser ces actions.

Le mod dispose déjà du producteur de pickup natif (événement 0xF3, entrée propriétaire +0x10A68, contexte +0x109C8, mode 2), avec contrôles d'identité et d'attachement. Ce producteur n'est pas à modifier pour forcer un échange : suivre d'abord son consommateur et le traitement sortant de l'ancienne arme, en conservant le don instantané validé. Le comportement d'échange récupérable est confirmé par le mainteneur ; le contrat du sous-chemin de dépôt n'est pas encore établi dans le code.

Le suivi des références exactes au contexte de pickup mène notamment à `0x0195F210`. Cette routine compare des tailles de vecteurs et republie l'événement 0xF3 via `0x012A8A10` : elle n'est pas le consommateur d'échange. La routine `0x012A8A10` elle-même ne transfère pas l'arme ; sous verrou interne, elle inscrit le contexte dans la table propriétaire +0x238C0, indexée par numéro d'événement, et met à jour des compteurs/une borne d'événements en attente. Il faut donc suivre le drainage de cette table avant d'attribuer un traitement de dépôt à ces adresses. Désassemblages ciblés conservés dans l'analyse privée ; aucun nouveau code d'action n'est branché sur ces simples notifications.

Base : v0.9.8 validée. Branche `experiment/v0.9.9-ground-weapons`. Aucun numéro de release ni build nouvelle n'est encore livré. Les choix ci-dessous sont le contrat de préparation, pas des fonctions déjà implémentées.

## Armes devant Bond

Ajouter une action distincte « Déposer devant Bond », depuis l'arme sélectionnée au menu. Conserver le don instantané existant et les profils AUTO/F3/F4. Le placement vise un point devant le personnage courant ; sa direction est étayée par les relevés histoire/Tac Sim. La collision, les obstacles et la hauteur du sol restent à établir avec les primitives natives. Si aucun point valide n'est établi, refuser la demande plutôt que créer sous le sol ou dans un autre contexte. Voir `V099_GROUND_WEAPONS.md`.

Réussite : bonne arme visible et récupérable devant Bond, sans ajout automatique à son inventaire ; les dons existants restent instantanés.

## Lâcher une arme

Prévoir une action « Lâcher l'arme équipée », avec commande au menu et raccourci clavier réassignable, sans occuper automatiquement une touche déjà utilisée. Identifier l'instance réellement équipée et sa possession par le joueur courant. Utiliser son transfert natif vers le monde : ne pas supprimer puis recréer arbitrairement une copie dans le mod. Le moteur peut lui-même remplacer l'entité de personnage par une représentation du monde ; suivre ce transfert sans imposer un identifiant constant. Le getter d'arme équipée et le chemin natif de détachement/lâcher restent à analyser ; les noms de types repérés ne constituent pas un contrat d'appel.

Sans arme équipée, pendant un chargement ou après changement de personnage, la demande est sans effet et affiche une raison lisible. Une pression produit au plus une demande. Réussite : l'arme choisie quitte l'équipement et devient récupérable, sans duplication ; vérifier les munitions et l'état conservés, même si son identifiant natif change.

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

La routine candidate `0x015C48C0` liée à GetFirearmFromHumanoid utilise le gestionnaire d'inventaire (root +0x38), une table à +0xC80 puis une collection à +0xCD0. Une branche parcourt plusieurs entrées de 16 octets avec identifiant d'objet et filtre conditionnel. Elle ne doit donc pas être présentée comme un getter univoque de l'arme actuellement tenue. Le branchement alternatif et le filtre appelé à `0x015C46F0` restent à résoudre avant de sélectionner l'objet à lâcher. La recherche de références au champ +0x870 a également produit plusieurs candidats de consommation ; ce seul offset n'établit pas leur appartenance au gestionnaire de lancer.

## Piste prioritaire indiquée par le mainteneur

Le jeu permet déjà de jeter son arme sur un ennemi. Étudier ce chemin en priorité pour réutiliser le transfert de l'instance équipée, ses règles d'inventaire et son état, au lieu de fabriquer un mécanisme de suppression/recréation. Le rapprochement avec RequestThrowItem est une hypothèse à vérifier dans le traitement consommateur, pas une équivalence établie par son nom.

Pour l'action « lâcher », vérifier si le traitement accepte l'absence de cible, comment il choisit l'objet, la direction et l'impulsion, et s'il exige une animation ou un état de combat. Ne pas simuler une attaque ni choisir automatiquement un ennemi pour satisfaire artificiellement ces conditions. Le dépôt d'une arme nouvellement créée reste un cas distinct.

Le filtre candidat `0x015C46F0` résout un identifiant via `0x012A6320`, vérifie la génération de la référence, puis traverse un composant via `0x01619F70`. Cette chaîne fournit une piste d'identification d'instance à suivre ; elle n'autorise encore aucun nouvel appel. Les labels natifs repérés incluent aussi `ZHumanDropItem` et `ZKntCameraHumanoidGrabAndThrowTargetEntity`, sans contrat d'utilisation validé.

## Essai du lancer normal — 18 novembre

Dans le même processus et pour le même joueur, l'inventaire passe de sept à six objets : une seule identité d'arme disparaît, sans ajout. L'ancienne référence FirearmCharacter conserve d'abord son ID, puis celui-ci devient zéro et sa génération expire. Le mainteneur corrige ensuite son observation initiale : l'arme a cassé après le lancer. L'hypothèse précédente de conversion en arme récupérable au sol est donc retirée ; aucune représentation récupérable ni filiation n'est établie par cet essai. L'expiration de la référence est compatible avec la casse observée.

La file candidate RequestThrowItem à +0x870 est restée vide dans les échantillons. Ce relevé ne prouve donc pas que le lancer normal passe par cette file, et un événement consommé entre deux lectures peut avoir été manqué. Le getter candidat d'arme équipée n'a pas produit de valeur : il ne doit pas être utilisé pour un appel expérimental. Le ramassage demandé n'a pas eu lieu puisque l'arme est cassée ; aucune preuve de retour à l'inventaire ne doit être annoncée. Captures privées, aucune écriture ni commande injectée.

Décision : ne pas réutiliser tel quel le lancer offensif pour « lâcher ». Rechercher un détachement/dépôt natif qui conserve une arme récupérable, ou établir explicitement les conditions natives de casse et un trajet non offensif avant de retenir une variante. Ne pas supprimer les dégâts ou désactiver globalement la casse des armes du jeu pour contourner cette différence. Le critère reste une arme récupérable, avec son état vérifié, sans suppression/recréation arbitraire par le mod. Aucun nouveau test manuel ou build à ce stade.

## 19 novembre — pistes de détachement distinctes

Le RTTI de l'EXE sauvegardé identifie `ZCLDetachItem` (table candidate `0x02E7BF48`, slot +0x50 vers `0x015E6560`, saut vers `0x015E6CF0`) et `ZCLUnequipCurrentItem` (table candidate `0x02E869A0`, slot +0x40 vers `0x015C6A30`, saut vers `0x015C6A40`). Désassembler le code après un saut comme s'il était la suite de la méthode inclurait des routines voisines : suivre les destinations effectives avant toute attribution.

`ZHumanDropItem` est bien présent dans le RTTI, avec le nom qualifié `Gameplay::PrimitiveTasks::ZHumanDropItem` ; sa recherche initiale sous un nom non qualifié avait échoué. Ces trois pistes sont distinctes de RequestThrowItem. Aucune n'est encore validée comme dépôt récupérable, et retirer l'arme des mains ne prouve pas son retrait de l'inventaire ni son placement au sol. Analyse privée des méthodes conservée ; aucun appel ajouté au mod.

La fonction partagée `0x0160DB60`, appelée avec des conteneurs différents par les routines candidates Detach/Unequip, recherche une référence dans une liste paginée, décale les éléments pour l'en retirer et libère une entrée devenue vide. Cette portion est une suppression de référence dans un conteneur ; ce n'est pas une preuve de déplacement physique d'une arme. Les champs +0x58 / +0x2A sont ensuite remis à leur valeur invalide dans les appelants. Il faut identifier le rôle des slots virtuels et des inscriptions correspondantes avant de considérer ces méthodes comme des commandes de jeu ; elles pourraient notamment retirer un abonnement. Aucun appel de dépôt ne sera déduit du seul nom de classe ou de cette suppression.

`Gameplay::PrimitiveTasks::ZHumanDropItem` apporte un chemin plus concret : sa méthode `0x02439780` soumet un paquet de cinq entiers via `0x014F06F0` au gestionnaire global `0x06453D40`, conteneur +0x8C0, puis conserve un handle à task+0x1C. Sa méthode `0x024397F0` lit un état dans la table +0x900. Cette tâche est donc distincte de la file RequestThrowItem précédemment observée. [Structure relevée hors jeu](../evidence/nov2026/v099-human-drop-task.json).

Les valeurs du paquet proviennent de task+0x08, +0x0C et +0x18, avec une constante initiale et une valeur globale finale. Leur signification et le traitement consommateur restent à établir : ne pas assimiler arbitrairement ces champs à playerId/itemId ni appliquer les codes d'état à la réussite d'un dépôt récupérable. Prochaine cible précise : construction de cette tâche et consommateur du conteneur +0x8C0. Aucun nouvel appel natif ajouté.

Trois références exactes à la table virtuelle HumanDropItem sont retrouvées dans le code : `0x01F6A92B`, `0x021B9FB1`, `0x0223FE1B`. Le premier producteur remonte à `0x01F6A810` en suivant les informations d'unwind chaînées. Il construit d'abord une tâche de 0x30 octets dont la table `0x02F73040` est identifiée par RTTI comme `Gameplay::PrimitiveTasks::ZHumanTryUnequipItem`, puis une HumanDropItem de 0x20 octets dans la même liste. Appeler le dépôt seul ignorerait donc une étape du plan natif observé.

Dans ce producteur, les deux tâches reçoivent la même valeur d'acteur issue de R9D à +0x08 et la même valeur d'objet à +0x18, lue dans un état du contexte (+0xD0 puis +0x422), après vérification d'un indicateur et d'une collection. HumanDropItem initialise +0x0C et +0x10 à zéro. Ces provenances sont établies ; leur correspondance avec les identifiants du personnage joueur reste à vérifier. Ne pas recopier la structure brute d'un contexte IA ni assimiler R9D au runtime player ID du mod. La suite doit suivre le producteur et le planificateur, ainsi que l'achèvement de TryUnequipItem, avant d'intégrer ce trajet.
