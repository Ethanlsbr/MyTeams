# myTeams

![C](https://img.shields.io/badge/server-C-00599C?logo=c&logoColor=white)
![C++](https://img.shields.io/badge/client-C%2B%2B20-00599C?logo=cplusplus&logoColor=white)
![Node.js](https://img.shields.io/badge/bonus-Node.js-339933?logo=nodedotjs&logoColor=white)
[![License](https://img.shields.io/badge/license-attribution-blue)](LICENSE.md)

Messagerie instantanée en ligne de commande, façon Microsoft Teams / Discord : un **serveur en C** (multiplexé avec `poll`) et un **client en C++**. Messages privés entre utilisateurs, et discussions organisées en **teams → channels → threads → commentaires**.

> [!WARNING]
> Projet réalisé dans le cadre d'Epitech (G-NWP-400). **Ne copie pas ce code tel quel** pour ton propre projet : ça ne t'apprendra rien, et c'est toi qui seras pénalisé. Sers-t'en plutôt pour comprendre et comparer.

![Client en terminal](Doc/screenshots/cli.png)

## Architecture

| Dossier | Contenu |
| ------- | ------- |
| [`server/`](server/) | Serveur C : routing des commandes, handlers (auth, users, teams, channels, threads, messages privés), persistance |
| [`client/`](client/) | Client C++ : parsing des commandes, envoi au format RFC, affichage des réponses |
| [`libs/myteams/`](libs/myteams/) | `libmyteams.so`, la lib de logging fournie par le sujet |
| [`Doc/RFC.md`](Doc/RFC.md) | Protocole client ⇄ serveur |
| [`tests/`](tests/) | Tests unitaires (Criterion) et scripts de tests end-to-end |
| [`bonus/`](bonus/) | Interface web (Node.js) branchée sur le serveur |

## Prérequis

- `gcc` et `g++` (C++20), `make`
- `libuuid` (en-têtes de dev)
- [Criterion](https://github.com/Snaipe/Criterion), uniquement pour les tests unitaires
- Node.js ≥ 18, uniquement pour l'interface web bonus

```bash
# Debian / Ubuntu
sudo apt install build-essential uuid-dev libcriterion-dev nodejs npm
# Arch Linux
sudo pacman -S base-devel util-linux-libs criterion nodejs npm
```

## Compilation

```bash
make        # Compile le serveur et le client
make clean  # Supprime les fichiers objets
make fclean # Supprime les fichiers objets et les binaires
make re     # Recompile tout depuis zéro
```

## Lancement

```bash
./myteams_server <port>
./myteams_cli <ip_du_serveur> <port>
```

Exemple : `./myteams_server 4242` dans un terminal, puis `./myteams_cli 127.0.0.1 4242` dans un autre. Tape `/help` pour la liste des commandes.

> [!NOTE]
> Les binaires trouvent `libmyteams.so` tout seuls tant qu'ils restent à la racine du repo (`rpath` relatif). Si tu les déplaces, indique où est la lib :
> ```bash
> export LD_LIBRARY_PATH=/chemin/vers/le/repo/libs/myteams
> ```

## Tests

```bash
make -C tests run        # Tests unitaires (Criterion)
make -C tests coverage   # Idem + couverture (nécessite gcovr)
./tests/scripts/test_e2e.sh   # Scénarios end-to-end client/serveur
```

> [!NOTE]
> Les scripts de `tests/scripts/` lancent `./myteams_server` et `./myteams_cli` : exécute-les **depuis la racine du repo**, après `make`.

## Interface web (bonus)

![Interface web bonus](Doc/screenshots/bonus_ui.jpg)

Une interface web qui se connecte au serveur et affiche en direct utilisateurs, teams et flux de commandes. Installation et lancement : voir [`bonus/README.md`](bonus/README.md).

## Protocole

Les communications client ⇄ serveur suivent le protocole décrit dans [`Doc/RFC.md`](Doc/RFC.md).

- **Requête** : `/<commande> "argument1" "argument2"`
- **Réponse** : Codes sémantiques à 3 chiffres avec références pop-culture :
  - `007` - Login Authorized
  - `221` - Logout Successful
  - `300` - Subscription Success
  - `394` - Context Switched (Harry Potter)
  - `777` - Resource Created
  - `404` - Resource Not Found
  - `666` - Unauthorized
  - `911` - Bad Parameters
  - … (liste complète dans [`Doc/RFC.md`](Doc/RFC.md))

## Liste des Commandes Disponibles

Toutes les chaînes de caractères (noms, descriptions, messages) doivent être passées entre guillemets `""` pour respecter le parsing strict du protocole.

### Général & Authentification

| Commande | Explication |
|----------|-------------|
| `/help` | Affiche l'aide et la liste des commandes disponibles. |
| `/login ["user_name"]` | Connecte l'utilisateur au serveur avec le pseudonyme donné. Crée l'utilisateur en base de données s'il n'existe pas. |
| `/logout` | Déconnecte l'utilisateur de manière propre. |

### Messages Privés

| Commande | Explication |
|----------|-------------|
| `/users` | Liste tous les utilisateurs qui existent en base de données sur ce serveur. |
| `/user ["user_uuid"]` | Affiche les détails (UUID, nom, et statut actuel) d'un utilisateur spécifique. |
| `/send ["user_uuid"] ["message_body"]` | Envoie un message privé à un utilisateur spécifique. |
| `/messages ["user_uuid"]` | Affiche l'historique de discussion que vous avez eu avec cet utilisateur spécifique. |

### Naviguer avec `/use`
La structure du serveur se repose sur du *Context Switching* : en fonction de l'endroit où vous vous trouvez logiquement (Global, dans une équipe, dans un channel, ou un thread précis), les commandes `/create`, `/list` et `/info` ont un autre comportement.

| Commande | Explication |
|----------|-------------|
| `/use` | Vous ramène au contexte Global (sans focus d'UUID particulier). |
| `/use ["team_uuid"]` | Vous positionne dans le focus de l'équipe donnée. |
| `/use ["team_uuid"] ["channel_uuid"]` | Focus sur le channel de l'équipe donnée. |
| `/use ["team_uuid"] ["channel_uuid"] ["thread_uuid"]` | Focus sur un fil de compte en particulier. |

### Création, Liste et Informations

Les actions ci-dessous dépendent entièrement de votre position/focus configuré avec `/use`.

- **`/create`** :
  - **Global** : `/create ["team_name"] ["team_description"]` => Crée une nouvelle équipe.
  - **Dans une Equipe** : `/create ["channel_name"] ["channel_description"]` => Crée un nouveau channel dans cette équipe.
  - **Dans un Channel** : `/create ["thread_title"] ["thread_message"]` => Crée un nouveau fil de discussion avec un message de départ.
  - **Dans un Thread** : `/create ["comment_body"]` => Ajoute une réponse/commentaire au fil de discussion.

- **`/list`** :
  - **Global** : Liste toutes les équipes existantes.
  - **Dans une Equipe** : Liste tous les channels de cette équipe.
  - **Dans un Channel** : Liste tous les threads associés.
  - **Dans un Thread** : Liste toutes les réponses à ce thread actuel.

- **`/info`** :
  - **Global** : Affiche les infos relatives à l'utilisateur actuellement connecté (vous).
  - **Dans une Equipe** : Affiche les informations de l'équipe sélectionnée.
  - **Dans un Channel** : Affiche les informations du channel sélectionné.
  - **Dans un Thread** : Affiche les informations concernant le thread actuel.

### Gestion des Abonnements (Teams)

| Commande | Explication |
|----------|-------------|
| `/subscribe ["team_uuid"]` | Vous abonne à une équipe spécifique. Indispensable pour en recevoir le contenu ou interagir dessus. |
| `/subscribed` | Sans paramètre : Liste toutes les équipes auxquelles VOUS êtes abonnés. |
| `/subscribed ["team_uuid"]` | Avec paramètre : Liste tous les utilisateurs qui sont abonnés à l'équipe donnée. |
| `/unsubscribe ["team_uuid"]` | Vous désabonne d'une équipe. |

## Base de données

Les données (utilisateurs, teams, channels, threads, commentaires, messages privés et abonnements) vivent en mémoire et sont écrites dans `myteams.db`, dans le dossier depuis lequel le serveur est lancé, **à l'arrêt du serveur** (`Ctrl+C` ou `SIGTERM`). Elles sont rechargées au démarrage suivant.

> [!WARNING]
> Un arrêt brutal (`kill -9`, crash) perd tout ce qui a été fait depuis le dernier démarrage. N'édite pas `myteams.db` à la main : c'est un fichier binaire, tu risques de corrompre les données.

## Contributeurs

- Ethan Lesobre — [@Ethanlsbr](https://github.com/Ethanlsbr)
- Léonard Leroy — [@LeonardLeroy](https://github.com/LeonardLeroy)

## Licence

Réutilisable librement, y compris commercialement, à condition de créditer « Xeuveusk ». Voir [LICENSE.md](LICENSE.md).
