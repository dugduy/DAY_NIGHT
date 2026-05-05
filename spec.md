
# ⚙️ DAY_NIGHT — BACKEND SPEC (REFACTORED)

## 1. Architecture

```
Filter
Controller
↓
Service
↓
Repository

```

---

## 2. Core Principles

- Service KHÔNG biết về network (HTTP / WebSocket)
- Mọi giao tiếp realtime phải đi qua AccountConnectionService
- Quan hệ user ↔ room là persistent (DB), không phải runtime
- Chat là global stream, room chỉ là metadata phân loại

---

## 3. Service Graph

```
AuthService (alone)

ChatService
├── AccountManagementService
└── AccountConnectionService
```

---

## 4. Service Responsibilities

### 4.1 Controller Layer
- nhớ gắn AuthFilter nếu cần username ở request (tùy endpoint)

#### HTTP Controller
- Parse request
- Validate input
- Gọi service
- Trả response

#### WebSocket Controller

- Authenticated connection
- Register / unregister connection vào AccountConnectionService
- KHÔNG xử lý business logic

---

### 4.2 ChatService

#### Responsibilities:

- Xử lý logic gửi message
- Gắn metadata (roomId, sender, timestamp...)
- Lưu message qua Repository
- Xác định danh sách user nhận message
- Gọi AccountConnectionService để:
  - gửi realtime
  - push notification nếu offline

#### Không được làm:

- Không giữ connection
- Không gọi WebSocket trực tiếp

---

### 4.3 AccountManagementService

#### Responsibilities:

- Quản lý user
- Quản lý membership (user ↔ room)
- Query danh sách user theo room

---

### 4.4 AccountConnectionService

#### Responsibilities:

- Quản lý map:
```

username -> set<connection>

```
- Thread-safe toàn bộ

#### Exposed Operations:

- RegisterConnection(username, conn)
- RemoveConnection(username, conn)
- RemoveAllConnections(username)

- SendToUser(username, payload)
- BroadcastToUsers(userList, payload)

- PushNotification(username, payload)

- IsUserOnline(username)

#### Behavior:

- Nếu user online → gửi trực tiếp qua WS
- Nếu offline → buffer notification

---

### 4.5 Repository Layer

- Chỉ làm việc với DB
- Không chứa business logic

## ➕ 4.6 AuthService (Plugin, leaf service)

### Nature

* Là **drogon plugin**
* Được inject toàn cục (qua `app().getPlugin<AuthService>()`)
* Không phụ thuộc Controller hay WS
* Là **entry point cho authentication + session**

---

### Responsibilities

* Xác thực user (login)
* Sinh & quản lý **token (session-based)**
* Resolve `username` từ token
* Quản lý lifecycle của session:

  * tạo
  * invalidate
  * invalidate all
* Quản lý credential:

  * tạo user
  * đổi password
  * xóa user

---

### Exposed API (đọc header)

---

### Design Rules

* Token là **opaque string** (không decode ở layer khác)
* Không service nào khác được:

  * đọc DB auth
  * validate password
* AuthService là **single source of truth** cho identity

---

### Interaction với Filter

* `AuthFilter`:

  * Extract token từ cookie/header
  * Gọi:

    ```
    AuthService::getUserByToken
    ```
  * Nếu hợp lệ:

    * attach `username` vào request attributes

---

### Interaction với các Service khác

| Service                  | Interaction                |
| ------------------------ | -------------------------- |
| ChatService              | KHÔNG gọi trực tiếp        |
| AccountManagementService | dùng `username` đã resolve |
| AccountConnectionService | ko liên quan               |

👉 AuthService chỉ sống ở **entry layer**, không leak xuống business flow.

---

## 5. Data Flow

### Send Message

```

HTTP/WS Controller
↓
ChatService
↓
AccountManagementService (resolve recipients)
↓
Repository (save message)
↓
AccountConnectionService
├── send realtime (online users)
└── push notification (offline users)

```

---

## 6. Key Design Decisions

### 6.1 JOIN là persistent

- Không còn khái niệm "join room qua WS"
- Membership lưu trong DB
- WS chỉ là connection transport

---

### 6.2 Chat là global

- Không còn `room=` trong connection
- Message chứa:
  - roomId
  - sender
  - content

---

### 6.3 Connection lifecycle

- WS Controller chịu trách nhiệm:
  - add/remove connection
- Service KHÔNG được đụng vào lifecycle

---

## 7. Concurrency Model

- AccountConnectionService:
  - thread-safe (mutex / RW lock / lock-free nếu cần)
- Service khác:
  - stateless hoặc minimal state

---