#include "Admin.h"
#include <iostream>
#include <fstream>
using namespace std;

// Constructor
Admin::Admin() {}

// Admin login
bool Admin::loginAdmin()
{
    string email, pass;
    cout << "Enter Admin Email: ";
    cin >> email;

    if (email.find("@student.bahria.edu.pk") == string::npos)
    {
        cout << "Invalid email format!" << endl;
        return false;
    }

    cout << "Enter Password: ";
    cin >> pass;

    if (pass == "daudxharis")
    {
        isLoggedIn = true;
        cout << "Admin login successful." << endl;
        return true;
    }
    else
    {
        cout << "Wrong password!" << endl;
        return false;
    }
}

// Student creation
void Admin::createStudent()
{
    if (!isLoggedIn)
    {
        cout << "Please login first." << endl;
        return;
    }

    cout << "Enter Student Enrollment (01-12345): ";
    cin >> Enrollment_No;

    if (Enrollment_No.length() != 8 || Enrollment_No[2] != '-')
    {
        cout << "Invalid Enrollment format!" << endl;
        return;
    }

    string fileName = Enrollment_No + ".txt";
    ifstream inFile(fileName);
    if (inFile.is_open())
    {
        cout << "Student already exists." << endl;
        inFile.close();
        return;
    }
    inFile.close();

    cin.ignore();
    cout << "Enter Student Name: ";
    getline(cin, User_Name);

    cout << "Set Password (min 7 chars): ";
    getline(cin, User_Password);
    if (User_Password.length() < 7)
    {
        cout << "Password too short!" << endl;
        return;
    }

    ofstream outFile(fileName);
    outFile << User_Name << endl;
    outFile << Enrollment_No << endl;
    outFile << User_Password << endl;
    outFile.close();

    cout << "Student account created successfully." << endl;
}

// Faculty creation (EMAIL FIX)
void Admin::createFaculty()
{
    if (!isLoggedIn)
    {
        cout << "Please login first." << endl;
        return;
    }

    string email;
    cout << "Enter Faculty Email (name@student.bahria.edu.pk): ";
    cin >> email;

    if (email.find("@student.bahria.edu.pk") == string::npos)
    {
        cout << "Invalid email format!" << endl;
        return;
    }

    string fileName = email + "_faculty.txt";

    ifstream inFile(fileName);
    if (inFile.is_open())
    {
        cout << "Faculty already exists." << endl;
        inFile.close();
        return;
    }
    inFile.close();

    cin.ignore();
    cout << "Enter Faculty Name: ";
    getline(cin, User_Name);

    cout << "Set Password (min 7 chars): ";
    getline(cin, User_Password);
    if (User_Password.length() < 7)
    {
        cout << "Password too short!" << endl;
        return;
    }

    ofstream outFile(fileName);
    outFile << User_Name << endl;
    outFile << email << endl; // store email
    outFile << User_Password << endl;
    outFile.close();

    cout << "Faculty account created successfully." << endl;
}

// Remove student
void Admin::removeStudent()
{
    cout << "Enter Student Enrollment to remove: ";
    cin >> Enrollment_No;
    string fileName = Enrollment_No + ".txt";
    if (remove(fileName.c_str()) == 0)
        cout << "Student removed successfully." << endl;
    else
        cout << "Student not found." << endl;
}

// Remove faculty
void Admin::removeFaculty()
{
    cout << "Enter Faculty Email to remove: ";
    cin >> Enrollment_No;
    string fileName = Enrollment_No + "_faculty.txt";
    if (remove(fileName.c_str()) == 0)
        cout << "Faculty removed successfully." << endl;
    else
        cout << "Faculty not found." << endl;
}

// Reset password
void Admin::resetPassword()
{
    cout << "Enter Enrollment/Email to reset password: ";
    cin >> Enrollment_No;
    string fileName = Enrollment_No + ".txt";

    ifstream inFile(fileName);
    if (!inFile.is_open())
    {
        fileName = Enrollment_No + "_faculty.txt";
        inFile.open(fileName);
        if (!inFile.is_open())
        {
            cout << "User not found." << endl;
            return;
        }
    }

    getline(inFile, User_Name);
    getline(inFile, Enrollment_No);
    getline(inFile, User_Password);
    inFile.close();

    cout << "Enter new password (min 7 chars): ";
    cin.ignore();
    getline(cin, User_Password);
    if (User_Password.length() < 7)
    {
        cout << "Password too short!" << endl;
        return;
    }

    ofstream outFile(fileName);
    outFile << User_Name << endl;
    outFile << Enrollment_No << endl;
    outFile << User_Password << endl;
    outFile.close();

    cout << "Password reset successfully." << endl;
}

// Admin menu (LOGIN-FIRST)
void Admin::displayMenu()
{
    int choice;
    do
    {
        if (!isLoggedIn)
        {
            cout << "1. Login\n2. Exit\nEnter choice: ";
            cin >> choice;
            if (choice == 1) loginAdmin();
            else if (choice == 2) break;
        }
        else
        {
            cout << "\n//--- Admin Menu ---//\n";
            cout << "1. Create Student\n2. Create Faculty\n3. Remove Student\n4. Remove Faculty\n5. Reset Password\n6. Logout\nEnter choice: ";
            cin >> choice;

            if (choice == 1) createStudent();
            else if (choice == 2) createFaculty();
            else if (choice == 3) removeStudent();
            else if (choice == 4) removeFaculty();
            else if (choice == 5) resetPassword();
            else if (choice == 6)
            {
                isLoggedIn = false;
                cout << "Admin logged out." << endl;
            }
        }
    } while (true);
}
