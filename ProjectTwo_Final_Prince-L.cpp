#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <limits>
#include <unordered_set>

using namespace std;

/*------------------------------------------------------------
  Data model
------------------------------------------------------------*/
struct Course {
    string number;                // e.g., "CSCI200"
    string title;                 // e.g., "Data Structures"
    vector<string> prerequisites; // e.g., {"CSCI100","CSCI101"}
};

/*------------------------------------------------------------
  Small string helpers (trim / uppercase)
------------------------------------------------------------*/
static inline void ltrim(string& s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); }));
}
static inline void rtrim(string& s) {
    s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), s.end());
}
static inline void trim(string& s) { ltrim(s); rtrim(s); }

static inline string upper_copy(string s) {
    for (char& c : s) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    return s;
}

/*------------------------------------------------------------
  Binary Search Tree keyed by Course.number
------------------------------------------------------------*/
struct Node {
    Course data;
    Node* left = nullptr;
    Node* right = nullptr;
    explicit Node(const Course& c) : data(c) {}
};

class CourseBST {
public:
    CourseBST() = default;

    // Disallow copying to avoid double-free
    CourseBST(const CourseBST&) = delete;
    CourseBST& operator=(const CourseBST&) = delete;

    // Allow move semantics
    CourseBST(CourseBST&& other) noexcept : root(other.root) { other.root = nullptr; }
    CourseBST& operator=(CourseBST&& other) noexcept {
        if (this != &other) {
            destroy(root);
            root = other.root;
            other.root = nullptr;
        }
        return *this;
    }

    ~CourseBST() { destroy(root); }

    void clear() {
        destroy(root);
        root = nullptr;
    }

    void insert(const Course& c) { root = insertRec(root, c); }
    bool empty() const { return root == nullptr; }

    // Print alphanumeric (in-order traversal)
    void printInOrder() const { inOrder(root); }

    // Find by course number (exact, caller should uppercase)
    const Course* find(const string& number) const {
        Node* cur = root;
        while (cur) {
            if (number == cur->data.number) return &cur->data;
            if (number < cur->data.number) cur = cur->left;
            else                             cur = cur->right;
        }
        return nullptr;
    }

private:
    Node* root = nullptr;

    static Node* insertRec(Node* node, const Course& c) {
        if (!node) return new Node(c);
        if (c.number < node->data.number) {
            node->left = insertRec(node->left, c);
        }
        else if (c.number > node->data.number) {
            node->right = insertRec(node->right, c);
        }
        else {
            // Duplicate key policy: keep the first one; ignore duplicates.
            // (If you prefer updating title/prereqs, do it here instead.)
        }
        return node;
    }

    static void inOrder(Node* node) {
        if (!node) return;
        inOrder(node->left);
        cout << node->data.number << ", " << node->data.title << '\n';
        inOrder(node->right);
    }

    static void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
};

/*------------------------------------------------------------
  CSV loading
  Expected row: COURSE_NUM, COURSE_TITLE, [PREREQ_1, PREREQ_2, ...]
  Notes: Input assumed simple (no quoted commas inside titles).
------------------------------------------------------------*/
static bool parseLineToCourse(const string& line, Course& out) {
    vector<string> tokens;
    string token;
    stringstream ss(line);
    while (getline(ss, token, ',')) {
        trim(token);
        tokens.push_back(token);
    }
    if (tokens.size() < 2) return false;

    // Skip a header row if present (very basic detection)
    if (tokens[0].size() >= 4 && (upper_copy(tokens[0]) == "COURSE" || upper_copy(tokens[0]) == "COURSE NUMBER")) {
        return false;
    }

    out.number = upper_copy(tokens[0]);
    out.title = tokens[1];

    out.prerequisites.clear();
    for (size_t i = 2; i < tokens.size(); ++i) {
        string p = upper_copy(tokens[i]);
        if (!p.empty()) out.prerequisites.push_back(p);
    }
    return true;
}

static bool loadCoursesFromFile(const string& filename, CourseBST& bst, size_t& countLoaded, vector<Course>& allCourses) {
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Error: Could not open file \"" << filename << "\".\n";
        return false;
    }

    string line;
    countLoaded = 0;
    allCourses.clear();
    size_t lineNum = 0;

    while (getline(in, line)) {
        ++lineNum;
        trim(line);
        if (line.empty()) continue;

        Course c;
        if (!parseLineToCourse(line, c)) {
            // Allow exactly one header row without warning
            if (lineNum > 1) {
                cerr << "Warning: Skipping malformed or header line " << lineNum << ": " << line << '\n';
            }
            continue;
        }

        bst.insert(c);
        allCourses.push_back(c);
        ++countLoaded;
    }

    if (countLoaded == 0) {
        cerr << "Error: No valid course rows were found in the file.\n";
        return false;
    }
    return true;
}

