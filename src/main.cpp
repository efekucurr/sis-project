#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "db.hpp"
#include "logger.hpp"
#include "student_repository.hpp"
#include "validation.hpp"

namespace {

using Options = std::map<std::string, std::string>;

void print_usage() {
    std::cout
        << "Usage:\n"
        << "  sis add    --id N --name NAME --surname SURNAME --dept DEPARTMENT --email EMAIL\n"
        << "  sis list\n"
        << "  sis update --id N [--name NAME] [--surname SURNAME] [--dept DEPARTMENT] [--email EMAIL]\n"
        << "  sis delete --id N\n"
        << "  sis help\n";
}

bool parse_options(const std::vector<std::string>& args, const std::set<std::string>& allowed,
                   Options& options, std::string& error) {
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& key = args[i];
        if (key.rfind("--", 0) != 0 || allowed.count(key.substr(2)) == 0) {
            error = "unknown option: " + key;
            return false;
        }
        if (i + 1 >= args.size()) {
            error = "missing value for " + key;
            return false;
        }
        options[key.substr(2)] = args[++i];
    }
    return true;
}

bool require(const Options& options, const std::vector<std::string>& keys, std::string& error) {
    for (const auto& key : keys) {
        if (options.count(key) == 0) {
            error = "missing required option --" + key;
            return false;
        }
    }
    return true;
}

std::string first_error(const std::vector<std::string>& errors) {
    for (const auto& e : errors) {
        if (!e.empty()) {
            return e;
        }
    }
    return "";
}

int fail(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    logger::error(message);
    return 1;
}

int command_add(StudentRepository& repo, const Options& options) {
    int id = 0;
    const std::string error = first_error({
        validation::validate_id(options.at("id"), id),
        validation::validate_name("name", options.at("name")),
        validation::validate_name("surname", options.at("surname")),
        validation::validate_department(options.at("dept")),
        validation::validate_email(options.at("email")),
    });
    if (!error.empty()) {
        return fail(error);
    }
    repo.add({id, options.at("name"), options.at("surname"), options.at("dept"),
              options.at("email")});
    logger::info("added student " + std::to_string(id));
    std::cout << "Student " << id << " added." << std::endl;
    return 0;
}

int command_list(StudentRepository& repo) {
    const auto students = repo.list();
    if (students.empty()) {
        std::cout << "No students found." << std::endl;
        return 0;
    }
    std::cout << std::left << std::setw(10) << "ID" << std::setw(16) << "NAME" << std::setw(16)
              << "SURNAME" << std::setw(24) << "DEPARTMENT" << "EMAIL" << '\n';
    for (const auto& s : students) {
        std::cout << std::left << std::setw(10) << s.id << std::setw(16) << s.first_name
                  << std::setw(16) << s.last_name << std::setw(24) << s.department << s.email
                  << '\n';
    }
    std::cout << students.size() << " student(s)." << std::endl;
    logger::info("listed " + std::to_string(students.size()) + " students");
    return 0;
}

int command_update(StudentRepository& repo, const Options& options) {
    int id = 0;
    std::vector<std::string> errors{validation::validate_id(options.at("id"), id)};
    StudentUpdate changes;
    if (options.count("name") != 0) {
        errors.push_back(validation::validate_name("name", options.at("name")));
        changes.first_name = options.at("name");
    }
    if (options.count("surname") != 0) {
        errors.push_back(validation::validate_name("surname", options.at("surname")));
        changes.last_name = options.at("surname");
    }
    if (options.count("dept") != 0) {
        errors.push_back(validation::validate_department(options.at("dept")));
        changes.department = options.at("dept");
    }
    if (options.count("email") != 0) {
        errors.push_back(validation::validate_email(options.at("email")));
        changes.email = options.at("email");
    }
    const std::string error = first_error(errors);
    if (!error.empty()) {
        return fail(error);
    }
    if (options.size() == 1) {
        return fail("nothing to update: give at least one of --name, --surname, --dept, --email");
    }
    if (!repo.update(id, changes)) {
        return fail("no student with id " + std::to_string(id));
    }
    logger::info("updated student " + std::to_string(id));
    std::cout << "Student " << id << " updated." << std::endl;
    return 0;
}

int command_delete(StudentRepository& repo, const Options& options) {
    int id = 0;
    const std::string error = validation::validate_id(options.at("id"), id);
    if (!error.empty()) {
        return fail(error);
    }
    if (!repo.remove(id)) {
        return fail("no student with id " + std::to_string(id));
    }
    logger::info("deleted student " + std::to_string(id));
    std::cout << "Student " << id << " deleted." << std::endl;
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }
    const std::string command = argv[1];
    if (command == "help" || command == "--help" || command == "-h") {
        print_usage();
        return 0;
    }
    const std::vector<std::string> args(argv + 2, argv + argc);

    std::set<std::string> allowed;
    std::vector<std::string> required;
    if (command == "add") {
        allowed = {"id", "name", "surname", "dept", "email"};
        required = {"id", "name", "surname", "dept", "email"};
    } else if (command == "update") {
        allowed = {"id", "name", "surname", "dept", "email"};
        required = {"id"};
    } else if (command == "delete") {
        allowed = {"id"};
        required = {"id"};
    } else if (command != "list") {
        std::cerr << "Error: unknown command '" << command << "'\n";
        print_usage();
        return 1;
    }

    Options options;
    std::string error;
    if (!parse_options(args, allowed, options, error) || !require(options, required, error)) {
        return fail(error);
    }

    try {
        pqxx::connection connection{connection_string_from_env()};
        StudentRepository repo{connection};
        if (command == "add") {
            return command_add(repo, options);
        }
        if (command == "list") {
            return command_list(repo);
        }
        if (command == "update") {
            return command_update(repo, options);
        }
        return command_delete(repo, options);
    } catch (const pqxx::broken_connection& e) {
        return fail(std::string("cannot connect to the database: ") + e.what());
    } catch (const std::exception& e) {
        return fail(e.what());
    }
}
