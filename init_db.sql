-- USER TABLES
CREATE TABLE patrons (
    patronId INTEGER PRIMARY KEY,
    username TEXT UNIQUE NOT NULL,
    password TEXT NOT NULL,
    name TEXT NOT NULL,
    email TEXT UNIQUE NOT NULL,
    phoneNumber TEXT UNIQUE NOT NULL
);

CREATE TABLE librarians (
    libId INTEGER PRIMARY KEY,
    username TEXT UNIQUE NOT NULL,
    password TEXT NOT NULL
);

CREATE TABLE sysAdmins (
    sysAdmId INTEGER PRIMARY KEY,
    username TEXT UNIQUE NOT NULL,
    password TEXT NOT NULL
);


--LOAN/HOLD TABLES
CREATE TABLE loans (
    loanId INTEGER PRIMARY KEY,
    patronId INTEGER NOT NULL REFERENCES patrons(patronId),
    itemId INTEGER NOT NULL REFERENCES items(itemId),
    borrowedAt BIGINT NOT NULL,
    dueAt BIGINT NOT NULL,
    returnedDate BIGINT
);

CREATE TABLE holds (
    holdId INTEGER PRIMARY KEY,
    patronId INTEGER NOT NULL REFERENCES patrons(patronId),
    itemId INTEGER NOT NULL REFERENCES items(itemId),
    placedAt BIGINT NOT NULL
);


--ITEM TABLES (vertical mapping for inheritance)
CREATE TABLE items (
    itemId INTEGER PRIMARY KEY,
    title TEXT NOT NULL,
    author TEXT NOT NULL,
    checkedOut INTEGER NOT NULL CHECK (checkedOut IN (0, 1)),
    onHold INTEGER NOT NULL CHECK (onHold IN (0, 1)),
    typeOfItem TEXT NOT NULL CHECK (
        typeOfItem IN ('FICTION', 'NONFICTION', 'MAGAZINE', 'MOVIE', 'VIDEOGAME')
    )
);

CREATE TABLE fictionbook (
    itemId INTEGER PRIMARY KEY REFERENCES items(itemId),
    isbn TEXT NOT NULL
);

CREATE TABLE nonfictionbook (
    itemId INTEGER PRIMARY KEY REFERENCES items(itemId),
    isbn TEXT NOT NULL,
    DeweyDecimal TEXT NOT NULL
);

CREATE TABLE magazine (
    itemId INTEGER PRIMARY KEY REFERENCES items(itemId),
    issueNumber TEXT NOT NULL,
    publicationDate TEXT NOT NULL
);

CREATE TABLE movie (
    itemId INTEGER PRIMARY KEY REFERENCES items(itemId),
    genre TEXT NOT NULL,
    rating TEXT NOT NULL
);

CREATE TABLE videogame (
    itemId INTEGER PRIMARY KEY REFERENCES items(itemId),
    genre TEXT NOT NULL,
    rating TEXT NOT NULL
);


-- Seed data: USERS
INSERT INTO patrons (patronId, username, password, name, email, phoneNumber) VALUES
    (2001, 'Patron1', 'Pass1', 'Name1', 'Email1', 'PhoneNum1'),
    (2002, 'Patron2', 'Pass2', 'Name2', 'Email2', 'PhoneNum2'),
    (2003, 'Patron3', 'Pass3', 'Name3', 'Email3', 'PhoneNum3'),
    (2004, 'Patron4', 'Pass4', 'Name4', 'Email4', 'PhoneNum4'),
    (2005, 'Patron5', 'Pass5', 'Name5', 'Email5', 'PhoneNum5');

INSERT INTO librarians (libId, username, password) VALUES
    (9001, 'Librarian1', 'Pass1');


INSERT INTO sysAdmins (sysAdmId, username, password) VALUES
    (8001, 'SysAdm1', 'Pass1');


-- Seed data: ITEMS
INSERT INTO items (itemId, title, author, checkedOut, onHold, typeOfItem) VALUES
    -- Fiction books (IDs 1001–1005)
    (1001, 'F1',  'Author A', 0, 0, 'FICTION'),
    (1002, 'F2',  'Author B', 0, 0, 'FICTION'),
    (1003, 'F3',  'Author C', 0, 0, 'FICTION'),
    (1004, 'F4',  'Author D', 0, 0, 'FICTION'),
    (1005, 'F5',  'Author E', 0, 0, 'FICTION'),

    -- Non-fiction books (IDs 1006–1010)
    (1006, 'NF1', 'Author A', 0, 0, 'NONFICTION'),
    (1007, 'NF2', 'Author B', 0, 0, 'NONFICTION'),
    (1008, 'NF3', 'Author C', 0, 0, 'NONFICTION'),
    (1009, 'NF4', 'Author D', 0, 0, 'NONFICTION'),
    (1010, 'NF5', 'Author E', 0, 0, 'NONFICTION'),

    -- Magazines (IDs 1011–1013)
    (1011, 'M1',  'Editor A', 0, 0, 'MAGAZINE'),
    (1012, 'M2',  'Editor B', 0, 0, 'MAGAZINE'),
    (1013, 'M3',  'Editor C', 0, 0, 'MAGAZINE'),

    -- Movies (IDs 1014–1016)
    (1014, 'MO1', 'Director A', 0, 0, 'MOVIE'),
    (1015, 'MO2', 'Director B', 0, 0, 'MOVIE'),
    (1016, 'MO3', 'Director C', 0, 0, 'MOVIE'),

    -- Video games (IDs 1017–1020)
    (1017, 'VG1', 'Studio A',   0, 0, 'VIDEOGAME'),
    (1018, 'VG2', 'Studio B',   0, 0, 'VIDEOGAME'),
    (1019, 'VG3', 'Studio C',   0, 0, 'VIDEOGAME'),
    (1020, 'VG4', 'Studio D',   0, 0, 'VIDEOGAME');


INSERT INTO fictionbook (itemId, isbn) VALUES
    (1001, '111'),
    (1002, '112'),
    (1003, '113'),
    (1004, '114'),
    (1005, '115');

INSERT INTO nonfictionbook (itemId, isbn, DeweyDecimal) VALUES
    (1006, '211', '000.01'),
    (1007, '212', '100.02'),
    (1008, '213', '200.03'),
    (1009, '214', '300.04'),
    (1010, '215', '400.05');


-- Magazine details
INSERT INTO magazine (itemId, issueNumber, publicationDate) VALUES
    (1011, '1', 'Jan 1999'),
    (1012, '2', 'Feb 1991'),
    (1013, '3', 'Mar 1992');

-- Movie details
INSERT INTO movie (itemId, genre, rating) VALUES
    (1014, 'Horror',  'R'),
    (1015, 'Fantasy', 'PG-13'),
    (1016, 'Action',  'PG');


-- VideoGame details
INSERT INTO videogame (itemId, genre, rating) VALUES
    (1017, 'Action',     'PG'),
    (1018, 'Rogue-lite', 'PG-13'),
    (1019, 'Horror',     'R'),
    (1020, 'FPS',        'R');





