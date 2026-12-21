//   Nahomy Ramirez
//   CS-300-11762-M01 DSA: Analysis and Design
//   Professor Nathan Lebel
//   December 11 2026
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to store course information.
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Removes extra spaces from the beginning and end of a string.
string trim(const string& value) {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

// Converts a string to uppercase for case-insensitive comparisons.
string toUpperCase(string value) {
    transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) {
            return static_cast<char>(toupper(c));
        });

    return value;
}

// Finds a course using its course number.
int findCourse(const vector<Course>& courses,
               const string& courseNumber) {

    string searchNumber = toUpperCase(trim(courseNumber));

    for (size_t i = 0; i < courses.size(); i++) {
        if (toUpperCase(courses[i].courseNumber) == searchNumber) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Loads course information from a CSV file.
bool loadCourses(const string& fileName,
                 vector<Course>& courses) {

    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
        cout << "Error: Unable to open file: "
             << fileName << endl;
        return false;
    }

    vector<Course> loadedCourses;
    string line;
    int lineNumber = 0;

    while (getline(inputFile, line)) {
        lineNumber++;

        if (trim(line).empty()) {
            continue;
        }

        stringstream ss(line);
        string field;
        Course course;

        // Read course number.
        if (!getline(ss, field, ',')) {
            cout << "Error: Invalid course number on line "
                 << lineNumber << "." << endl;
            continue;
        }

        course.courseNumber = trim(field);

        // Read course name.
        if (!getline(ss, field, ',')) {
            cout << "Error: Missing course name on line "
                 << lineNumber << "." << endl;
            continue;
        }

        course.courseName = trim(field);

        // Read any prerequisites.
        while (getline(ss, field, ',')) {
            string prerequisite = trim(field);

            if (!prerequisite.empty()) {
                course.prerequisites.push_back(
                    toUpperCase(prerequisite)
                );
            }
        }

        // Validate required fields.
        if (course.courseNumber.empty() ||
            course.courseName.empty()) {
            cout << "Error: Incomplete course information on line "
                 << lineNumber << "." << endl;
            continue;
        }

        // Prevent duplicate course numbers.
        if (findCourse(loadedCourses, course.courseNumber) != -1) {
            cout << "Error: Duplicate course number "
                 << course.courseNumber << "." << endl;
            continue;
        }

        loadedCourses.push_back(course);
    }

    inputFile.close();

    if (loadedCourses.empty()) {
        cout << "Error: No valid courses were found in the file."
             << endl;
        return false;
    }

    // Verify that all prerequisites exist in the course list.
    for (const Course& course : loadedCourses) {
        for (const string& prerequisite : course.prerequisites) {
            if (findCourse(loadedCourses, prerequisite) == -1) {
                cout << "Error: Prerequisite " << prerequisite
                     << " for " << course.courseNumber
                     << " was not found in the file." << endl;
                return false;
            }
        }
    }

    // Replace existing data only after successful loading.
    courses = loadedCourses;

    cout << "Successfully loaded " << courses.size()
         << " courses." << endl;

    return true;
}

// Sorts and displays all courses.
void printCourseList(const vector<Course>& courses) {

    if (courses.empty()) {
        cout << "Please load the course data first." << endl;
        return;
    }

    // Create a sorted copy so the original data remains unchanged.
    vector<Course> sortedCourses = courses;

    sort(sortedCourses.begin(), sortedCourses.end(),
        [](const Course& a, const Course& b) {
            return a.courseNumber < b.courseNumber;
        });

    cout << endl;
    cout << "Here is a sample schedule:" << endl;
    cout << endl;

    for (const Course& course : sortedCourses) {
        cout << course.courseNumber << ", "
             << course.courseName << endl;
    }

    cout << endl;
}

// Displays information about an individual course.
void printCourseInformation(const vector<Course>& courses) {

    if (courses.empty()) {
        cout << "Please load the course data first." << endl;
        return;
    }

    string courseNumber;

    cout << "What course do you want to know about? ";
    cin >> courseNumber;

    int index = findCourse(courses, courseNumber);

    if (index == -1) {
        cout << "Course not found. Please enter a valid course number."
             << endl;
        return;
    }

    const Course& course = courses[index];

    cout << course.courseNumber << ", "
         << course.courseName << endl;

    cout << "Prerequisites:";

    if (course.prerequisites.empty()) {
        cout << " None" << endl;
    }
    else {
        cout << endl;

        for (const string& prerequisite : course.prerequisites) {

            int prerequisiteIndex =
                findCourse(courses, prerequisite);

            if (prerequisiteIndex != -1) {
                cout << prerequisite << ", "
                     << courses[prerequisiteIndex].courseName
                     << endl;
            }
        }
    }

    cout << endl;
}

// Displays the program menu.
void displayMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << endl;
}

// Main function.
int main() {

    vector<Course> courses;
    int option;

    cout << "Welcome to the course planner." << endl;
    cout << endl;

    while (true) {

        displayMenu();

        cout << "What would you like to do? ";

        if (!(cin >> option)) {
            cout << "Invalid input. Please enter a menu number."
                 << endl;

            cin.clear();
            cin.ignore(10000, '\n');
            cout << endl;
            continue;
        }

        cout << endl;

        switch (option) {

            case 1: {
                string fileName;

                cout << "Enter the course data file name: ";
                cin >> fileName;

                loadCourses(fileName, courses);
                cout << endl;
                break;
            }

            case 2:
                printCourseList(courses);
                break;

            case 3:
                printCourseInformation(courses);
                break;

            case 9:
                cout << "Thank you for using the course planner!"
                     << endl;
                return 0;

            default:
                cout << option << " is not a valid option."
                     << endl;
                cout << endl;
                break;
        }
    }

    return 0;
}
