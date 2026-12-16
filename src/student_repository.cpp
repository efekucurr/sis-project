#include "student_repository.hpp"

#include <stdexcept>

namespace {

std::string describe_conflict(const std::string& what, int id) {
    if (what.find("email") != std::string::npos) {
        return "this email address is already used by another student";
    }
    return "a student with id " + std::to_string(id) + " already exists";
}

Student to_student(const pqxx::row& row) {
    Student student;
    student.id = row[0].as<int>();
    student.first_name = row[1].as<std::string>();
    student.last_name = row[2].as<std::string>();
    student.department = row[3].as<std::string>();
    student.email = row[4].as<std::string>();
    return student;
}

}  // namespace

StudentRepository::StudentRepository(pqxx::connection& connection)
    : connection_(connection) {}

void StudentRepository::add(const Student& student) {
    try {
        pqxx::work tx{connection_};
        tx.exec_params(
            "INSERT INTO students (student_id, first_name, last_name, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            student.id, student.first_name, student.last_name, student.department,
            student.email);
        tx.commit();
    } catch (const pqxx::unique_violation& e) {
        throw std::runtime_error(describe_conflict(e.what(), student.id));
    }
}

std::vector<Student> StudentRepository::list() {
    pqxx::work tx{connection_};
    const pqxx::result rows = tx.exec(
        "SELECT student_id, first_name, last_name, department, email "
        "FROM students ORDER BY student_id");
    tx.commit();
    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        students.push_back(to_student(row));
    }
    return students;
}

std::optional<Student> StudentRepository::find(int id) {
    pqxx::work tx{connection_};
    const pqxx::result rows = tx.exec_params(
        "SELECT student_id, first_name, last_name, department, email "
        "FROM students WHERE student_id = $1",
        id);
    tx.commit();
    if (rows.empty()) {
        return std::nullopt;
    }
    return to_student(rows[0]);
}

bool StudentRepository::update(int id, const StudentUpdate& changes) {
    try {
        pqxx::work tx{connection_};
        const pqxx::result result = tx.exec_params(
            "UPDATE students SET "
            "first_name = COALESCE($2::text, first_name), "
            "last_name = COALESCE($3::text, last_name), "
            "department = COALESCE($4::text, department), "
            "email = COALESCE($5::text, email) "
            "WHERE student_id = $1",
            id, changes.first_name, changes.last_name, changes.department,
            changes.email);
        tx.commit();
        return result.affected_rows() > 0;
    } catch (const pqxx::unique_violation& e) {
        throw std::runtime_error(describe_conflict(e.what(), id));
    }
}

bool StudentRepository::remove(int id) {
    pqxx::work tx{connection_};
    const pqxx::result result =
        tx.exec_params("DELETE FROM students WHERE student_id = $1", id);
    tx.commit();
    return result.affected_rows() > 0;
}
