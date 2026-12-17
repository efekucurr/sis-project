#pragma once

#include <optional>
#include <string>
#include <vector>

#include <pqxx/pqxx>

struct Student {
    int id = 0;
    std::string first_name;
    std::string last_name;
    std::string department;
    std::string email;
};

struct StudentUpdate {
    std::optional<std::string> first_name;
    std::optional<std::string> last_name;
    std::optional<std::string> department;
    std::optional<std::string> email;
};

class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& connection);

    void add(const Student& student);
    std::vector<Student> list();
    std::optional<Student> find(int id);
    bool update(int id, const StudentUpdate& changes);
    bool remove(int id);

private:
    pqxx::connection& connection_;
};
