
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    string username, password;
    string savedUser, savedPass;
    int choice;

    cout << "===== LOGIN AND REGISTRATION SYSTEM =====" << endl;
    cout << "1. Register" << endl;
    cout << "2. Login" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1)
    {
        cout << "Enter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        ifstream check("users.txt");
        bool exists = false;

        while (check >> savedUser >> savedPass)
        {
            if (savedUser == username)
                exists = true;
        }
        check.close();

        if (exists)
        {
            cout << "Username already exists!" << endl;
        }
        else
        {
            ofstream file("users.txt", ios::app);
            file << username << " " << password << endl;
            file.close();

            cout << "Registration successful!" << endl;
        }
    }
    else if (choice == 2)
    {
        cout << "Enter username: ";
        cin >> username;

        cout << "Enter password: ";
        cin >> password;

        ifstream file("users.txt");
        bool found = false;

        while (file >> savedUser >> savedPass)
        {
            if (savedUser == username &&
                savedPass == password)
            {
                found = true;
                break;
            }
        }
        file.close();

        if (found)
            cout << "Login successful!" << endl;
        else
            cout << "Invalid username or password!" << endl;
    }
    else
    {
        cout << "Invalid choice!" << endl;
    }

    return 0;
}

