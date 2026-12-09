CREATE TABLE IF NOT EXISTS students (
    student_id  INTEGER PRIMARY KEY,
    first_name  VARCHAR(50)  NOT NULL,
    last_name   VARCHAR(50)  NOT NULL,
    department  VARCHAR(100) NOT NULL,
    email       VARCHAR(100) NOT NULL UNIQUE
);
