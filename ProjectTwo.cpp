// ProjectTwo.cpp
// ABCU Advising Assistance Program

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Course {
    std::string id;                  // e.g., "CSCI200"
    std::string title;               // e.g., "Data Structures"
    std::vector<std::string> prereq; // prerequisite IDs
};

/* ---------- Configuration ---------- */
static const std::string kDefaultFile = "CS 300 ABCU_Advising_Program_Input.csv";

/* ---------- String helpers ---------- */
static inline std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

static inline std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> out;
    std::string tok;
    std::stringstream ss(line);
    while (std::getline(ss, tok, ',')) out.push_back(trim(tok));
    return out;
}

static inline std::string toUpper(std::string s) {
    for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

/* ---------- Raw pass (read + basic validation) ---------- */
struct RawLine { std::string text; int lineno; };

struct LoadResult {
    std::vector<RawLine> raw;
    std::unordered_set<std::string> allIds;
    std::vector<std::string> errors;
    bool ok{ false };
};

LoadResult readRawLines(const std::string& filePath) {
    LoadResult res;
    std::ifstream fin(filePath);
    if (!fin) {
        res.errors.push_back("ERROR: cannot open file: " + filePath);
        return res;
    }
    int ln = 0;
    std::string line;
    while (std::getline(fin, line)) {
        ++ln;
        line = trim(line);
        if (line.empty()) continue;
        auto t = splitCSV(line);
        if (t.size() < 2) {
            res.errors.push_back("Line " + std::to_string(ln) + ": Missing course number or title.");
            continue;
        }
        if (t[0].empty()) {
            res.errors.push_back("Line " + std::to_string(ln) + ": Empty course number.");
            continue;
        }
        if (res.allIds.count(t[0])) {
            res.errors.push_back("Line " + std::to_string(ln) + ": Duplicate course number '" + t[0] + "'.");
            continue;
        }
        res.raw.push_back({ line, ln });
        res.allIds.insert(t[0]);
    }
    res.ok = !res.raw.empty();
    if (!res.ok && res.errors.empty()) {
        res.errors.push_back("ERROR: file contains no course data.");
    }
    return res;
}

/* ---------- Build courses (validate prereqs) ---------- */
bool buildCourses(const std::vector<RawLine>& raw,
    const std::unordered_set<std::string>& allIds,
    std::unordered_map<std::string, Course>& table,
    std::vector<std::string>& keys,
    std::vector<std::string>& warnings)
{
    table.clear();
    keys.clear();
    warnings.clear();

    for (const auto& rl : raw) {
        auto t = splitCSV(rl.text);
        const std::string id = t[0];
        const std::string title = t[1];
        std::vector<std::string> prereqs;

        for (size_t i = 2; i < t.size(); ++i) {
            const std::string p = t[i];
            if (p.empty()) continue;
            if (!allIds.count(p)) {
                warnings.push_back("Line " + std::to_string(rl.lineno) + ": prerequisite '" + p + "' not found.");
                continue;
            }
            prereqs.push_back(p);
        }
        Course c{ id, title, std::move(prereqs) };
        table[id] = std::move(c);
        keys.push_back(id);
    }
    return !table.empty();
}

/* ---------- Printing helpers ---------- */
void printCourseBasic(const Course& c) {
    std::cout << c.id << ", " << c.title << "\n";
    if (c.prereq.empty()) {
        std::cout << "Prerequisites: None\n";
    }
    else {
        std::cout << "Prerequisites: ";
        for (size_t i = 0; i < c.prereq.size(); ++i) {
            std::cout << c.prereq[i] << (i + 1 < c.prereq.size() ? ", " : "\n");
        }
    }
}

void printCourseWithDetails(const std::unordered_map<std::string, Course>& table,
    const Course& c)
{
    printCourseBasic(c);
    for (const auto& pid : c.prereq) {
        auto it = table.find(pid);
        if (it != table.end()) {
            std::cout << "    -> " << it->second.id << ", " << it->second.title << "\n";
        }
        else {
            std::cout << "    -> " << pid << " (details not found)\n";
        }
    }
}

void printCourseListSorted(const std::unordered_map<std::string, Course>& table,
    std::vector<std::string> keys)
{
    std::sort(keys.begin(), keys.end()); // alphanumeric
    for (const auto& id : keys) {
        auto it = table.find(id);
        if (it != table.end()) {
            std::cout << it->second.id << ", " << it->second.title << "\n";
        }
    }
}

/* ---------- Menu ---------- */
void printMenu() {
    std::cout << "\n"
        << "  1. Load Data Structure.\n"
        << "  2. Print Course List.\n"
        << "  3. Print Course.\n"
        << "  9. Exit\n\n";
}

/* ---------- Main ---------- */
int main() {
    std::unordered_map<std::string, Course> table;
    std::vector<std::string> keys;
    bool loaded = false;

    std::cout << "Welcome to the course planner.\n";
    printMenu();

    while (true) {
        std::cout << "What would you like to do? ";
        std::string opt;
        if (!std::getline(std::cin, opt)) {
            // Defensive: if input stream closes, keep prompting instead of exiting abruptly
            std::cin.clear();
            continue;
        }
        opt = trim(opt);

        if (opt == "1") {
            std::cout << "Enter course data file name (press Enter for default '" << kDefaultFile << "'): ";
            std::string path;
            if (!std::getline(std::cin, path)) { std::cin.clear(); path.clear(); }
            path = trim(path);
            if (path.empty()) path = kDefaultFile;

            auto pass1 = readRawLines(path);

            // If the file itself can't be opened, report & reprint menu (do not exit)
            if (!pass1.errors.empty() && !pass1.ok) {
                for (const auto& e : pass1.errors) std::cout << e << "\n";
                printMenu();
                continue;
            }
            // Show non-fatal issues from pass1 (duplicates, missing fields on some lines)
            for (const auto& e : pass1.errors) std::cout << e << "\n";

            std::vector<std::string> warnings;
            if (!buildCourses(pass1.raw, pass1.allIds, table, keys, warnings)) {
                std::cout << "ERROR: Failed to build courses.\n";
                printMenu();
                continue;
            }
            loaded = true;

            if (!warnings.empty()) {
                std::cout << "Note: " << warnings.size() << " prerequisite warning(s):\n";
                for (const auto& w : warnings) std::cout << "  " << w << "\n";
            }
            std::cout << "Loaded " << table.size() << " courses.\n\n";
            printMenu(); // match sample behavior (menu appears again)

        }
        else if (opt == "2") {
            if (!loaded) {
                std::cout << "Please load the data first (Option 1).\n\n";
                printMenu();
                continue;
            }
            std::cout << "Here is a sample schedule:\n\n";
            printCourseListSorted(table, keys);
            std::cout << "\n";
            printMenu();

        }
        else if (opt == "3") {
            if (!loaded) {
                std::cout << "Please load the data first (Option 1).\n\n";
                printMenu();
                continue;
            }
            std::cout << "What course do you want to know about? ";
            std::string id;
            if (!std::getline(std::cin, id)) { std::cin.clear(); id.clear(); }
            id = trim(id);

            auto it = table.find(id);
            if (it == table.end()) it = table.find(toUpper(id));

            if (it == table.end()) {
                std::cout << "Course '" << id << "' not found.\n\n";
                printMenu();
                continue;
            }
            printCourseWithDetails(table, it->second);
            std::cout << "\n";
            printMenu();

        }
        else if (opt == "9") {
            std::cout << "Thank you for using the course planner!\n";
            break;

        }
        else if (!opt.empty()) {
            std::cout << opt << " is not a valid option.\n\n";
            printMenu();
        }
    }
    return 0;
}