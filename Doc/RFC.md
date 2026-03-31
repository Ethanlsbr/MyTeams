# myTeams Referential Protocol (RFC G-NWP-400)

Welcome to the official communication standard for **myTeams** (Tek2-LYN-2025). This protocol defines how the client and server talk to each other using pop-culture-referenced status codes.

## General Message Format

### Requests (Client -> Server)
Commands are ASCII-based and start with a slash `/`. Multiple arguments must be enclosed in double quotes `"`.
**Example**: `/login "neo"`

### Replies (Server -> Client)
Every reply contains a 3-digit status code, followed by a human-readable message.
**Example**: `007 Login successful`

---

## Status Code Reference

| Code | Meaning | Reference |
| :--- | :--- | :--- |
| **`001`** | **Command Success** | *Neo* (The One - The Matrix) |
| **`007`** | **Login Authorized** | *James Bond* (Agent 007 - MI6) |
| **`067`** | **Usage / Help** | *67 67 67* (six seeeveennn) |
| **`042`** | **Special Info** | *Hitchhiker's Guide* (Answer to Life) |
| **`069`** | **Private Message Status**| *intimacy* (be mature) |
| **`221`** | **Logout Successful** | *221b Baker St* (Sherlock’s Goodbye) |
| **`404`** | **Resource Not Found** | *The Classic* (HTTP 404) |
| **`666`** | **Unauthorized / Forbidden** | *Hell* (Access Denied / Not Logged In) |
| **`911`** | **Bad Parameters** | *Emergency Service* (Bad Request syntax) |
| **`500`** | **Server Internal Error** | *Emergency Protocol* |

---

## Command Flow Examples

### 1. Simple Authentication
```text
-> /login "neo"
<- 007 Login successful

-> /logout
<- 221 Logout successful
```

### 2. Information Extraction
```text
-> /help
<- 067 Help content follows...
```

### 3. Error Handling
```text
-> /users
<- 666 Not logged in
```
