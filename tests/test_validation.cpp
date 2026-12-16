#include "test_framework.hpp"
#include "validation.hpp"

TEST(valid_id_is_accepted) {
    int id = 0;
    CHECK(validation::validate_id("1001", id).empty());
    CHECK(id == 1001);
}

TEST(zero_and_negative_ids_are_rejected) {
    int id = 0;
    CHECK(!validation::validate_id("0", id).empty());
    CHECK(!validation::validate_id("-5", id).empty());
}

TEST(non_numeric_and_empty_ids_are_rejected) {
    int id = 0;
    CHECK(!validation::validate_id("abc", id).empty());
    CHECK(!validation::validate_id("12a", id).empty());
    CHECK(!validation::validate_id("", id).empty());
}

TEST(too_long_id_is_rejected) {
    int id = 0;
    CHECK(!validation::validate_id("12345678901", id).empty());
}

TEST(valid_names_are_accepted) {
    CHECK(validation::validate_name("name", "Ali").empty());
    CHECK(validation::validate_name("name", "Ayse Nur").empty());
    CHECK(validation::validate_name("surname", "O'Brien-Yilmaz").empty());
    CHECK(validation::validate_name("name", "Çağlar").empty());
}

TEST(empty_or_blank_name_is_rejected) {
    CHECK(!validation::validate_name("name", "").empty());
    CHECK(!validation::validate_name("name", "   ").empty());
}

TEST(name_with_digits_or_symbols_is_rejected) {
    CHECK(!validation::validate_name("name", "Ali2").empty());
    CHECK(!validation::validate_name("name", "Ali;DROP").empty());
}

TEST(too_long_name_is_rejected) {
    CHECK(!validation::validate_name("name", std::string(51, 'a')).empty());
}

TEST(valid_emails_are_accepted) {
    CHECK(validation::validate_email("ali@school.edu").empty());
    CHECK(validation::validate_email("ali.yilmaz+cse@mail.school.edu.tr").empty());
}

TEST(invalid_emails_are_rejected) {
    CHECK(!validation::validate_email("").empty());
    CHECK(!validation::validate_email("ali").empty());
    CHECK(!validation::validate_email("ali@").empty());
    CHECK(!validation::validate_email("@school.edu").empty());
    CHECK(!validation::validate_email("ali@school").empty());
    CHECK(!validation::validate_email("ali @school.edu").empty());
}

TEST(department_must_not_be_empty) {
    CHECK(validation::validate_department("CSE").empty());
    CHECK(!validation::validate_department("").empty());
    CHECK(!validation::validate_department(std::string(101, 'x')).empty());
}

int main() { return run_all_tests(); }
