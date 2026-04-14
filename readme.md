# myTeams (Epitech) - Documentation Complète

## Sommaire
- [Introduction](#introduction)
- [Architecture du projet](#architecture-du-projet)
- [Compilation et Exécution](#compilation-et-exécution)
  - [Le Serveur](#le-serveur)
  - [Le Client](#le-client)
- [Fonctionnement du Protocole RFC](#fonctionnement-du-protocole-rfc)
- [Liste des Commandes Disponibles](#liste-des-commandes-disponibles)
  - [Général \& Authentification](#général--authentification)
  - [Messages Privés](#messages-privés)
  - [Naviguer avec /use](#naviguer-avec-use)
  - [Création, Liste et Informations](#création-liste-et-informations)
  - [Gestion des Abonnements (Teams)](#gestion-des-abonnements-teams)
- [Détails sur la base de données](#détails-sur-la-base-de-données)

---

## Introduction
*myTeams* est un projet de communication instantanée composé d'un serveur (en C) et d'un client (en C++). Inspiré en grande partie du fonctionnement d'applications comme Microsoft Teams ou Discord, il permet l'échange de messages privés entre utilisateurs inscrits et la discussion via des équipes (teams), des salons (channels), et des fils de discussion (threads).

---

## Architecture du projet
Le projet suit une organisation claire séparant la logique serveur et client :
- **`/server`** : Code source du serveur en langage C. Contient un système de *routing* de commandes, des handlers pour chaque action de l'utilisateur (auth, user, channels, thread, teams, direct_messages...). Le serveur est asynchrone (utilisation de `poll`).
- **`/client`** : Code source du client en langage C++. Fournit l'interface en ligne de commande pour parser les inputs utilisateurs, les envoyer au format RFC défini et lire les retours serveurs.
- **`/Doc`** : Contient le `RFC.md` définissant le protocole de communication avec les codes asynchrones type HTTP customisés (ex: `007 Login successful`, `394 Switched context`, etc.).
- **`/Makefile`** : Permet de compiler le client et le serveur de manière centralisée.

---

## Compilation et Exécution

### Compilation
Un Makefile à la racine permet de tout construire facilement :
```bash
make        # Compile le serveur et le client
make clean  # Supprime les fichiers objets (.o)
make fclean # Supprime les fichiers objets ET les binaires
make re     # Recompile tout depuis zéro
```

### Le Serveur
```bash
./myteams_server <port>
```
Il gère toutes les requêtes des clients, vérifie leurs autorisations, gère la persistance des données et leur notifie des évènements.

### Le Client
```bash
./myteams_cli <ip_du_serveur> <port>
```
Une fois lancé, vous pouvez entrer les différentes commandes commençant par un slash (ex: `/help`). L'utilisateur n'est temporairement pas identifié tant qu'il ne se connecte pas.

---

## Fonctionnement du Protocole RFC
Les communications Client <-> Serveur se basent sur la norme RFC (G-NWP-400) mise en place pour ce projet.  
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
  ...

---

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

---

## Détails sur la base de données
Toutes les actions majeures sont inscrites dans une base en mémoire et sauvegardée régulièrement grâce à un module de persistance (`server/include/persistence.h`). Le fichier binaire `myteams.db` est utilisé pour recharger les données (channels, users, et threads/comments) entre chaque redémarrage du serveur. Il ne faut pas l'éditer à la main au risque de corrompre l'état de l'application !
