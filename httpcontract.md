# 📑 DAY_NIGHT — API & WEBSOCKET CONTRACT (v3.3)

## 1. Quy ước định danh
- **User**: Định danh bằng `username` (string).
- **Room**: Định danh bằng `room` (string). Đây là tên hoặc slug duy nhất của phòng (ví dụ: `"lobby"`, `"tech_zone"`, `"secret_123"`).
- **Message ID**: Định danh bằng `id` (uint64).

---

## 2. HTTP API Contract

## 2.0 Authentication

### 2.0.1 Register

| Endpoint             | Method | Auth |
| :------------------- | :----- | :--: |
| `/api/auth/register` | `POST` | ❌ |

**Payload:**
```json
{
  "username": "ducank",
  "password": "123456"
}
````

**Response:**

```json
{ "status": "ok" }
```

---

### 2.0.2 Login

| Endpoint          | Method | Auth |
| :---------------- | :----- | :--: |
| `/api/auth/login` | `POST` |   ❌  |

**Payload:**

```json
{
  "username": "ducank",
  "password": "123456"
}
```

**Response:**

```json
{
  "status": "ok"
}
```

📌 **Behavior:**

* Server set cookie:

```
Set-Cookie: token=xxx; HttpOnly; Path=/;
```

---

### 2.0.3 Logout (current session)

| Endpoint           | Method | Auth |
| :----------------- | :----- | :--: |
| `/api/auth/logout` | `POST` |   ✅  |

**Response:**

```json
{ "status": "ok" }
```

---

### 2.0.4 Logout All Sessions

| Endpoint               | Method | Auth |
| :--------------------- | :----- | :--: |
| `/api/auth/logout_all` | `POST` |   ✅  |

**Response:**

```json
{
  "invalidated": 3
}
```

---

### 2.0.5 Get My Sessions

| Endpoint             | Method | Auth |
| :------------------- | :----- | :--: |
| `/api/auth/sessions` | `GET`  |   ✅  |

**Response:**

```json
{
  "sessions": ["token1", "token2"]
}
```

---

### 2.0.6 Change Password

| Endpoint             | Method | Auth |
| :------------------- | :----- | :--: |
| `/api/auth/password` | `POST` |   ✅  |

**Payload:**

```json
{
  "newPassword": "newpass123"
}
```

**Response:**

```json
{ "status": "ok" }
```

---

## 2.1 Profile & Identity

| Endpoint                        | Method | Auth | Response Key                               |
| :------------------------------ | :----- | :--: | :----------------------------------------- |
| `/api/account/me`               | `GET`  |   ✅  | `username`, `nickname`, `avatarUrl`, `bio` |
| `/api/users/profile/{username}` | `GET`  |   ❌  | `username`, `nickname`, `avatarUrl`, `bio` |
| `/api/account/update`           | `POST` |   ✅  | `{ "status": "ok" }`                       |

---

## 2.2 Room Membership (Persistent)

Lưu ý: Mối quan hệ giữa User và Room được lưu trữ trong DB.

| Endpoint             | Method | Auth | Payload Ví dụ                                       |
| :------------------- | :----- | :--: | :-------------------------------------------------- |
| `/api/rooms/join`    | `POST` |   ✅  | `{ "room": "lobby" }`                               |
| `/api/rooms/leave`   | `POST` |   ✅  | `{ "room": "lobby" }`                               |
| `/api/account/rooms` | `GET`  |   ✅  | `{ "rooms": ["lobby", "gaming"] }`                  |
| `/api/rooms/members` | `GET`  |   ❌  | `?room=lobby` → `{ "members": ["user1", "user2"] }` |

---

## 2.3 Messages & History

| Endpoint                | Method | Auth | Payload / Params                          | ghi chú                          |
| :---------------------- | :----- | :--: | :---------------------------------------- |:---------------------------------|
| `/api/messages/send`    | `POST` |   ✅ | `{ "room": "lobby", "content": "Hello" }`|                                  |
| `/api/messages/history` | `GET`  |   ✅  | `?room=lobby&limit=20 [&before_id=123]`  |thứ tự server đảm bảo id giảm dần|

**Message Object (History):**

```json
{
  "id": 1001,
  "room": "lobby",
  "sender": "ducank",
  "content": "Hello",
  "createdAt": 1714541359
}
```

---

## 3. WebSocket Contract (`/chatting`)

### 3.1 Connection

* Endpoint: `/chatting`
* Yêu cầu:

  * Cookie chứa `token`
* Server:

  * Auth qua `AuthFilter`
  * Resolve `username`
  * Register vào `AccountConnectionService`

---

### 3.2 Client → Server (SEND_MESSAGE)

```json
{
  "type": "SEND_MESSAGE",
  "data": {
    "room": "lobby",
    "content": "Nội dung tin nhắn"
  }
}
```

---

### 3.3 Server → Client (NEW_MESSAGE)

```json
{
  "type": "NEW_MESSAGE",
  "room": "lobby",
  "data": {
    "id": 1002,
    "sender": "ducank",
    "content": "Nội dung tin nhắn",
    "timestamp": 1714541400000
  }
}
```

---

## 4. Flow Logic

### 4.1 Login Flow

```
Client
↓
POST /api/auth/login
↓
AuthService::login
↓
Set-Cookie(token)
↓
Client lưu cookie
```

---

### 4.2 Authenticated Request Flow

```
Client
↓
HTTP Request + Cookie
↓
AuthFilter
↓
AuthService::getUserByToken
↓
Attach username vào request
↓
Controller
```

---

### 4.3 WebSocket Flow

1. Client connect `/chatting` (cookie đã có token)
2. AuthFilter resolve `username` (và gắn vào request)
3. WS Controller:
   * đọc username từ request object trong handshake
   * Register connection vào AccountConnectionService
4. Khi gửi message:

   * ChatService xử lý
   * Save DB
   * Resolve recipients
   * Push qua AccountConnectionService

---

### 4.4 Message Delivery Flow

```
Client (WS)
↓
SEND_MESSAGE
↓
ChatService
↓
Repository (save)
↓
AccountManagementService (resolve users)
↓
AccountConnectionService
├── send realtime (online)
└── push notification (offline)
```

---

## 5. Notes

* Auth hoàn toàn dựa trên **cookie token**
* Không truyền token trong payload JSON
* WebSocket KHÔNG có join/leave
* Membership là persistent (DB)
* Chat là global stream, room chỉ là metadata

```