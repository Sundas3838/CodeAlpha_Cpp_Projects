
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    int n;
    double grade, credit;
    double totalCredits = 0;
    double totalPoints = 0;

    cout << "===== CGPA CALCULATOR =====" << endl;

    cout << "Enter number of courses: ";
    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        cout << "\nCourse " << i << endl;

        cout << "Enter grade point: ";
        cin >> grade;

        cout << "Enter credit hours: ";
        cin >> credit;

        totalPoints += grade * credit;
        totalCredits += credit;
    }

    if (n <= 0 || totalCredits <= 0)
    {
        cout << "Invalid input!" << endl;
        return 0;
    }

    double cgpa = totalPoints / totalCredits;

    cout << "\n===== RESULT =====" << endl;
    cout << "Total Credit Hours: " << totalCredits << endl;
    cout << "Total Grade Points: " << totalPoints << endl;

    cout << fixed << setprecision(2);
    cout << "Semester GPA: " << cgpa << endl;
    cout << "Overall CGPA: " << cgpa << endl;

    return 0;
}

