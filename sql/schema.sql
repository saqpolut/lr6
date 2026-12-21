DROP TABLE IF EXISTS collection;
DROP TABLE IF EXISTS games;
DROP TABLE IF EXISTS genres;
DROP TABLE IF EXISTS platforms;
DROP TABLE IF EXISTS companies;

CREATE TABLE companies (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE
);

CREATE TABLE platforms (
    id SERIAL PRIMARY KEY,
    name VARCHAR(50) NOT NULL UNIQUE
);

CREATE TABLE genres (
    id SERIAL PRIMARY KEY,
    name VARCHAR(50) NOT NULL UNIQUE
);

CREATE TABLE games (
    id SERIAL PRIMARY KEY,
    title VARCHAR(150) NOT NULL,
    release_year INTEGER NOT NULL CHECK (release_year >= 1970 AND release_year <= EXTRACT(YEAR FROM CURRENT_DATE)::INTEGER + 1),
    company_id INTEGER NOT NULL REFERENCES companies(id) ON DELETE RESTRICT ON UPDATE CASCADE,
    platform_id INTEGER NOT NULL REFERENCES platforms(id) ON DELETE RESTRICT ON UPDATE CASCADE,
    genre_id INTEGER NOT NULL REFERENCES genres(id) ON DELETE RESTRICT ON UPDATE CASCADE,
    CONSTRAINT games_unique_entry UNIQUE (title, release_year, company_id, platform_id, genre_id)
);

CREATE TABLE collection (
    id SERIAL PRIMARY KEY,
    game_id INTEGER NOT NULL UNIQUE REFERENCES games(id) ON DELETE CASCADE ON UPDATE CASCADE,
    added_date DATE NOT NULL DEFAULT CURRENT_DATE,
    price NUMERIC(10, 2) NOT NULL CHECK (price >= 0),
    format VARCHAR(20) NOT NULL CHECK (format IN ('Цифровая', 'Диск', 'Картридж', 'Бесплатная')),
    progress VARCHAR(20) NOT NULL CHECK (progress IN ('Не начата', 'Играю', 'Пройдена', 'Брошена')),
    score INTEGER CHECK (score >= 1 AND score <= 10),
    note TEXT
);