/*------------------------------------------------------------
  Validation pass: report any prerequisites that don't exist
------------------------------------------------------------*/
static size_t validateMissingPrereqs(const vector<Course>& allCourses) {
    unordered_set<string> catalog;
    catalog.reserve(allCourses.size() * 2);

    for (const auto& c : allCourses) catalog.insert(c.number);

    size_t missing = 0;
    for (const auto& c : allCourses) {
        for (const auto& p : c.prerequisites) {
            if (!p.empty() && !catalog.count(p)) {
                ++missing;
                cerr << "Warning: Course " << c.number
                    << " lists missing prerequisite \"" << p << "\".\n";
            }
        }
    }
    return missing;
}

/*------------------------------------------------------------
  Course info printing (prints number & title; flags missing)
------------------------------------------------------------*/
static void printCourseInfo(const CourseBST& bst, const string& rawInput) {
    string key = upper_copy(rawInput);
    const Course* c = bst.find(key);
    if (!c) {
        cout << "Course \"" << rawInput << "\" was not found. Please check the course number.\n";
        return;
    }

    cout << c->number << ", " << c->title << '\n';

    if (c->prerequisites.empty()) {
        cout << "Prerequisites: none\n";
        return;
    }

    cout << "Prerequisites: ";
    for (size_t i = 0; i < c->prerequisites.size(); ++i) {
        const string& pnum = c->prerequisites[i];
        const Course* pc = bst.find(pnum);
        if (pc) {
            // Number and title, as required by spec
            cout << pc->number << ": " << pc->title;
        }
        else {
            cout << pnum << " (missing in dataset)";
        }
        if (i + 1 < c->prerequisites.size()) cout << ", ";
    }
    cout << '\n';
}

/*------------------------------------------------------------
  Menu loop utilities
------------------------------------------------------------*/
static int safeIntChoice() {
    int choice;
    if (cin >> choice) return choice;
    // Clear and discard bad input
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return INT_MIN; // signal bad read
}

int main() {
    cout << "Welcome to the course planner.\n\n";

    CourseBST bst;
    bool dataLoaded = false;
    size_t loadedCount = 0;
    vector<Course> allCourses; // Stored for validation and potential extensions.

    while (true) {
        cout << "1. Load Data Structure.\n";
        cout << "2. Print Course List.\n";
        cout << "3. Print Course.\n";
        cout << "9. Exit\n\n";
        cout << "What would you like to do? ";

        int choice = safeIntChoice();
        cout << '\n';

        if (choice == INT_MIN) {
            cout << "Invalid input. Please enter a number (1, 2, 3, or 9).\n\n";
            continue;
        }

        switch (choice) {
        case 1: {
            cout << "Enter the file name to load (e.g., CS 300 ABCU_Advising_Program_Input.csv): ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush leftover newline
            string filename;
            getline(cin, filename);
            trim(filename);

            // Reset data structure for a fresh load (safe clear)
            bst.clear();
            loadedCount = 0;
            dataLoaded = loadCoursesFromFile(filename, bst, loadedCount, allCourses);

            if (dataLoaded) {
                cout << "Loaded " << loadedCount << " course(s) from \"" << filename << "\".\n";
                size_t bad = validateMissingPrereqs(allCourses);
                if (bad == 0) {
                    cout << "All prerequisites were found in the dataset.\n\n";
                }
                else {
                    cout << bad << " prerequisite reference(s) were missing. See warnings above.\n\n";
                }
            }
            else {
                cout << "No data was loaded.\n\n";
            }
            break;
        }
        case 2: {
            if (!dataLoaded || bst.empty()) {
                cout << "Please load the data structure first (option 1).\n\n";
                break;
            }
            cout << "Here is a sample schedule:\n\n";
            bst.printInOrder();
            cout << "\n";
            break;
        }
        case 3: {
            if (!dataLoaded || bst.empty()) {
                cout << "Please load the data structure first (option 1).\n\n";
                break;
            }
            cout << "What course do you want to know about? ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string query;
            getline(cin, query);
            trim(query);
            cout << '\n';
            if (query.empty()) {
                cout << "Please enter a non-empty course number (e.g., CSCI200).\n\n";
                break;
            }
            printCourseInfo(bst, query);
            cout << "\n";
            break;
        }
        case 9:
            cout << "Thank you for using the course planner!\n";
            return 0;
        default:
            cout << choice << " is not a valid option.\n\n";
            break;
        }
    }
}
