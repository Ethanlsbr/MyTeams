# myTeams Bonus UI

Cyber-style bonus interface inspired by eDEX-like dashboards.

## Features

- TCP bridge to the existing `myteams_server`
- Real-time command stream
- Users panel (online/offline)
- Teams panel (created/listed teams)
- Command input for protocol commands (`/login`, `/create`, `/list`, ...)

## Run

From project root:

```bash
cd bonus
npm install
npm start
```

Open: `http://localhost:4242`

Default target is `127.0.0.1:8080`, change host/port in the UI if needed.

## Environment

- `UI_PORT` (default `4242`)
- `TEAMS_HOST` (default `127.0.0.1`)
- `TEAMS_PORT` (default `8080`)

Example:

```bash
UI_PORT=4343 TEAMS_PORT=9090 npm start
```
