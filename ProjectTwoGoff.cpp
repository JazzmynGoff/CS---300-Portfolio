//***************** 
// Jazzmyn Goff
// CS - 300
// Professor Thoma
// 12/14/2025
// Project Two - Course Planner using Binary Search Tree
//*****************

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Course structure
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

//Tree Node 
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course c) {
        course = c;
        left = nullptr;
        right = nullptr;
    }
};

//Binary Search Tree structure for storing courses
class CourseBST {
private:
    Node* root;

    //Insert into BST 
    Node* insert(Node* node, Course course) {
        if (node == nullptr) {
            return new Node(course);
        }
        if (course.courseNumber < node->course.courseNumber) {
            node->left = insert(node->left, course);
        } else {
            node->right = insert(node->right, course);
        }
        return node;
    }

    //Search BST 
    Node* search(Node* node, const string& courseNumber) const {
        if (node == nullptr) {
            return nullptr;
        }
        if (courseNumber == node->course.courseNumber) {
            return node;
        }
        if (courseNumber < node->course.courseNumber) {
            return search(node->left, courseNumber);
        }
        return search(node->right, courseNumber);
    }

    //In order traversal 
    void inOrder(Node* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->course.courseNumber << ": " << node->course.courseName << endl;
        inOrder(node->right);
    }

public:
    CourseBST() {
        root = nullptr;
    }

    //Insert course into BST 
    void insert(const Course& course) {
        root = insert(root, course);
    }

    //Search for a course 
    Node* search(const string& number) const {
        return search(root, number);
    }

    //Print sorted list 
    void printCourseList() const {
        if (root == nullptr) {
            cout << "No data loaded. Load a file first." << endl;
        } else {
            cout << "Here is a sample schedule:" << endl;
            inOrder(root);
        }
    }
};


//Split a CSV line into tokens
vector<string> parseLine(const string& line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);

    while (getline(ss, token, ',')) {
        //trim whitespace
        token.erase(0, token.find_first_not_of(" \t\r\n"));
        token.erase(token.find_last_not_of(" \t\r\n") + 1);
        tokens.push_back(token);
    }
    return tokens;
}


//Load file into BST
bool loadFile(const string& filename, CourseBST& tree) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "ERROR: Unable to open file." << endl;
        return false;
    }

    vector<vector<string>> rawLines;
    vector<string> allCourseNumbers;

    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> tokens = parseLine(line);
        if (tokens.size() < 2) {
            cout << "ERROR: Invalid line: " << line << endl;
            continue;
        }
        rawLines.push_back(tokens);
        allCourseNumbers.push_back(tokens[0]);
    }

    file.close();

    //Validate prereqs
    for (const auto& tokens : rawLines) {
        for (size_t i = 2; i < tokens.size(); i++) {
            if (find(allCourseNumbers.begin(), allCourseNumbers.end(),
                     tokens[i]) == allCourseNumbers.end()) {
                cout << "ERROR: Missing prerequisite " << tokens[i]
                     << " for course " << tokens[0] << endl;
            }
        }
    }

    //Build BST
    for (const auto& tokens : rawLines) {
        Course c;
        c.courseNumber = tokens[0];
        c.courseName = tokens[1];
        for (size_t i = 2; i < tokens.size(); i++) {
            c.prerequisites.push_back(tokens[i]);
        }
        tree.insert(c);
    }

    return true;
}


//Print info for a course
void printCourseInfo(const CourseBST& tree, const string& number) {
    string upper = number;
    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);

    Node* node = tree.search(upper);

    if (!node) {
        cout << "Course not found." << endl;
        return;
    }

    Course c = node->course;

    cout << c.courseNumber << ", " << c.courseName << endl;

    if (c.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    } else {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < c.prerequisites.size(); i++) {
            cout << c.prerequisites[i];
            if (i < c.prerequisites.size() - 1) cout << ", ";
        }
        cout << endl;
    }
}


//Display menu
void printMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
}


// Main Program
int main() {
    CourseBST tree;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        printMenu();
        cout << "What would you like to do? ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            string filename;
            cout << "Enter filename: ";
            cin >> filename;
            loadFile(filename, tree);
            break;
        }

        case 2:
            tree.printCourseList();
            break;

        case 3: {
            string course;
            cout << "What course do you want to know about? ";
            cin >> course;
            printCourseInfo(tree, course);
            break;
        }

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}
