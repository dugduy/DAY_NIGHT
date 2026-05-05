CREATE TABLE IF NOT EXISTS messages (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            room TEXT NOT NULL,
            sendername TEXT NOT NULL,
            content TEXT NOT NULL,
            timestamp INTEGER NOT NULL
        );

CREATE TABLE IF NOT EXISTS accounts_link_rooms (
            username TEXT NOT NULL,
            room     TEXT NOT NULL,
            PRIMARY KEY (username, room)
        );

CREATE TABLE IF NOT EXISTS accounts (
        username TEXT PRIMARY KEY,
        nickname TEXT,
        avatar_url TEXT,
        bio TEXT,
        created_at INTEGER NOT NULL
    );