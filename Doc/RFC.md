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
| **`007`** | **Login Authorized** | *James Bond* (007 - MI6) |
| **`042`** | **Information / Info** | *H2G2* (Answer to Life) |
| **`067`** | **Usage / Help** | *67 67 67* (six seeeveen)|
| **`069`** | **Private Message Status**| *intimacy* |
| **`221`** | **Logout Successful** | *221b Baker St* (Sherlock) |
| **`300`** | **Subscription Success** | *300* (THIS IS SPARTA!) |
| **`394`** | **Context Switched** | *Harry Potter 3* (Turn to page 394) |
| **`777`** | **Resource Created** | *Jackpot* (Slot Machine) |
| **`404`** | **Resource Not Found** | *The Classic* (HTTP 404) |
| **`666`** | **Unauthorized / Forbidden** | *Hell* (Access Denied) |
| **`911`** | **Bad Parameters** | *Emergency Service* |
| **`500`** | **Server Internal Error** | *Emergency Protocol* |

---

## Command Flow Examples

### 1. Simple Authentication
```text
-> /login "neo"
<- 007 Login successful
```

### 4. Changing Context
```text
-> /use "team_uuid"
<- 394 Switched context
```

### 5. Creating Resources
```text
-> /create "My Team" "Description"
<- 777 Team created
```
