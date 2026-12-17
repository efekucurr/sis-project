#include <cstdlib>

#include <pqxx/pqxx>

#include "db.hpp"
#include "student_repository.hpp"
#include "test_framework.hpp"

namespace {

constexpr int kBaseId = 900000;

struct Database {
    pqxx::connection connection{connection_string_from_env()};

    Database() { clean(); }
    ~Database() { clean(); }

    void clean() {
        pqxx::work tx{connection};
        tx.exec_params("DELETE FROM students WHERE student_id >= $1", kBaseId);
        tx.commit();
    }
};

Student make_student(int offset) {
    Student student;
    student.id = kBaseId + offset;
    student.first_name = "Test";
    student.last_name = "User";
    student.department = "CSE";
    student.email = "test" + std::to_string(offset) + "@example.com";
    return student;
}

}

TEST(add_then_find_returns_the_student) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(1));
    const auto found = repo.find(kBaseId + 1);
    CHECK(found.has_value());
    CHECK(found->first_name == "Test");
    CHECK(found->email == "test1@example.com");
}

TEST(find_unknown_id_returns_nothing) {
    Database db;
    StudentRepository repo{db.connection};
    CHECK(!repo.find(kBaseId + 99).has_value());
}

TEST(duplicate_id_is_rejected) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(2));
    Student other = make_student(2);
    other.email = "different@example.com";
    CHECK_THROWS(repo.add(other));
}

TEST(duplicate_email_is_rejected) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(3));
    Student other = make_student(4);
    other.email = make_student(3).email;
    CHECK_THROWS(repo.add(other));
}

TEST(list_is_sorted_by_id) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(6));
    repo.add(make_student(5));
    std::vector<int> ids;
    for (const auto& s : repo.list()) {
        if (s.id >= kBaseId) {
            ids.push_back(s.id);
        }
    }
    CHECK(ids.size() == 2);
    CHECK(ids[0] == kBaseId + 5);
    CHECK(ids[1] == kBaseId + 6);
}

TEST(update_changes_only_the_given_fields) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(7));
    StudentUpdate changes;
    changes.email = "new7@example.com";
    CHECK(repo.update(kBaseId + 7, changes));
    const auto found = repo.find(kBaseId + 7);
    CHECK(found->email == "new7@example.com");
    CHECK(found->first_name == "Test");
    CHECK(found->department == "CSE");
}

TEST(update_unknown_id_returns_false) {
    Database db;
    StudentRepository repo{db.connection};
    StudentUpdate changes;
    changes.department = "EEE";
    CHECK(!repo.update(kBaseId + 98, changes));
}

TEST(update_to_existing_email_is_rejected) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(8));
    repo.add(make_student(9));
    StudentUpdate changes;
    changes.email = make_student(8).email;
    CHECK_THROWS(repo.update(kBaseId + 9, changes));
}

TEST(delete_removes_the_student) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(10));
    CHECK(repo.remove(kBaseId + 10));
    CHECK(!repo.find(kBaseId + 10).has_value());
    CHECK(!repo.remove(kBaseId + 10));
}

TEST(uncommitted_transaction_is_rolled_back) {
    Database db;
    StudentRepository repo{db.connection};
    {
        pqxx::work tx{db.connection};
        tx.exec_params(
            "INSERT INTO students (student_id, first_name, last_name, department, email) "
            "VALUES ($1, 'Temp', 'User', 'CSE', 'temp@example.com')",
            kBaseId + 11);
    }
    CHECK(!repo.find(kBaseId + 11).has_value());
}

TEST(failed_add_leaves_no_partial_data) {
    Database db;
    StudentRepository repo{db.connection};
    repo.add(make_student(12));
    Student clash = make_student(13);
    clash.email = make_student(12).email;
    CHECK_THROWS(repo.add(clash));
    CHECK(!repo.find(kBaseId + 13).has_value());
}

int main() {
    setenv("LOG_FILE", "/tmp/sis-test.log", 1);
    return run_all_tests();
}
