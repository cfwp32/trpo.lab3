DROP DATABASE IF EXISTS trpo_lab4;
CREATE DATABASE trpo_lab4;

\c trpo_lab4;

CREATE TABLE users (
    id SERIAL PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    role VARCHAR(20) NOT NULL DEFAULT 'user',
    api_key VARCHAR(64) UNIQUE NOT NULL
);

CREATE TABLE request_logs (
    id SERIAL PRIMARY KEY,
    user_id INT REFERENCES users(id),
    input_number VARCHAR(50),
    result VARCHAR(100),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

INSERT INTO users (username, role, api_key) VALUES
('admin', 'admin', 'admin-secret-key-12345'),
('guest', 'user', 'guest-key-67890');