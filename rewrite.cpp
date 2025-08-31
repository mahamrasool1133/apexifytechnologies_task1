#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// Struct must be outside main in C++98
struct Course {
    string grade;
    double ch;
    double gp;
};

// Convert grades to points
bool gradeToPoint(const string &g, double &gp) {
    string s = "";
    for (size_t i = 0; i < g.size(); ++i) {
        s.push_back(toupper(static_cast<unsigned char>(g[i])));
    }

    if (s == "A+" || s == "A") { gp = 4.0; return true; }
    if (s == "A-") { gp = 3.7; return true; }
    if (s == "B+") { gp = 3.3; return true; }
    if (s == "B")  { gp = 3.0; return true; }
    if (s == "B-") { gp = 2.7; return true; }
    if (s == "C+") { gp = 2.3; return true; }
    if (s == "C")  { gp = 2.0; return true; }
    if (s == "C-") { gp = 1.7; return true; }
    if (s == "D+") { gp = 1.3; return true; }
    if (s == "D")  { gp = 1.0; return true; }
    if (s == "F")  { gp = 0.0; return true; }
    return false;
}

int main() {
    cout << "===== CGPA Calculator =====\n";
    int semesters;
    cout << "Enter number of semesters: ";
    while (!(cin >> semesters) || semesters <= 0) {
        cout << "Invalid. Enter a positive integer: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    double totalGradePointsAll = 0.0;
    double totalCreditsAll = 0.0;

    for (int sem = 1; sem <= semesters; ++sem) {
        cout << "\n--- Semester " << sem << " ---\n";
        int n;
        cout << "Enter number of courses this semester: ";
        while (!(cin >> n) || n <= 0) {
            cout << "Invalid. Enter a positive integer: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        vector<Course> courses;
        double semTotalGP = 0.0, semTotalCR = 0.0;

        for (int i = 1; i <= n; ++i) {
            string grade;
            double credits;
            cout << "Course " << i << " grade (A+, A, A-, B+, ... , F): ";
            cin >> grade;
            double gp;
            while (!gradeToPoint(grade, gp)) {
                cout << "Invalid grade. Re-enter (A+, A, A-, B+, ... , F): ";
                cin >> grade;
            }
            cout << "Course " << i << " credit hours: ";
            while (!(cin >> credits) || credits <= 0.0) {
                cout << "Invalid. Enter positive credit hours: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            Course c;
            c.grade = grade;
            c.ch = credits;
            c.gp = gp;
            courses.push_back(c);

            semTotalGP += gp * credits;
            semTotalCR += credits;
        }

        double semGPA = semTotalCR > 0 ? semTotalGP / semTotalCR : 0.0;
        cout << fixed << setprecision(2);
        cout << "\nSemester " << sem << " Summary:\n";
        cout << left << setw(10) << "Course" << setw(10) << "Grade" << setw(15) << "CreditHours" << "GradePoints\n";
        for (size_t i = 0; i < courses.size(); ++i) {
            cout << left << setw(10) << ("#" + string(1, '0' + (i+1)))
                 << setw(10) << courses[i].grade
                 << setw(15) << courses[i].ch
                 << (courses[i].gp * courses[i].ch) << "\n";
        }
        cout << "Semester GPA: " << semGPA << "\n";

        totalGradePointsAll += semTotalGP;
        totalCreditsAll += semTotalCR;
    }

    double cgpa = totalCreditsAll > 0 ? totalGradePointsAll / totalCreditsAll : 0.0;
    cout << "\n==============================\n";
    cout << "Overall CGPA: " << fixed << setprecision(2) << cgpa << "\n";
    cout << "==============================\n";
    return 0;
}

