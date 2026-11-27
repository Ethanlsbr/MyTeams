# myTeams Bonus UI

Cyber-style bonus interface inspired by eDEX-like dashboards.

## Features

- TCP bridge to the existing `myteams_server`
- Real-time command stream
- Users panel (online/offline)
- Teams panel (created/listed teams)
- Command input for protocol commands (`/login`, `/create`, `/list`, ...)

## Run

Build the project first (`make` at the repository root), then:

```bash
cd bonus
npm install
npm start
```

Open: `http://localhost:4242`

> [!NOTE]
> On startup, the UI **launches `myteams_server` itself** in a new terminal window (`xterm`, `xfce4-terminal` or `konsole`, the first one found), from the repository root and on port `TEAMS_PORT` (`8080` by default). The server's `myteams.db` therefore lives at the repository root.
>
> If you prefer to run the server yourself, start it on the same port: `./myteams_server 8080` (or set `TEAMS_PORT` to match). You can also change host/port in the UI.

## Environment

- `UI_PORT` (default `4242`)
- `TEAMS_HOST` (default `127.0.0.1`)
- `TEAMS_PORT` (default `8080`)

Example:

```bash
UI_PORT=4343 TEAMS_PORT=9090 npm start
```
