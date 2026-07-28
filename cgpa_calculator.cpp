#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Course {
    string name;
    char grade;
    int creditHours;
    double gradePoints;
};

double getGradePoints(char grade) {
    switch (toupper(grade)) {
        case 'A': return 4.0;
        case 'B': return 3.0;
        case 'C': return 2.0;
        case 'D': return 1.0;
        case 'F': return 0.0;
        default: return 0.0;
    }
}

bool isValidGrade(char grade) {
    char upperGrade = toupper(grade);
    return (upperGrade == 'A' || upperGrade == 'B' || upperGrade == 'C' || 
            upperGrade == 'D' || upperGrade == 'F');
}

int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

void displayCourseGrades(const vector<Course>& courses) {
    cout << "\n========================================";
    cout << "\n         INDIVIDUAL COURSE GRADES       ";
    cout << "\n========================================";
    cout << "\n" << left << setw(25) << "Course Name" 
         << setw(10) << "Grade" 
         << setw(15) << "Credit Hours" 
         << "Grade Points";
    cout << "\n----------------------------------------";
    
    for (const auto& course : courses) {
        cout << "\n" << left << setw(25) << course.name 
             << setw(10) << course.grade 
             << setw(15) << course.creditHours 
             << fixed << setprecision(2) << course.gradePoints;
    }
    cout << "\n----------------------------------------\n";
}

int main() {
    int numCourses;
    vector<Course> courses;
    double totalCredits = 0;
    double totalGradePoints = 0;
    
    cout << "\n========================================";
    cout << "\n         CGPA CALCULATOR               ";
    cout << "\n========================================";
    
    do {
        numCourses = getValidInt("\nEnter the number of courses: ");
        if (numCourses <= 0) {
            cout << "Please enter a positive number!\n";
        }
    } while (numCourses <= 0);
    
    for (int i = 0; i < numCourses; i++) {
        Course course;
        
        cout << "\n--- Course " << (i + 1) << " ---";
        cout << "\nEnter course name: ";
        
        // Use getline to read the entire course name
        getline(cin, course.name);
        
        do {
            cout << "Enter grade (A, B, C, D, F): ";
            cin >> course.grade;
            
            if (!isValidGrade(course.grade)) {
                cout << "Invalid grade! Please enter A, B, C, D, or F.\n";
            }
            // Clear the buffer but keep it for the next input
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (!isValidGrade(course.grade));
        
        do {
            course.creditHours = getValidInt("Enter credit hours: ");
            if (course.creditHours <= 0) {
                cout << "Please enter positive credit hours!\n";
            }
        } while (course.creditHours <= 0);
        
        course.gradePoints = getGradePoints(course.grade) * course.creditHours;
        totalCredits += course.creditHours;
        totalGradePoints += course.gradePoints;
        courses.push_back(course);
    }
    
    double gpa = (totalCredits > 0) ? (totalGradePoints / totalCredits) : 0;
    double cgpa = gpa;
    
    cout << "\n========================================";
    cout << "\n              RESULTS                   ";
    cout << "\n========================================";
    
    displayCourseGrades(courses);
    
    cout << "\nSUMMARY:";
    cout << "\nTotal Credits: " << fixed << setprecision(2) << totalCredits;
    cout << "\nTotal Grade Points: " << fixed << setprecision(2) << totalGradePoints;
    cout << "\n----------------------------------------";
    cout << fixed << setprecision(2);
    cout << "\nSemester GPA: " << gpa;
    cout << "\nOverall CGPA: " << cgpa;
    cout << "\n========================================";
    
    cout << "\n\nACADEMIC STANDING: ";
    if (cgpa >= 3.5) {
        cout << "First Class Honors (Excellent)";
    } else if (cgpa >= 3.0) {
        cout << "Second Class Honors - Upper Division (Very Good)";
    } else if (cgpa >= 2.5) {
        cout << "Second Class Honors - Lower Division (Good)";
    } else if (cgpa >= 2.0) {
        cout << "Third Class (Satisfactory)";
    } else {
        cout << "Needs Improvement (Unsatisfactory)";
    }
    cout << "\n========================================\n";
    
    return 0;
}
