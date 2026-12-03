> Mise à jour du 3 décembre : candidat d’intégration v0.9.9-beta.1 en cours de construction ; voir [périmètre exact](V099_INTEGRATION_TEST.md). Les constats datés ci-dessous restent historiques. Dépôt/lâcher natifs toujours incomplets.

# Armes au sol devant Bond — préparation

Reprise du 18 novembre 2026. Base validée : v0.9.8, source stable `6e795d12a2ca4183dca5a69d49cebd2a9bc0954f`, documentation main `2e714c9`. Branche isolée : `experiment/v0.9.9-ground-weapons`. Ce nom réserve une expérimentation ; aucune version v0.9.9 n'est encore construite ni publiée.

L'exécutable installé conserve l'empreinte prise en charge : `f92c0e8600aa3b692a437f2c0795068f509db1a73a4794b619e6d60bd5d35c43`.

Objectif : une action distincte crée une arme récupérable au sol devant le personnage courant. Le don instantané AUTO/F3/F4 validé reste la référence à préserver. Le raccourci pour lâcher une arme et les keybinds manette restent les deux étapes suivantes du TODO.

Critère de réussite de la future candidate : l'arme demandée apparaît devant Bond, reste dans le monde et peut être ramassée ; aucun objet n'est créé pour une demande périmée ou un autre personnage. Vérifier ensuite le don instantané existant. Aucun succès ne sera déduit de la seule publication d'un événement natif.

Le chemin existant `PublishPickupGameplayThread` utilise le mode natif 2 pour rattacher l'objet à l'inventaire. Le supprimer seul ne constitue pas un placement au sol : les premières créations des sources AUTO ont justement disparu dans les essais antérieurs.

La finalisation native à EXE+`0x016B93A0` publie l'événement `0x19D` avec l'identité de l'objet et des données de transformation, via le vecteur propriétaire +`0x1C458` et le contexte +`0x1C3B8`. C'est une piste issue du code étudié, pas encore un contrat validé de dépôt devant Bond. Il faut établir la transformation du personnage, les paramètres et le traitement consommateur avant tout appel nouveau. Ne pas réutiliser les coordonnées des sources de mission ni supposer les axes de leur matrice applicables au personnage.

Prochaine preuve : relevé ciblé en lecture seule du personnage contrôlable et comparaison avec les getters de transformation natifs. Aucun nouveau hook, appel natif, fichier installé ou changement d'INI dans cette préparation. Statut : ANALYSE ; pas de build à installer.

## Comparaison lobby Tac Sim / mission histoire

Les deux relevés du 18 novembre utilisent le même EXE pris en charge et trois lectures par contexte. La référence du personnage est stable dans chaque relevé ; les identités des deux personnages diffèrent comme attendu entre sessions. Les données du composant à +0x40 présentent dans les deux modes neuf flottants formant une base orthonormée, suivis de trois coordonnées finies à +0x64. Les flags lus à +0x8C valent 81 dans les deux relevés. Cela établit une structure candidate commune, sans encore prouver son espace local/monde ou le sens de l'axe avant.

Les coordonnées et orientations diffèrent entre les lieux ; aucune adresse de personnage ou coordonnée de mission ne sera conservée dans le code. Les captures brutes restent privées. Un déplacement contrôlé en histoire est demandé pour vérifier la variation des coordonnées et identifier l'axe avant avant toute création d'objet.

Le relevé après déplacement conserve le même personnage et le même propriétaire. La variation horizontale est alignée à plus de 99,99 % avec la deuxième ligne de la base après déplacement (axe +Y local), tandis que son alignement avec la première est proche de zéro. Une variation verticale existe aussi : elle ne doit pas être confondue avec la direction avant. Ce relevé soutient l'emploi de la deuxième ligne pour placer un candidat devant Bond. La hauteur du sol et la visibilité du point doivent encore être traitées ; un simple décalage vertical ne constitue pas une détection du sol.

Les relevés utiles sont terminés ; aucune nouvelle manipulation du joueur n'est nécessaire à ce stade. Prochaine étape hors jeu : établir le format exact et le consommateur de l'événement natif de placement/lancer, puis préparer un trajet distinct du don instantané. Les données de transformation candidates ne suffisent pas à autoriser un appel natif nouveau. Main et l'installation restent inchangés.
