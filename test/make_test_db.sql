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

INSERT INTO accounts (username, nickname, avatar_url, bio, created_at) VALUES
('duydev', 'Duy', '/img/a1.png', 'C++ + Drogon enjoyer', 1714000000),
('linhtran', 'Linh', '/img/a2.png', 'love music & chill', 1714000100),
('minhng', 'Minh', '/img/a3.png', 'backend guy', 1714000200),
('anhcoder', 'Anh', '/img/a4.png', 'clean code believer', 1714000300),
('khanhpham', 'Khanh', '/img/a5.png', 'sleep is optional', 1714000400),
('hoangit', 'Hoang', '/img/a6.png', 'low level fan', 1714000500),
('trangcute', 'Trang', '/img/a7.png', 'frontend enjoyer', 1714000600),
('namnguyen', 'Nam', '/img/a8.png', 'system design', 1714000700),
('phuongle', 'Phuong', '/img/a9.png', 'UI/UX lover', 1714000800),
('longdev', 'Long', '/img/a10.png', 'optimize everything', 1714000900),

('huytran', 'Huy', '/img/a11.png', 'async/await addict', 1714001000),
('tuanpham', 'Tuan', '/img/a12.png', 'linux guy', 1714001100),
('vietng', 'Viet', '/img/a13.png', 'networking nerd', 1714001200),
('quynh', 'Quynh', '/img/a14.png', 'design is life', 1714001300),
('giang', 'Giang', '/img/a15.png', 'data > feelings', 1714001400),
('lamdev', 'Lam', '/img/a16.png', 'clean arch', 1714001500),
('sontran', 'Son', '/img/a17.png', 'debugging wizard', 1714001600),
('thanh', 'Thanh', '/img/a18.png', 'just ship it', 1714001700),
('vynguyen', 'Vy', '/img/a19.png', 'coffee first', 1714001800),
('kiet', 'Kiet', '/img/a20.png', 'api machine', 1714001900),

('bao', 'Bao', '/img/a21.png', 'code all night', 1714002000),
('nhat', 'Nhat', '/img/a22.png', 'perf matters', 1714002100),
('duc', 'Duc', '/img/a23.png', 'bitwise enjoyer', 1714002200),
('trinh', 'Trinh', '/img/a24.png', 'frontend chill', 1714002300),
('hanh', 'Hanh', '/img/a25.png', 'design + code', 1714002400),
('sonng', 'SonNg', '/img/a26.png', 'low latency', 1714002500),
('hieule', 'Hieu', '/img/a27.png', 'db tuning', 1714002600),
('phat', 'Phat', '/img/a28.png', 'just works', 1714002700),
('dat', 'Dat', '/img/a29.png', 'refactor addict', 1714002800),
('kien', 'Kien', '/img/a30.png', 'minimalist', 1714002900);


INSERT INTO accounts_link_rooms (username, room) VALUES
-- general
('duydev','general'),('linhtran','general'),('minhng','general'),
('anhcoder','general'),('khanhpham','general'),('hoangit','general'),
('trangcute','general'),('namnguyen','general'),

-- cpp
('duydev','cpp'),('hoangit','cpp'),('longdev','cpp'),
('nhat','cpp'),('duc','cpp'),('hieule','cpp'),

-- anime
('linhtran','anime'),('trangcute','anime'),('vynguyen','anime'),
('quynh','anime'),('hanh','anime'),

-- random
('bao','random'),('phat','random'),('dat','random'),
('kien','random'),('tuanpham','random'),('vietng','random'),

-- mixed users
('minhng','cpp'),('minhng','random'),
('anhcoder','cpp'),
('khanhpham','random'),('khanhpham','anime'),
('sontran','general'),('sontran','cpp'),
('thanh','general'),('thanh','random');


INSERT INTO messages (room, sendername, content, timestamp) VALUES
-- general
('general','duydev','hello mọi người',1714010000),
('general','linhtran','hiii',1714010010),
('general','minhng','server chạy ổn chưa',1714010020),
('general','anhcoder','ok rồi, vừa fix xong bug',1714010030),
('general','khanhpham','bug gì thế',1714010040),
('general','anhcoder','race condition nhẹ thôi',1714010050),
('general','duydev','classic :))',1714010060),
('general','namnguyen','deploy chưa',1714010070),

-- cpp
('cpp','duydev','ai dùng drogon chưa',1714011000),
('cpp','hoangit','rồi, coroutine ngon',1714011010),
('cpp','longdev','orm hơi khó chịu',1714011020),
('cpp','duc','sql tay vẫn best',1714011030),
('cpp','nhat','chuẩn',1714011040),
('cpp','hieule','index db chưa',1714011050),
('cpp','duydev','đang thêm',1714011060),

-- anime
('anime','linhtran','mới xem anime xong',1714012000),
('anime','trangcute','anime gì đó',1714012010),
('anime','linhtran','romance nhẹ thôi',1714012020),
('anime','vynguyen','nghe ổn đó',1714012030),
('anime','quynh','art đẹp ko',1714012040),
('anime','linhtran','xịn luôn',1714012050),

-- random
('random','bao','đêm rồi mà chưa ngủ',1714013000),
('random','phat','deadline dí',1714013010),
('random','dat','same',1714013020),
('random','kien','code xong chưa',1714013030),
('random','bao','chưa :(',1714013040),

-- mixed realistic
('cpp','minhng','benchmark thử chưa',1714014000),
('cpp','duydev','đang viết tool test',1714014010),
('cpp','anhcoder','đừng quên cache',1714014020),

('general','thanh','ai ăn chưa',1714015000),
('general','sontran','chưa :))',1714015010),
('general','thanh','đi ăn thôi',1714015020),

('random','tuanpham','nghỉ tí thôi',1714016000),
('random','vietng','làm tiếp đi',1714016010),
('random','phat','noooo',1714016020);