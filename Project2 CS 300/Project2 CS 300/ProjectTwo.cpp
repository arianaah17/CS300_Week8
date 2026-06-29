//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Ariana Hernandez
// Version     : 1.0
// Description : Project Two using Binary Search Tree
//============================================================================



#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

// hold data for a single course
struct Course {
    std::string courseNumber;
    std::string courseTitle;
    std::vector<std::string> prerequisites;
};

// using the biary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    //instantiate empty leaf nodes
    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};


class BinarySearchTree {
private:
    Node* root;

    void destroyTree(Node* node);
    Node* insert(Node* node, Course course);
    void inOrderPrint(Node* node) const;
    Node* search(Node* node, const std::string& courseNumber) const;

public:
    BinarySearchTree();
    ~BinarySearchTree();

    void clear();
    bool isEmpty() const;
    void insert(Course course);
    void printAlphanumeric() const;
    Node* search(const std::string& courseNumber) const;
};

void displayMenu();
void loadCourseData(const std::string& filename, BinarySearchTree& bst);
void printCourseInformation(const BinarySearchTree& bst);
std::string toUpperCase(std::string str);

int main() {
    // data structure holding course objects
    BinarySearchTree bst;
    std::string filename;
    int choice = 0;

    std::cout << "Welcome to the Academic Advisor Course Planner.\n";

    // loop running until Option 9 is selected
    while (choice != 9) {
        displayMenu();
        std::cout << "What would you like to do? ";

        // Input validation for non-integer menu items
        if (!(std::cin >> choice)) {
            std::cout << "\nError: Invalid entry. Please enter a valid number matching the menu options.\n\n";
            std::cin.clear(); // clearsthe error flag
            std::cin.ignore(10000, '\n'); // clears the input buffers
            continue;
        }

        switch (choice) {
        case 1:
            std::cout << "Enter the file name containing course data: ";
            std::cin >> filename;
            loadCourseData(filename, bst);
            break;

        case 2:
            if (bst.isEmpty()) {
                std::cout << "\nError: No data available. You must load file data (Option 1) first.\n\n";
            }
            else {
                std::cout << "\nHere is the alphanumeric schedule:\n";
                bst.printAlphanumeric();
                std::cout << "\n";
            }
            break;

        case 3:
            printCourseInformation(bst);
            break;

        case 9:
            std::cout << "Thank you for using the course planner. Goodbye!\n";
            break;

        default:
            std::cout << "\n" << choice << " is not a valid option. Please choose 1, 2, 3, or 9.\n\n";
            break;
        }
    }

    return 0;
}


BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// deletes allocated memory
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// allow reloading a new file securely
void BinarySearchTree::clear() {
    destroyTree(root);;
    root = nullptr;
}

bool BinarySearchTree::isEmpty() const {
    return root == nullptr;
}

void BinarySearchTree::insert(Course course) {
    root = insert(root, course);
}

//  handling left/right branch node splits
Node* BinarySearchTree::insert(Node* node, Course course) {
    if (node == nullptr) {
        return new Node(course);
    }

    // sorting comparisons
    if (course.courseNumber < node->course.courseNumber) {
        node->left = insert(node->left, course);
    }
    else {
        node->right = insert(node->right, course);
    }
    return node;
}

void BinarySearchTree::printAlphanumeric() const {
    inOrderPrint(root);
}

//traversal visits:left child to current node to right child
// values sorted in ascending order
void BinarySearchTree::inOrderPrint(Node* node) const {
    if (node == nullptr) return;

    inOrderPrint(node->left);
    std::cout << node->course.courseNumber << ", " << node->course.courseTitle << "\n";
    inOrderPrint(node->right);
}

Node* BinarySearchTree::search(const std::string& courseNumber) const {
    return search(root, courseNumber);
}

Node* BinarySearchTree::search(Node* node, const std::string& courseNumber) const {
    if (node == nullptr || node->course.courseNumber == courseNumber) {
        return node;
    }

    if (courseNumber < node->course.courseNumber) {
        return search(node->left, courseNumber);
    }
    return search(node->right, courseNumber);

  }

void displayMenu() {
    std::cout << "=========================================\n";
    std::cout << "1. Load Data Structure.\n";
    std::cout << "2. Print Course List.\n";
    std::cout << "3. Print Course.\n";
    std::cout << "9. Exit.\n";
    std::cout << "=========================================\n";
}



void loadCourseData(const std::string& filename, BinarySearchTree& bst) {
    std::ifstream file(filename);

    // if file paths or names are invalid
    if (!file.is_open()) {
        std::cout << "\nError: Could not open file '" << filename << "'. Please check the path and try again.\n\n";
        return;
    }

    // clear previous node  before performing new nodes
    bst.clear();
    int loadedCount = 0;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        // Tokenize line based on comma separators
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        // Validate structure requirements
        if (tokens.size() < 2) {
            std::cout << "Warning: Skipping poorly formatted line -> " << line << "\n";
            continue;
        }

        Course currentCourse;
        currentCourse.courseNumber = toUpperCase(tokens[0]);
        currentCourse.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); ++i) {
            currentCourse.prerequisites.push_back(toUpperCase(tokens[i]));
        }

        bst.insert(currentCourse);
        loadedCount++;
    }

    file.close();
    std::cout << "\nData successfully loaded. Total courses parsed: " << loadedCount << "\n\n";
}

/**
 * Prompts user for a course number and outputs its descriptive title and explicit prerequisites.
 */
void printCourseInformation(const BinarySearchTree& bst) {
    if (bst.isEmpty()) {
        std::cout << "\nError: No data available. You must load file data.\n\n";
        return;
    }

    std::string searchCode;
    std::cout << "What course do you want to look up? ";
    std::cin >> searchCode;

    // code to uppercase to guarantee case-insensitive matches
    searchCode = toUpperCase(searchCode);

    // tree search algorithm
    Node* matchedNode = bst.search(searchCode);

    if (matchedNode == nullptr) {
        std::cout << "\nError: Course '" << searchCode << "' not found in our logs.\n\n";
        return;
    }

    const Course& matchedCourse = matchedNode->course;
    std::cout << "\n" << matchedCourse.courseNumber << ", " << matchedCourse.courseTitle << "\n";
    std::cout << "Prerequisites: ";

    if (matchedCourse.prerequisites.empty()) {
        std::cout << "None\n\n";
    }
    else {
        for (size_t i = 0; i < matchedCourse.prerequisites.size(); ++i) {
            std::string prereqCode = matchedCourse.prerequisites[i];
            std::cout << prereqCode;

            // show prerequisite full text names
            Node* prereqNode = bst.search(prereqCode);
            if (prereqNode != nullptr) {
                std::cout << " (" << prereqNode->course.courseTitle << ")";
            }

            if (i < matchedCourse.prerequisites.size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "\n\n";
    }
}

std::string toUpperCase(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}
