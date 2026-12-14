#include <iostream>
#include <conio.h>
#include <iomanip>
#include <fstream>
using namespace std;

// Banner for UET LMS
void banner()
{
    cout << right << setw(70) << "***********************************************" << endl;
    cout << right << setw(70) << "*           Welcome To UET LMS Portal         *" << endl;
    cout << right << setw(70) << "***********************************************" << endl;
    cout << endl;
}

// banner for authentification
void authentification_banner()
{
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "     Authentification Menu  " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

// authentification Menu
string authentification_menu()
{
    string choice;

    cout << endl;
    cout << "Select one of the Following Options.. " << endl;
    cout << endl;
    cout << "1. Log In" << endl;
    cout << "2. Sign Up" << endl;
    cout << "3. Exit" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

// Role Menu(admin, instructor,student)
string role_menu()
{
    system("cls");
    string choice;
    cout << endl;
    cout << right << setw(70) << "************** Select Your Role ***************" << endl;

    cout << endl;
    cout << "Select one of the following Roles: " << endl;
    cout << "1. Admin" << endl;
    cout << "2. Instructor" << endl;
    cout << "3. Student" << endl;
    cout << "4. Exit" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

// banner for Admin Loggin
void admin_login_banner()
{
    system("cls");
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Admin Login         " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

// Admin Login
bool admin_login(string email[], string pass[], string filename)
{
    const int size = 100;
    admin_login_banner();    // Admin Dashboard Banner
    string e_mail, password; // the email which will enter user

    string file_email, file_pass;

    int attempts = 3; // Admin login attempts
    cout << "Dear User! You have Three attempts to login " << endl;
    cout << endl;

    cin.ignore(1000, '\n');
    // For three Attempts
    for (int i = 1; i <= 3; i++)
    {
        cout << "Enter Admin Email: ";
        getline(cin, e_mail);

        cout << "Enter Admin Password: ";
        getline(cin, password);

        // File handling that Read existing login credentials
        fstream file;
        file.open(filename, ios::in);

        bool found = false;

        while (getline(file, file_email))
        {
            getline(file, file_pass);

            if (e_mail == file_email && password == file_pass)
            {
                found = true;
                break;
            }
        }

        file.close();

        if (found)
        {
            cout << "Login Successfully!";
        }
        else
        {
            cout << "Invalid Email or Password!";
        }
    }

    // To check each index in admin email and pass
    for (int i = 0; i < size; i++)
    {
        if (email[i] == e_mail && pass[i] == password)
        {
            cout << endl;
            cout << right << setw(70) << "******** You have Successfully Logged In ********" << endl;

            system("pause");
            return true;
        }
    }

    attempts--;

    if (attempts != 0)
    {
        cout << endl;
        cout << right << setw(85) << "********** Incorrect Admin Email or Admin Password **********" << endl;
        cout << endl;
        cout << "You have " << attempts << " attempts Left" << endl;
    }

    if (attempts == 0)
    {
        cout << endl;
        cout << right << setw(75) << "******** Incorrect Login Attempts ********" << endl;
        cout << endl;
        cout << right << setw(85) << "******** You Have Been Logged Out From The Admin Menu ********" << endl;
        return false;
    }
    return false;
}

void admin_dashboard()
{
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Admin Dashboard     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

string admin_menu()
{
    system("cls");
    admin_dashboard();

    string choice;

    cout << "Select One of The Following Options.." << endl;
    cout << endl;
    cout << "1. Add Student" << endl;
    cout << "2. Update Student Data" << endl;
    cout << "3. Delete Student" << endl;
    cout << "4. Search Student" << endl;
    cout << "5. List All Students with Grade" << endl;
    cout << "6. Logout" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

void instructor_login_banner()
{
    system("cls");
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "       Instructor Login     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

bool instructor_login(string email[], string pass[])
{
    instructor_login_banner();
    string e_mail, password;
    const int size = 100;

    int attempts = 3; // Instructor login attempts
    cout << "Dear User! You have three attempts to login " << endl;
    cout << endl;

    for (int i = 1; i <= 3; i++)
    {
        cout << "Enter Instructor Email: ";
        cin >> e_mail;

        cout << "Enter Instructor Password: ";
        cin >> password;

        for (int i = 0; i < size; i++)
        {
            if (email[i] == e_mail && pass[i] == password)
            {
                cout << endl;
                cout << right << setw(70) << "******** You have Successfully Logged In ********" << endl;
                system("pause");
                return true;
            }
        }
        attempts--;

        if (attempts != 0)
        {
            cout << endl;
            cout << right << setw(85) << "********** Incorrect Instructor Email or Password **********" << endl;
            cout << endl;
            cout << "You have " << attempts << " attempts Left" << endl;
        }

        if (attempts == 0)
        {
            cout << endl;
            cout << right << setw(70) << "******** Incorrect Login Attempts ********" << endl;
            cout << endl;
            cout << right << setw(85) << "******** You Have Been Logged Out From The Instructor Menu ********" << endl;
            return false;
        }
    }
    return false; // Executes when naturally for loop completes
}

void instructor_dashboard()
{
    system("cls");
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "     Instructor Dashboard   " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

string instructor_menu()
{
    instructor_dashboard();
    string choice;

    cout << "Select one of The Following Options.. " << endl;
    cout << endl;
    cout << "1. View All Students" << endl;
    cout << "2. Search Student" << endl;
    cout << "3. Update Student Marks" << endl;
    cout << "4. View Student grade" << endl;
    cout << "5. Class Statistics" << endl;
    cout << "6. Logout" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

void student_login_banner()
{
    system("cls");
    cout << endl;
    cout << right << setw(60) << "-----------------------------" << endl;
    cout << right << setw(60) << "         Student Login       " << endl;
    cout << right << setw(60) << "-----------------------------" << endl;
    cout << endl;
}

bool student_login(string email[], string pass[])
{
    student_login_banner();
    string e_mail, password;

    // maximum 100 Students
    const int size = 100;

    int attempts = 3; // Student login attempts

    cout << "Dear Student! You have three attempts to login " << endl;
    cout << endl;

    for (int i = 1; i <= 3; i++)
    {
        cout << "Enter Student Email: ";
        cin >> e_mail;

        cout << "Enter Email Password: ";
        cin >> password;

        for (int i = 0; i < size; i++)
        {
            if (email[i] == e_mail && pass[i] == password)
            {
                cout << endl;
                cout << right << setw(70) << "******** You have Successfully Logged In ********" << endl;
                system("pause");
                return true;
            }
        }

        attempts--;
        cout << endl;
        cout << right << setw(85) << "********** Incorrect Student Email or Student Password **********" << endl;
        cout << endl;

        if (attempts != 0)
        {
            cout << "You have " << attempts << " attempts Left" << endl;
        }

        if (attempts == 0)
        {
            return false;
        }
    }
}

void student_dashboard()
{
    system("cls");
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "      Student Dashboard     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

string student_menu()
{
    student_dashboard();
    string choice;

    cout << "Select One of The Following Options.." << endl;
    cout << endl;
    cout << "1. View My Profile" << endl;
    cout << "2. View My Marks" << endl;
    cout << "3. View My Grade" << endl;
    cout << "4. Logout" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

// Yahan Tak Login or Menus Thy
char grade_cal(int marks)
{
    char grade;

    if (marks > 85)
        grade = 'A';
    else if (marks > 65)
        grade = 'B';
    else if (marks > 50)
        grade = 'C';
    else if (marks > 30)
        grade = 'D';
    else
        grade = 'F';

    return grade;
}

void admin_signup_banner()
{
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "         Admin Signup       " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

void instructor_signup_banner()
{
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "      Instructor Signup     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

void student_signup_banner()
{
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Student Signup      " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
}

bool signup(string email[], string password[], int size, string filename)
{
    fstream file;
    file.open(filename, ios::app);

    string e_mail, pass;

    cout << "Choose Email: ";
    cin.ignore();
    getline(cin, e_mail);

    file << e_mail;
    file << endl;

    cout << endl;
    cout << "Choose Password: ";
    getline(cin, pass);

    file << pass;
    file << endl;

    file.close();

    for (int i = 0; i < size; i++)
    {
        if (email[i] == "NV" && password[i] == "NV")
        {
            email[i] = e_mail;
            password[i] = pass;

            return true;
        }
    }
    return false;
}

// Class Statistics Menu
string class_statistics_dashboard()
{
    string choice;
    cout << endl;
    cout << "Select one of the following options from the Menu..." << endl;
    cout << "1.Total Students" << endl;
    cout << "2.Average Marks" << endl;
    cout << "3.Overall Class Percentage" << endl;
    cout << "4.Highest Marks" << endl;
    cout << "5.Lowest Marks" << endl;
    cout << "6. Exit From Class Statistics" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}
string menu()
{
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "          Main Menu         " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;

    cout << "Select one of the following options from the Menu..." << endl;
    cout << "1. Add Student" << endl;
    cout << "2. Update Data" << endl;
    cout << "3. Delete name" << endl;
    cout << "4. Search name" << endl;
    cout << "5. List of All Students with Grade" << endl;
    cout << "6. Class Statistics" << endl;
    cout << "7. Exit";
    cout << endl;

    string choice;
    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

void student_list_banner()
{
    cout << endl;
    cout << " ---------------------------------------------------------- " << endl;
    cout << " ------------- List of All Students with Grade ------------ " << endl;
    cout << " ---------------------------------------------------------- " << endl;
    cout << endl;
}

void add_student_banner()
{
    cout << endl;
    cout << " -------------------------------------- " << endl;
    cout << " ------------- ADD STUDENT ------------ " << endl;
    cout << " -------------------------------------- " << endl;
    cout << endl;
}

void student_record_banner()
{
    system("cls");
    cout << endl;
    cout << " ---------------------------------------- " << endl;
    cout << " ------------ STUDENT RECORD ------------ " << endl;
    cout << " ---------------------------------------- " << endl;
}

void update_record_banner()
{
    system("cls");
    cout << endl;
    cout << " ---------------------------------------- " << endl;
    cout << " ------------ UPDATE RECORD ------------- " << endl;
    cout << " ---------------------------------------- " << endl;
}

int main()
{
    system("cls");
    string name[100];
    string reg_no[100];
    int marks[100];

    const int size = 100;

    string admin_email[size];
    string admin_pass[size];
    string instructor_email[size];
    string instructor_pass[size];
    string student_email[size];
    string student_pass[size];

    for (int i = 0; i < size; i++)
    {
        admin_email[i] = "NV";
        admin_pass[i] = "NV";

        instructor_email[i] = "NV";
        instructor_pass[i] = "NV";

        student_email[i] = "NV";
        student_pass[i] = "NV";
    }

    for (int i = 0; i < 100; i++)
    {
        name[i] = "NV";
        reg_no[i] = "NV";
        marks[i] = -1;
    }

    int std_count = 0;

    banner(); // Main Banner
    authentification_banner();

    while (true) // For login, signup and exit
    {
        // Authentification Menu
        string result = authentification_menu();

        // Log In
        if (result == "1")
        {
            string choice = role_menu(); // main choice Menu

            // Login in Admin Role
            if (choice == "1")
            {
                bool result = admin_login(admin_email, admin_pass,"admin.txt"); // Admin Login
                while (true)
                {
                    if (result)
                    {
                        string choice = admin_menu();

                        // Add A Student
                        if (choice == "1")
                        {
                            bool added = false;

                            string reg_No;
                            int Marks;
                            for (int i = 0; i < 100; i++)
                            {
                                if (name[i] == "NV" && reg_no[i] == "NV" && marks[i] == -1)
                                {
                                    add_student_banner();
                                    cout << "Enter Full Name: ";
                                    cin.ignore(1000, '\n');
                                    getline(cin, name[i]);

                                    while (true)
                                    {
                                        bool is_found = false; // To check that enterered RegNO already exists or not

                                        cout << "Enter Registration Number: ";
                                        cin >> reg_No;

                                        for (int j = 0; j < i; j++)
                                        {
                                            if (reg_no[j] == reg_No)
                                            {
                                                cout << endl;
                                                cout << "Student with that Registration Number already Exists" << endl;
                                                is_found = true;
                                                break;
                                            }
                                        }
                                        if (!is_found)
                                        {
                                            reg_no[i] = reg_No;
                                            break;
                                        }
                                    }

                                    while (true)
                                    {
                                        cout << "Enter Marks(Out of 100): ";
                                        cin >> Marks;

                                        if (Marks > -1 and Marks <= 100)
                                        {
                                            marks[i] = Marks;
                                            cout << endl;
                                            cout << right << setw(70) << "******** Student is Added Succesfully ********" << endl;
                                            cout << endl;
                                            break;
                                        }
                                        else
                                        {
                                            cout << endl;
                                            cout << "Marks Should Be in a Range (0 to 100) " << endl;
                                        }
                                    }

                                    added = true;
                                    break;
                                }
                            }
                            if (added == false)
                            {
                                cout << "Memory is Full. Student cannot be Added" << endl;
                            }
                        }

                        // update Record of a student
                        else if (choice == "2")
                        {
                            string regNo, new_regNo, new_name;
                            int new_marks;
                            bool edit = false;

                            cout << right << setw(70) << "**************** UPDATE RECORD ****************" << endl;
                            cout << "Enter Registration Number to Search: ";
                            cin >> regNo;

                            for (int i = 0; i < 100; i++)
                            {
                                if (reg_no[i] == regNo)
                                {
                                    cout << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " ------------ STUDENT RECORD ------------ " << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " Student Name: " << name[i] << endl;
                                    cout << " Student Marks: " << marks[i] << endl;
                                    cout << endl;

                                    cout << "Enter New Name to Update: ";
                                    cin >> new_name;

                                    name[i] = new_name;

                                    cout << "Enter Student New Marks: ";
                                    cin >> new_marks;

                                    marks[i] = new_marks;

                                    cout << right << setw(70) << "**************** UPDATED SUCCESSFULLY****************";
                                    edit = true;
                                    break;
                                }
                            }

                            if (!edit)
                            {
                                cout << "\nSorry!No Student Exists with that Registration Number." << endl;
                            }
                        }

                        // Delete Student Record
                        else if (choice == "3")
                        {
                            bool found = false;
                            string Reg_no;

                            cout << right << setw(70) << "**************** DELETE STUDENT ****************" << endl;

                            cout << "Enter Registration Number: ";
                            cin >> Reg_no;

                            for (int i = 0; i < 100; i++)
                            {
                                if (reg_no[i] == Reg_no)
                                {
                                    cout << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " ------------ STUDENT RECORD ------------ " << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " Student Name: " << name[i] << endl;
                                    cout << " Student Marks: " << marks[i] << endl;
                                    cout << endl;
                                    cout << "Press any key to Delete Record....";
                                    cout << endl;

                                    getch();

                                    name[i] = "NV";
                                    reg_no[i] = "NV";
                                    marks[i] = -1;
                                    cout << "Record is Deleted Succesfully.." << endl;
                                    found = true;
                                    break;
                                }
                            }
                            if (!found)
                            {
                                cout << "Student Record Not Found..";
                            }
                        }

                        // to Search Record
                        else if (choice == "4")
                        {
                            bool is_found = false;
                            string Reg_no;

                            cout << "Enter Registration Number To Search: ";
                            cin >> Reg_no;

                            for (int i = 0; i < 100; i++)
                            {
                                if (reg_no[i] == Reg_no)
                                {
                                    cout << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " ------------ STUDENT RECORD ------------ " << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " Student Name: " << name[i] << endl;
                                    cout << " Student Marks: " << marks[i] << endl;
                                    cout << endl;
                                    is_found = true;
                                    break;
                                }
                            }
                            if (!is_found)
                            {
                                cout << "******** Record Not Found ********" << endl;
                                cout << endl;
                            }
                        }

                        // List of all students with Grade
                        else if (choice == "5")
                        {
                            bool is_found = false;

                            for (int i = 0; i < 100; i++)
                            {
                                if (name[i] != "NV" && marks[i] != -1)
                                {
                                    student_list_banner();
                                    cout << left << setw(15) << "Name" << right << setw(10) << "REG.No" << right << setw(10) << "Grade" << endl;
                                    cout << endl;
                                    break;
                                }
                            }
                            for (int i = 0; i < 100; i++)
                            {

                                if (name[i] != "NV" && marks[i] != -1)
                                {
                                    char grade = grade_cal(marks[i]);
                                    cout << left << setw(15) << name[i] << right << setw(10) << reg_no[i] << right << setw(10) << grade << endl;
                                    is_found = true;
                                }
                            }
                            if (!is_found)
                            {
                                cout << right << setw(70) << "****** No Student Exist in this System ******" << endl;
                                cout << endl;
                            }
                        }

                        // To Logout from the Admin dashboard
                        else if (choice == "6")
                        {
                            cout << endl;
                            cout << right << setw(70) << "******** You Have Been Logged Out ********" << endl;
                            cout << endl;
                            break;
                        }
                        // Wrong Input in a admin menu
                        else
                        {
                            cout << endl;
                            cout << right << setw(70) << "******** Incorrect Input ********" << endl;
                            cout << endl;
                        }
                    }
                    if (!result)
                    {
                        break;
                    }
                }
            }
            // Log in in Instructor role
            else if (choice == "2")
            {
                // Instructor Log IN
                bool result = instructor_login(instructor_email, instructor_pass);

                while (result) // To keep in a Instructor Dashboard Untill enters 6
                {
                    if (result)
                    {
                        string choice = instructor_menu();

                        // View All Students
                        if (choice == "1")
                        {
                            bool is_found = false;

                            for (int i = 0; i < 100; i++)
                            {
                                if (name[i] != "NV" && marks[i] != -1)
                                {
                                    student_list_banner();
                                    cout << left << setw(15) << "Name" << right << setw(10) << "Reg.No" << right << setw(10) << "Grade" << endl;
                                    cout << endl;
                                    break;
                                }
                            }
                            for (int i = 0; i < 100; i++)
                            {

                                if (name[i] != "NV" && marks[i] != -1)
                                {
                                    char grade = grade_cal(marks[i]);
                                    cout << left << setw(15) << name[i] << right << setw(10) << reg_no[i] << right << setw(10) << grade << endl;
                                    is_found = true;
                                }
                            }
                            if (!is_found)
                            {
                                cout << right << setw(70) << "****** No Student Exist in this System ******" << endl;
                                cout << endl;
                            }
                        }
                        // Search Student
                        else if (choice == "2")
                        {
                            bool is_found = false;
                            string Reg_no;

                            cout << "Enter Registration Number To Search: ";
                            cin >> Reg_no;

                            for (int i = 0; i < 100; i++)
                            {
                                if (reg_no[i] == Reg_no)
                                {
                                    student_record_banner();
                                    cout << " Student Name: " << name[i] << endl;
                                    cout << " Student Marks: " << marks[i] << endl;
                                    cout << endl;
                                    is_found = true;
                                    break;
                                }
                            }
                            if (!is_found)
                            {
                                cout << "******** Record Not Found ********" << endl;
                                cout << endl;
                            }
                        }

                        // Update Student Marks
                        else if (choice == "3")
                        {
                            string regNo, new_regNo, new_name;
                            int new_marks;
                            bool edit = false;

                            update_record_banner();
                            cout << "Enter Registration Number to Search: ";
                            cin >> regNo;

                            for (int i = 0; i < 100; i++)
                            {
                                if (reg_no[i] == regNo)
                                {
                                    cout << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " ------------ STUDENT RECORD ------------ " << endl;
                                    cout << " ---------------------------------------- " << endl;
                                    cout << " Student Name: " << name[i] << endl;
                                    cout << " Student Marks: " << marks[i] << endl;
                                    cout << endl;

                                    cout << "Enter New Name to Update: ";
                                    cin >> new_name;

                                    name[i] = new_name;

                                    cout << "Enter Student New Marks: ";
                                    cin >> new_marks;

                                    marks[i] = new_marks;

                                    cout << right << setw(70) << "**************** UPDATED SUCCESSFULLY****************";
                                    edit = true;
                                    break;
                                }
                            }

                            if (!edit)
                            {
                                cout << "\nSorry!No Student Exists with that Registration Number." << endl;
                                cout << endl;
                            }
                        }

                        // View Student Grade
                        else if (choice == "4")
                        {
                            string RegNo;
                            bool is_found = false;

                            cout << " ------------------------------------------- " << endl;
                            cout << " --------------   Students  Grade ---------- " << endl;
                            cout << " ------------------------------------------- " << endl;
                            cout << endl;

                            cout << "Enter Student Registration Number to Search: ";
                            cin >> RegNo;

                            for (int i = 0; i < 100; i++)
                            {
                                if (RegNo == reg_no[i])
                                {
                                    cout << endl;
                                    cout << left << setw(15) << "Name" << right << setw(10) << "Grade" << endl;
                                    cout << endl;

                                    cout << left << setw(15) << name[i] << right << setw(10) << grade_cal(marks[i]) << endl;
                                    is_found = true;
                                    break;
                                }
                            }

                            if (!is_found)
                            {
                                cout << right << setw(70) << "****** No Student Exist in this System ******" << endl;
                                cout << endl;
                            }
                        }

                        // View Class Statistics
                        else if (choice == "5")
                        {

                            float avg_marks = 0;
                            float total_marks = 0;
                            float total_obt_Marks = 0;
                            float percentage;
                            int highest_marks = 0;
                            int lowest_marks = 100;

                            string choice;

                            while (true)
                            {
                                string choice = class_statistics_dashboard();

                                if (choice == "1") // Total students
                                {
                                    cout << right << setw(70) << "**************** TOTAL STUDENTS ****************" << endl;

                                    for (int i = 0; i < 100; i++)
                                    {
                                        if (name[i] != "NV" && marks[i] != -1 && reg_no[i] != "NV")
                                        {
                                            std_count += 1;
                                        }
                                    }
                                    cout << "Number of Students in a System: " << std_count << endl;
                                    cout << endl;
                                }

                                else if (choice == "2") // Average Marks of a class
                                {
                                    cout << right << setw(70) << "**************** Average Marks ****************" << endl;

                                    for (int i = 0; i < 100; i++) // To calculate Total Marks
                                    {
                                        if (marks[i] != -1)
                                        {
                                            avg_marks += marks[i];
                                        }
                                    }

                                    avg_marks /= std_count;

                                    cout << "Average Marks: " << avg_marks << endl;
                                }

                                else if (choice == "3") // Overall percentage
                                {
                                    cout << right << setw(70) << "**************** Overall Percentage ****************" << endl;

                                    for (int i = 0; i < 100; i++) // Calculate Total Marks of all students
                                    {
                                        if (marks[i] != -1)
                                        {
                                            total_marks += 100;
                                            total_obt_Marks += marks[i];
                                        }
                                    }

                                    percentage = (total_obt_Marks / total_marks) * 100.0;

                                    cout << "Overall Percentage: " << percentage << "%" << endl;
                                }

                                else if (choice == "4") // Highest Marks In Class
                                {
                                    string Name;
                                    cout << right << setw(70) << "**************** Highest Marks ****************" << endl;
                                    cout << endl;

                                    for (int i = 0; i < 100; i++)
                                    {
                                        if (marks[i] != -1 && name[i] != "NV" && reg_no[i] != "NV")
                                        {
                                            if (marks[i] > highest_marks)
                                            {
                                                highest_marks = marks[i];
                                                Name = name[i];
                                            }
                                        }
                                    }
                                    cout << left << setw(15) << "Name" << right << setw(10) << "Highest Marks" << endl;

                                    cout << left << setw(15) << Name << right << setw(10) << highest_marks << endl;
                                }

                                else if (choice == "5") // Lowest Marks in a class
                                {
                                    string Name;
                                    cout << right << setw(70) << "**************** Lowest Marks ****************" << endl;
                                    cout << endl;

                                    for (int i = 0; i < 100; i++)
                                    {
                                        if (marks[i] != -1 && name[i] != "NV")
                                        {
                                            if (marks[i] < lowest_marks)
                                            {
                                                lowest_marks = marks[i];
                                                Name = name[i];
                                            }
                                        }
                                    }
                                    cout << left << setw(15) << "Name" << right << setw(10) << "Lowest Marks" << endl;

                                    cout << left << setw(15) << Name << right << setw(10) << lowest_marks << endl;
                                }

                                else if (choice == "6")
                                {
                                    cout << endl;
                                    cout << "**************** You have Exited from the Class Statistics ****************" << endl;
                                    break;
                                }
                                else
                                {
                                    cout << "Invalid Input" << endl;
                                }
                            }
                        }

                        else if (choice == "6")
                        {

                            cout << endl;
                            cout << right << setw(70) << "******** You Have Been Logged Out ********" << endl;
                            cout << endl;
                            break;
                        }
                        else
                        {
                            cout << endl;
                            cout << right << setw(70) << "******** Incorrect Input ********" << endl;
                            cout << endl;
                        }
                    }

                    if (!result)
                    {
                        break;
                    }
                }
            }

            // Log In to a Student role
            else if (choice == "3")
            {
                bool result = student_login(student_email, student_pass);

                while (result)
                {
                    if (result)
                    {
                        string choice = student_menu();
                    }

                    // When Login Fails
                    if (!result)
                    {
                        break;
                    }
                }
            }

            // Exit from role Menus
            else if (choice == "4")
            {
                cout << endl;
                cout << right << setw(90) << "************** You Have Been Exited From The Role Menu ***************" << endl;
                cout << endl;
                authentification_menu();
            }

            // Invalid Role Selection
            else
            {
                cout << endl;
                cout << right << setw(70) << "************** Invalid Input ***************" << endl;
                cout << endl;
            }
        }
        // Sign Up
        else if (result == "2")
        {
            bool signup_result = false;

            while (true) // to keep in a sign up
            {
                string choice = role_menu();
                // admin sign up
                if (choice == "1")
                {
                    admin_signup_banner();

                    const int admin_size = 5;
                    signup_result = signup(admin_email, admin_pass, admin_size, "admin.txt");
                }

                // instructor sign up
                else if (choice == "2")
                {
                    instructor_signup_banner();

                    const int instruct_size = 10;
                    signup_result = signup(instructor_email, instructor_pass, instruct_size, "instructor.txt");
                }

                // Student sign Up
                else if (choice == "3")
                {
                    student_signup_banner();
                    const int student_size = 10;
                    signup_result = signup(student_email, student_pass, student_size, "student.txt");
                }

                // exit from the sign up menu
                else if (choice == "4")
                {
                    cout << endl;
                    cout << right << setw(70) << "******** Exiting Sign Up Menu ********" << endl;
                    cout << endl;
                    break;
                }

                else
                {
                    cout << endl;
                    cout << right << setw(70) << "******** Incorrect Input ********" << endl;
                    cout << endl;
                }

                // Common result handling
                if (choice == "1" || choice == "2" || choice == "3")
                {
                    if (signup_result)
                    {
                        cout << endl;
                        cout << right << setw(70) << "******** You have Successfully Signed Up ********" << endl;
                        break;
                    }
                    else
                    {
                        cout << "Sign Up Failed! No Space Available.";
                    }
                }
            }
        }

        // Exit
        else if (result == "3")
        {
            cout << endl;
            cout << right << setw(90) << "************** The Program Is Closed Successfully ***************" << endl;
            return 0;
        }

        // Invalid Input In authentification
        else
        {
            cout << endl;
            cout << right << setw(70) << "************** Invalid Input ***************" << endl;
            cout << endl;
        }
    }
}