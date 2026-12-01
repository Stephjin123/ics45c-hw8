#include "compute_grades.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace {

void check_range(int score) {
    if (score < 0 || score > 100) {
        throw std::domain_error("Error: invalid percentage " + std::to_string(score));
    }
}

bool is_blank(const std::string& line) {
    return line.find_first_not_of(" \t\r") == std::string::npos;
}

}  // namespace

// ---------------- Student ----------------

void Student::validate() const {
    std::ranges::for_each(quiz, check_range);
    std::ranges::for_each(hw, check_range);
    check_range(static_cast<int>(final_score));
}

void Student::compute_quiz_avg() {
    if (quiz.empty()) {
        quiz_avg = 0.0;
    } else if (quiz.size() == 1) {
        quiz_avg = quiz.front();
    } else {
        const double total = std::accumulate(quiz.begin(), quiz.end(), 0.0);
        quiz_avg = (total - std::ranges::min(quiz)) / (quiz.size() - 1);
    }
}

void Student::compute_hw_avg() {
    hw_avg = hw.empty()
        ? 0.0
        : std::accumulate(hw.begin(), hw.end(), 0.0) / hw.size();
}

void Student::compute_course_score() {
    course_score = static_cast<int>(
        std::round(0.4 * quiz_avg + 0.3 * hw_avg + 0.3 * final_score));
}

void Student::compute_grade() {
    compute_quiz_avg();
    compute_hw_avg();
    compute_course_score();

    // Thresholds in descending order; the first one <= score is the grade.
    static const std::vector<std::pair<int, std::string>> table{
        {97, "A+"}, {93, "A"}, {90, "A-"}, {87, "B+"}, {83, "B"},  {80, "B-"},
        {77, "C+"}, {73, "C"}, {70, "C-"}, {67, "D+"}, {63, "D"},  {60, "D-"},
        {0, "F"}};
    const auto it = std::ranges::partition_point(
        table, [this](const auto& entry) { return entry.first > course_score; });
    course_grade = it->second;
}

std::strong_ordering Student::operator<=>(const Student& other) const {
    return std::tie(last_name, first_name) <=> std::tie(other.last_name, other.first_name);
}

bool Student::operator==(const Student& other) const {
    return std::tie(last_name, first_name) == std::tie(other.last_name, other.first_name);
}

std::istream& operator>>(std::istream& in, Student& s) {
    s = Student{};
    std::string line;
    bool read_something = false;

    while (std::getline(in, line)) {
        if (is_blank(line)) {
            if (read_something) break;  // end of this student
            continue;                   // skip extra blank lines between students
        }
        read_something = true;

        std::istringstream ls{line};
        std::string keyword;
        ls >> keyword;

        if (keyword == "Name") {
            std::string first;
            if (ls >> first) {
                s.first_name = first;
                std::string rest;
                std::getline(ls >> std::ws, rest);
                // drop trailing whitespace / '\r'
                rest.erase(rest.find_last_not_of(" \t\r") + 1);
                s.last_name = rest;
            }
        } else if (keyword == "Quiz") {
            s.quiz.assign(std::istream_iterator<int>{ls}, std::istream_iterator<int>{});
        } else if (keyword == "HW") {
            s.hw.assign(std::istream_iterator<int>{ls}, std::istream_iterator<int>{});
        } else if (keyword == "Final") {
            int f = 0;
            ls >> f;
            s.final_score = f;
        }
    }

    // A student was read even if the file ended without a blank line;
    // report success this time, failure on the next call.
    if (read_something) {
        in.clear();
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    out << std::left
        << std::setw(8) << "Name:" << s.first_name << ' ' << s.last_name << '\n'
        << std::setw(8) << "HW Ave:" << s.hw_avg << '\n'
        << std::setw(8) << "QZ Ave:" << s.quiz_avg << '\n'
        << std::setw(8) << "Final:" << s.final_score << '\n'
        << std::setw(8) << "Total:" << s.course_score << '\n'
        << std::setw(8) << "Grade:" << s.course_grade << '\n'
        << '\n';
    return out;
}

// ---------------- Gradebook ----------------

void Gradebook::compute_grades() {
    std::ranges::for_each(students, [](Student& s) { s.compute_grade(); });
}

void Gradebook::sort() {
    std::ranges::sort(students);
}

void Gradebook::validate() const {
    std::ranges::for_each(students, [](const Student& s) { s.validate(); });
}

std::istream& operator>>(std::istream& in, Gradebook& b) {
    Student s;
    while (in >> s) {  // reading functions are exempt from the loop rule
        b.students.push_back(s);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
    std::ranges::copy(b.students, std::ostream_iterator<Student>{out});
    return out;
}
