#include <iostream>
#include <conio.h>
#include <iomanip>
#include <fstream>
#include <windows.h>
using namespace std;

// Global variable
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
const int size = 100;

// Function Prototypes
void welcome_screen();
void banner();
void authentification_banner();
string authentification_menu();
void role_menu_banner();
string role_menu();
void invalid_input();
void admin_login_banner();
bool admin_login(string email[], string pass[]);
void admin_dashboard();
string admin_menu();
void instructor_login_banner();
bool instructor_login(string email[], string pass[]);
void instructor_dashboard();
string instructor_menu();
void student_login_banner();
bool student_login(string email[], string pass[]);
void student_dashboard();
string student_menu();
void admin_signup_banner();
void instructor_signup_banner();
void student_signup_banner();
bool signup(string email[], string password[], int size, string &E_mail, string &Pass);
void student_list_banner();
void add_student_banner();
void student_record_banner();
void update_record_banner();
void update_marks_banner();
int semester_choice();
int assessment_choice();
int subject_choice();
void subjects_menu();
string update_std_menu();
void update_record(string reg_no[], string name[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int &std_count);
void add_student(string name[], string reg_No[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int &std_count);
void delete_stu(string reg_no[], int size, string name[], int semester[], int quiz_marks[][6], int mid_marks[][6], int final_marks[][6]);
float cal_GPA(int i, int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mid_t_marks, int final_t_marks);
string cal_Grade(int i, int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mid_t_marks, int final_t_marks);
void stu_search(string regno[], string name[], int semester[], int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mid_t_marks, int final_t_marks);
void list_of_all_stu(string name[], string reg_no[], int semester[], int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks);
void class_statistics_banner();
string class_statistics_dashboard();
int t_students(string reg_no[], string name[], int &std_count);
void semester_vice_stu(int semester[]);
string avg_marks_menu();
void avg_marks_banner();
void avg_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int semester[]);
void highest_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int semester[]);
void Lowest_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int semester[]);
void update_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks);
void view_my_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6]);
string getfield(string record, int field); // field 1 contain email and field 2 contain password
bool readData(string path, string email[], string pass[], int &count);
string get_stu_field(string record, int field);
string trim_ws(const string &s);
int safe_stoi(const string &raw, int line_no, int field_no, bool &ok);
bool read_stu_data(int &std_count, string path, string name[], string reg_no[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6]);
bool store_data(string path, string email, string pass);
bool store_stu_record(string path, string name[], string reg_no[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int &std_count);

int main()
{
    welcome_screen();
    system("cls");

    // For 2D Array
    const int row = size;
    const int cols = 6;

    // For student Record
    string name[size];          // Student Name
    string reg_no[size];        // Studnet Registration NUmber
    int semester[size];         // Student Semester(1 to 8)
    int quiz_marks[row][cols];  // Student Quiz Marks in a six Subjects
    int mid_marks[row][cols];   // Student MID Marks in a six Subjects
    int final_marks[row][cols]; // Student FINAL Marks in a six Subjects

    // For Total marks in Assessment
    int quiz_t_marks = 15;  // Quiz Total marks of Each Subject
    int mids_t_marks = 30;  //  Mids Total marks of each Subject
    int final_t_marks = 40; //  Final Total marks of each SUbject

    // for File handling
    int admin_count = 0;
    int instructor_count = 0;
    int student_count = 0; // Student login accounts
    int std_count = 0;     // Student academic records

    // for login & sign up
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

    for (int i = 0; i < size; i++)
    {
        name[i] = "NV";
        reg_no[i] = "NV";
        semester[i] = 0;
    }

    // For Quiz Marks , Mids and final
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            quiz_marks[i][j] = 0;
            mid_marks[i][j] = 0;
            final_marks[i][j] = 0;
        }
    }

    bool admin_read = readData("admin.txt", admin_email, admin_pass, admin_count);
    bool instructor_read = readData("instructor.txt", instructor_email, instructor_pass, instructor_count);
    bool student_read = readData("student.txt", student_email, student_pass, student_count);
    bool student_data = read_stu_data(std_count, "stu_record.txt", name, reg_no, semester, quiz_marks, mid_marks, final_marks);

    if (admin_read == true && instructor_read == true && student_read == true && student_data == true)
    {
        cout << right << setw(70) << "******** Data Loaded Successfully ********" << endl;
        Sleep(1200);
    }

    else
    {
        cout << right << setw(70) << "******** Data Not Loaded ********" << endl;
    }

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
                bool result = admin_login(admin_email, admin_pass); // Admin Login
                while (true)
                {
                    if (result)
                    {
                        string choice = admin_menu();

                        // Add A Student
                        if (choice == "1")
                        {
                            add_student(name, reg_no, semester, quiz_marks, mid_marks, final_marks, std_count);
                        }

                        // update Record of a student
                        else if (choice == "2")
                        {
                            cin.ignore();
                            update_record(reg_no, name, semester, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks, std_count);
                        }

                        // Delete Student Record
                        else if (choice == "3")
                        {
                            delete_stu(reg_no, size, name, semester, quiz_marks, mid_marks, final_marks);
                        }

                        // to Search Record
                        else if (choice == "4")
                        {
                            stu_search(reg_no, name, semester, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
                        }

                        // List of all students with Grade
                        else if (choice == "5")
                        {
                            list_of_all_stu(name, reg_no, semester, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
                        }

                        // To Logout from the Admin dashboard
                        else if (choice == "6")
                        {
                            cout << endl;
                            cout << right << setw(70) << "******** You Have Been Logged Out Successfully ********" << endl;
                            cout << endl;
                            system("pause");
                            break;
                        }
                        // Wrong Input in a admin menu
                        else
                        {
                            SetConsoleTextAttribute(h, 14);
                            cout << endl;
                            cout << right << setw(70) << "******** Incorrect Input ********" << endl;
                            cout << endl;
                            SetConsoleTextAttribute(h, 7);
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
                        system("cls");
                        string choice = instructor_menu();

                        // View All Students
                        if (choice == "1")
                        {
                            list_of_all_stu(name, reg_no, semester, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
                        }
                        // Search Student
                        else if (choice == "2")
                        {
                            stu_search(reg_no, name, semester, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
                        }
                        // Update Student Marks
                        else if (choice == "3")
                        {
                            update_marks(name, reg_no, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
                        }

                        // View Student Grade
                        else if (choice == "4")
                        {
                            string RegNo;
                            bool is_found = false;
                            cout << right << setw(70) << " ------------------------------------- " << endl;
                            cout << right << setw(70) << " ------------  Students  Grade ------- " << endl;
                            cout << right << setw(70) << " ------------------------------------- " << endl;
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

                                    string grade = cal_Grade(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);

                                    cout << left << setw(15) << name[i] << right << setw(10) << grade << endl;
                                    is_found = true;
                                    cout << endl;
                                    system("pause");
                                    break;
                                }
                            }

                            if (!is_found)
                            {
                                cout << right << setw(70) << "****** No Student Exists with that Registration Number ******" << endl;
                                cout << endl;
                                system("pause");
                            }
                        }

                        // View Class Statistics
                        else if (choice == "5")
                        {
                            int std_count = 0;
                            string choice;

                            while (true)
                            {
                                system("cls");
                                string choice = class_statistics_dashboard();

                                // Total students
                                if (choice == "1")
                                {
                                    system("cls");
                                    cout << right << setw(70) << "**************** TOTAL STUDENTS ****************" << endl;
                                    semester_vice_stu(semester);

                                    cout << endl;
                                    int Total_stu = t_students(reg_no, name, std_count);
                                    cout << "Total Number of Students in a System: " << Total_stu << endl;
                                    cout << endl;
                                    system("pause");
                                }

                                // Average Marks of a Semester Student
                                else if (choice == "2")
                                {
                                    avg_marks(name, reg_no, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks, semester);
                                }

                                // Highest Marks In Class
                                else if (choice == "3")
                                {
                                    highest_marks(name, reg_no, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks, semester);
                                }
                                // Lowest Marks in a class
                                else if (choice == "4") // Lowest Marks in a class
                                {
                                    Lowest_marks(name, reg_no, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks, semester);
                                }

                                else if (choice == "5")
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

                        // Contact Admin
                        else if (choice == "6")
                        {
                            fstream file;
                            string msg;
                            SetConsoleTextAttribute(h, 11);
                            cout << right << setw(70) << " ------------------------------- " << endl;
                            cout << right << setw(70) << " --------- Conatct Admin ------- " << endl;
                            cout << right << setw(70) << " ------------------------------- " << endl;
                            cout << endl;
                            cout << "Enter a Messaage for Admin: ";
                            cin.ignore();
                            getline(cin, msg);
                            SetConsoleTextAttribute(h, 7);

                            file.open("messeges.txt", ios::app);

                            file << msg;
                            file.close();

                            cout << right << setw(70) << "********* Your Response Has Been Added  *********" << endl;
                            Sleep(1200);
                        }

                        else if (choice == "7")
                        {

                            cout << endl;
                            cout << right << setw(70) << "******** You Have Been Logged Out ********" << endl;
                            cout << endl;
                            break;
                        }

                        else
                        {
                            invalid_input();
                            Sleep(1200);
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

                        // View Student Profile
                        if (choice == "1")
                        {
                            stu_search(reg_no, name, semester, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
                        }

                        // View My Marks
                        else if (choice == "2")
                        {
                            view_my_marks(name, reg_no, quiz_marks, mid_marks, final_marks);
                        }

                        // View My Grade
                        else if (choice == "3")
                        {
                            string RegNo;
                            bool is_found = false;
                            SetConsoleTextAttribute(h, 11);
                            cout << right << setw(70) << " ------------------------------------- " << endl;
                            cout << right << setw(70) << " ------------  Students  Grade ------- " << endl;
                            cout << right << setw(70) << " ------------------------------------- " << endl;
                            cout << endl;

                            cout << "Enter Student Registration Number to Search: ";
                            cin >> RegNo;
                            SetConsoleTextAttribute(h, 7);

                            for (int i = 0; i < 100; i++)
                            {
                                if (RegNo == reg_no[i])
                                {
                                    cout << endl;
                                    cout << left << setw(15) << "Name" << right << setw(10) << "Grade" << endl;
                                    cout << endl;

                                    string grade = cal_Grade(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);

                                    cout << left << setw(15) << name[i] << right << setw(10) << grade << endl;
                                    is_found = true;
                                    cout << endl;
                                    system("pause");
                                    break;
                                }
                            }
                            if (!is_found)
                            {
                                cout << right << setw(70) << "****** No Student Exists with that Registration Number ******" << endl;
                                cout << endl;
                                system("pause");
                            }
                        }

                        else if (choice == "4")
                        {
                            string msg;
                            SetConsoleTextAttribute(h, 11);
                            cout << right << setw(70) << " ------------------------------------ " << endl;
                            cout << right << setw(70) << " --------- Conatct Instructor ------- " << endl;
                            cout << right << setw(70) << " ------------------------------------ " << endl;
                            cout << endl;
                            cout << "Enter a Messaage for instructor: ";
                            getline(cin, msg);

                            cout << right << setw(70) << "********* Your Response Has Been Added  *********" << endl;
                        }

                        // logout
                        else if (choice == "5")
                        {

                            cout << endl;
                            cout << right << setw(70) << "******** You Have Been Logged Out ********" << endl;
                            cout << endl;
                            break;
                        }

                        else
                        {
                            invalid_input();
                            Sleep(1200);
                        }
                    }
                }
                // When Login Fails
                if (!result)
                {
                    break;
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
                invalid_input();
                Sleep(1200);
            }
        }

        // Sign Up
        else if (result == "2")
        {
            bool signup_result = false;
            string email, pass;

            while (true) // to keep in a sign up
            {
                string choice = role_menu();
                // admin sign up
                if (choice == "1")
                {
                    admin_signup_banner();

                    const int admin_size = 5;
                    signup_result = signup(admin_email, admin_pass, admin_size, email, pass);
                }

                // instructor sign up
                else if (choice == "2")
                {
                    instructor_signup_banner();

                    const int instruct_size = 10;
                    signup_result = signup(instructor_email, instructor_pass, instruct_size, email, pass);
                }

                // Student sign Up
                else if (choice == "3")
                {
                    student_signup_banner();
                    const int student_size = 10;
                    signup_result = signup(student_email, student_pass, student_size, email, pass);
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
                    SetConsoleTextAttribute(h, 12);
                    cout << endl;
                    cout << right << setw(70) << "******** Incorrect Input ********" << endl;
                    cout << endl;
                    SetConsoleTextAttribute(h, 7);
                }

                // Common result handling
                if (choice == "1" || choice == "2" || choice == "3")
                {
                    if (signup_result)
                    {
                        if (choice == "1")
                        {
                            store_data("admin.txt", email, pass);
                        }

                        else if (choice == "2")
                        {
                            store_data("instructor.txt", email, pass);
                        }

                        else
                        {
                            store_data("student.txt", email, pass);
                        }

                        SetConsoleTextAttribute(h, 11);
                        cout << right << setw(70) << "******** Data Stored. Signed Up Successfully ********" << endl;

                        system("pause");
                        SetConsoleTextAttribute(h, 7);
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
            invalid_input();
            system("pause");
        }
    }
}

// Functions
void welcome_screen()
{
    system("cls");

    // Blue heading
    SetConsoleTextAttribute(h, 11);

    cout << "\n\n";
    cout << right << setw(100) << "=================================================================\n";
    cout << right << setw(100) << "||                                                              ||\n";
    cout << right << setw(100) << "||                         WELCOME TO                           ||\n";
    cout << right << setw(100) << "||                                                              ||\n";
    cout << right << setw(100) << "||               UET LEARNING MANAGEMENT SYSTEM                 ||\n";
    cout << right << setw(100) << "||                                                              ||\n";
    cout << right << setw(100) << "||                   YOUR ACADEMIC JOURNEY                      ||\n";
    cout << right << setw(100) << "||                        STARTS HERE                           ||\n";
    cout << right << setw(100) << "||                                                              ||\n";
    cout << right << setw(100) << "=================================================================\n\n";

    // Yellow tagline
    SetConsoleTextAttribute(h, 14);

    cout << right << setw(84) << "Manage. Learn. Achieve. Succeed.\n\n";

    // Blue developer section
    SetConsoleTextAttribute(h, 9);

    cout << right << setw(100) << "================================================================\n"
         << endl;
    cout << right << setw(100) << "|                Developed by: Muhammad Zaid                   |\n"
         << endl;
    cout << right << setw(100) << "|                      UET Lahore                              |\n"
         << endl;
    cout << right << setw(100) << "================================================================\n"
         << endl;

    cout << endl;
    SetConsoleTextAttribute(h, 7);
    system("pause");
}

void banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << right << setw(70) << "***********************************************" << endl;
    cout << right << setw(70) << "*           Welcome To UET LMS Portal         *" << endl;
    cout << right << setw(70) << "***********************************************" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

void authentification_banner()
{
    banner();
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "     Authentification Menu  " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

string authentification_menu()
{
    system("cls");
    authentification_banner();
    string choice;
    SetConsoleTextAttribute(h, 9);
    cout << endl;
    cout << "Select one of the Following Options.. " << endl;
    cout << endl;
    cout << "1. Log In" << endl;
    cout << "2. Sign Up" << endl;
    cout << "3. Exit" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;
    SetConsoleTextAttribute(h, 7);

    return choice;
}

void role_menu_banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "         Role Menu          " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

string role_menu()
{
    system("cls");
    role_menu_banner();
    string choice;
    cout << endl;
    cout << right << setw(70) << "************** Select Your Role ***************" << endl;

    cout << endl;
    SetConsoleTextAttribute(h, 9);
    cout << "Select one of the following Roles: " << endl;
    cout << "1. Admin" << endl;
    cout << "2. Instructor" << endl;
    cout << "3. Student" << endl;
    cout << "4. Exit" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;
    SetConsoleTextAttribute(h, 7);

    return choice;
}

void invalid_input()
{
    cout << endl;
    cout << right << setw(70) << "************** Invalid Input ***************" << endl;
    cout << endl;
}

void admin_login_banner()
{
    SetConsoleTextAttribute(h, 11);
    system("cls");
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Admin Login         " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

bool admin_login(string email[], string pass[])
{
    string key_email = "Zaid";
    string key_pass = "Zaid";

    const int size = 100;
    admin_login_banner();    // Admin Dashboard Banner
    string e_mail, password; // the email which will enter user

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

        // To check each index in admin email and pass
        for (int i = 0; i < size; i++)
        {
            if ((email[i] == e_mail || e_mail == key_email) && (pass[i] == password || password == key_pass))
            {
                cout << endl;
                SetConsoleTextAttribute(h, 10);
                cout << right << setw(70) << "******** You have Successfully Logged In ********" << endl;
                SetConsoleTextAttribute(h, 7);

                system("pause");
                return true;
            }
        }
        attempts--;

        if (attempts != 0)
        {
            cout << endl;
            SetConsoleTextAttribute(h, 14);
            cout << right << setw(85) << "********** Incorrect Admin Email or Admin Password **********" << endl;
            cout << endl;
            SetConsoleTextAttribute(h, 7);
            cout << "You have " << attempts << " attempts Left" << endl;
        }

        if (attempts == 0)
        {
            cout << endl;
            SetConsoleTextAttribute(h, 12);
            cout << right << setw(75) << "******** Incorrect Login Attempts ********" << endl;
            cout << endl;
            cout << right << setw(81) << "******** Logged Out From the Admin Menu ********" << endl;
            SetConsoleTextAttribute(h, 7);
            Sleep(1200);
            return false;
        }
    }

    return false;
}

void admin_dashboard()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Admin Dashboard     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

string admin_menu()
{
    system("cls");
    admin_dashboard();

    string choice;
    SetConsoleTextAttribute(h, 9);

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
    SetConsoleTextAttribute(h, 7);

    return choice;
}

void instructor_login_banner()
{
    SetConsoleTextAttribute(h, 11);
    system("cls");
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "       Instructor Login     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

bool instructor_login(string email[], string pass[])
{
    instructor_login_banner();
    string e_mail, password;
    const int size = 100;

    int attempts = 3; // Instructor login attempts
    cout << "Dear User! You have three attempts to login " << endl;
    cout << endl;

    cin.ignore(1000, '\n');

    for (int i = 1; i <= 3; i++)
    {
        cout << "Enter Instructor Email: ";
        getline(cin, e_mail);

        cout << "Enter Instructor Password: ";
        getline(cin, password);

        for (int i = 0; i < size; i++)
        {
            if (email[i] == e_mail && pass[i] == password)
            {
                cout << endl;
                SetConsoleTextAttribute(h, 10);
                cout << right << setw(70) << "******** You have Successfully Logged In ********" << endl;
                SetConsoleTextAttribute(h, 7);
                system("pause");
                return true;
            }
        }
        attempts--;

        if (attempts != 0)
        {
            cout << endl;
            SetConsoleTextAttribute(h, 14);
            cout << right << setw(85) << "********** Incorrect Instructor Email or Password **********" << endl;
            cout << endl;
            cout << "You have " << attempts << " attempts Left" << endl;
            SetConsoleTextAttribute(h, 7);
        }

        if (attempts == 0)
        {
            cout << endl;
            SetConsoleTextAttribute(h, 12);
            cout << right << setw(70) << "******** Incorrect Login Attempts ********" << endl;
            cout << endl;
            cout << right << setw(85) << "******** You Have Been Logged Out From The Instructor Menu ********" << endl;
            Sleep(1200);
            SetConsoleTextAttribute(h, 7);
            return false;
        }
    }
    return false; // Executes when naturally for loop completes
}

void instructor_dashboard()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "     Instructor Dashboard   " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

string instructor_menu()
{
    instructor_dashboard();
    string choice;
    SetConsoleTextAttribute(h, 9);
    cout << "Select one of The Following Options.. " << endl;
    cout << endl;
    cout << "1. View All Students" << endl;
    cout << "2. Search Student" << endl;
    cout << "3. Update Student Marks" << endl;
    cout << "4. View Student grade" << endl;
    cout << "5. View Class Statistics" << endl;
    cout << "6. Contact Admin" << endl;
    cout << "7. Logout" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    SetConsoleTextAttribute(h, 7);
    return choice;
}

void student_login_banner()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "-----------------------------" << endl;
    cout << right << setw(60) << "         Student Login       " << endl;
    cout << right << setw(60) << "-----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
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
                SetConsoleTextAttribute(h, 10);
                cout << right << setw(70) << "******** You have Successfully Logged In ********" << endl;
                SetConsoleTextAttribute(h, 7);
                Sleep(1000);
                return true;
            }
        }

        attempts--;

        if (attempts != 0)
        {
            cout << endl;
            SetConsoleTextAttribute(h, 14);
            cout << right << setw(85) << "********** Incorrect Student Email or Student Password **********" << endl;
            cout << endl;

            cout << "You have " << attempts << " attempts Left" << endl;
            SetConsoleTextAttribute(h, 7);
        }

        if (attempts == 0)
        {

            cout << endl;
            SetConsoleTextAttribute(h, 12);
            cout << right << setw(70) << "******** Incorrect Login Attempts ********" << endl;
            cout << endl;
            cout << right << setw(85) << "******** You Have Been Logged Out From The Student Menu ********" << endl;
            Sleep(1200);
            SetConsoleTextAttribute(h, 7);
            return false;
        }
    }
    return false;
}

void student_dashboard()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "      Student Dashboard     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

string student_menu()
{
    student_dashboard();
    string choice;
    SetConsoleTextAttribute(h, 9);
    cout << "Select One of The Following Options.." << endl;
    cout << endl;
    cout << "1. View My Profile" << endl;
    cout << "2. View My Marks" << endl;
    cout << "3. View My Grade" << endl;
    cout << "4. Contact Instructor" << endl;
    cout << "5. Logout" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;
    SetConsoleTextAttribute(h, 7);

    return choice;
}

void admin_signup_banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "         Admin Signup       " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 11);
}

void instructor_signup_banner()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "      Instructor Signup     " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

void student_signup_banner()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Student Signup      " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

bool signup(string email[], string password[], int size, string &E_mail, string &Pass)
{
    cout << "Choose Email: ";
    cin.ignore();
    getline(cin, E_mail);

    cout << endl;
    cout << "Choose Password: ";
    getline(cin, Pass);

    for (int i = 0; i < size; i++)
    {
        if (email[i] == "NV" && password[i] == "NV")
        {
            email[i] = E_mail;
            password[i] = Pass;

            return true;
        }
    }
    return false;
}

void student_list_banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(70) << " ---------------------------------------------------------- " << endl;
    cout << right << setw(70) << " ------------- List of All Students with Grade ------------ " << endl;
    cout << right << setw(70) << " ---------------------------------------------------------- " << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

void add_student_banner()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(70) << " -------------------------------------- " << endl;
    cout << right << setw(70) << " ------------- ADD STUDENT ------------ " << endl;
    cout << right << setw(70) << " -------------------------------------- " << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

void student_record_banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(70) << " ---------------------------------------- " << endl;
    cout << right << setw(70) << " ------------ STUDENT RECORD ------------ " << endl;
    cout << right << setw(70) << " ---------------------------------------- " << endl;
    SetConsoleTextAttribute(h, 7);
}

void update_record_banner()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(70) << " ---------------------------------------- " << endl;
    cout << right << setw(70) << " ------------ UPDATE RECORD ------------- " << endl;
    cout << right << setw(70) << " ---------------------------------------- " << endl;
    SetConsoleTextAttribute(h, 7);
}

void update_marks_banner()
{
    system("cls");
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(70) << " --------------------------------------- " << endl;
    cout << right << setw(70) << " ------------ UPDATE MARKS ------------- " << endl;
    cout << right << setw(70) << " --------------------------------------- " << endl;
    SetConsoleTextAttribute(h, 7);
}

int semester_choice()
{
    system("cls");
    while (true)
    {
        int choice;
        cout << endl;
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "******** SELECT SEMESTER ********";
        cout << endl;

        cout << "1. First Semester" << endl;
        cout << "2. Second Semester" << endl;
        cout << "3. Third Semester" << endl;
        cout << "4. Fourth Semester" << endl;
        cout << "5. Fifth Semester" << endl;
        cout << "6. Sixth Semester" << endl;
        cout << "7. Seventh Semester" << endl;
        cout << "8. Eighth Semester" << endl;

        cout << "\nSelect Options From 1 to 8(Numeric Only): ";
        cin >> choice;
        cin.ignore();
        SetConsoleTextAttribute(h, 7);

        if (choice >= 1 && choice <= 8)
        {
            return choice;
        }
        else
        {
            invalid_input();
        }
    }
}

int assessment_choice()
{
    while (true)
    {
        int choice;
        cout << endl;
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "*********** SELECT ASSESSMENT ***********" << endl;

        cout << "\nSelect Assessment Options from 1 to 3(Numeric Only):- " << endl;
        cout << endl;
        cout << "1. Quiz" << endl;
        cout << "2. Midterm" << endl;
        cout << "3. Final" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter Your Choice: ";
        cin >> choice;
        cin.ignore();
        SetConsoleTextAttribute(h, 7);

        if (choice >= 1 && choice <= 4)
        {
            return choice;
        }
        else
        {
            invalid_input();
        }
    }
}

int subject_choice()
{
    int choice;
    cout << endl;
    SetConsoleTextAttribute(h, 11);
    cout << right << setw(70) << "******** SELECT SUBJECT ********\n";

    cout << "Select Options(1-6):-" << endl;
    cout << endl;
    cout << "1. Programming Fundamentals" << endl;
    cout << "2. Discrete Mathematics" << endl;
    cout << "3. AICT" << endl;
    cout << "4. Calculas" << endl;
    cout << "5. Functional English" << endl;
    cout << "6. Psychology" << endl;

    cout << "Enter Your Choice: " << endl;
    cin >> choice;
    SetConsoleTextAttribute(h, 7);
    return choice;
}

void subjects_menu()
{
    system("cls");
    SetConsoleTextAttribute(h, 9);
    cout << "Enter Marks Subject By Subject:- " << endl;
    cout << endl;
    cout << "1. Programming Fundamentals" << endl;
    cout << "2. Discrete Mathematics" << endl;
    cout << "3. AICT" << endl;
    cout << "4. Calculas" << endl;
    cout << "5. Functional English" << endl;
    cout << "6. Psychology" << endl;
    SetConsoleTextAttribute(h, 7);
}

string update_std_menu()
{
    string choice;

    cout << endl;
    SetConsoleTextAttribute(h, 11);
    cout << right << setw(62) << "******** UPDATE CHOICE ********" << endl;
    SetConsoleTextAttribute(h, 11);

    SetConsoleTextAttribute(h, 9);
    cout << "\nSelect one of the following options.." << endl;
    cout << endl;
    cout << "1. Update Student Name" << endl;
    cout << "2. Update Registration Number" << endl;
    cout << "3. Update Semester" << endl;
    cout << "4. Update Student Marks" << endl;
    cout << "5. Exit From Update Menu" << endl;

    cout << "Enter Your Choice: ";
    getline(cin, choice);
    SetConsoleTextAttribute(h, 7);

    return choice;
}

void update_record(string reg_no[], string name[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int &std_count)
{
    string regNo;       // to search
    bool found = false; // wheather the Student Exists
    string new_name;    // to update
    int new_semester;   // to update

    system("cls");
    update_record_banner();
    cout << "\nEnter Registration Number to Search: ";
    getline(cin, regNo);

    for (int i = 0; i < size; i++)
    {
        if (reg_no[i] == regNo)
        {
            found = true;
            cout << endl;
            cout << right << setw(70) << "******** Student has Been Found Successfully ********" << endl;
            Sleep(1500);

            update_record_banner();

            string choice = update_std_menu();

            // to update Name
            if (choice == "1")
            {
                bool is_updated = true;
                cout << right << setw(70) << "**************** UPDATE NAME ****************" << endl;
                cout << "\nCurrent Student Name: " << name[i] << endl;
                cout << "Registration Number: " << reg_no[i] << endl;
                cout << endl;

                cout << "Enter New Name: ";
                getline(cin, new_name);
                name[i] = new_name;
                cout << endl;

                if (is_updated)
                {
                    is_updated = store_stu_record("stu_record.txt", name, reg_no, semester, quiz_marks, mids_marks, final_marks, std_count);
                    cout << right << setw(70) << "**************** UPDATED SUCCESSFULLY****************" << endl;
                    Sleep(1500);
                    break;
                }
            }

            // Update Registration Number
            else if (choice == "2")
            {
                string reg_number;
                SetConsoleTextAttribute(h, 11);
                cout << right << setw(70) << "\n**************** UPDATE REGISTRATION NUMBER ****************" << endl;
                cout << "Current Student Name: " << name[i] << endl;
                cout << "Registration Number: " << reg_no[i] << endl;
                SetConsoleTextAttribute(h, 7);
                cout << endl;

                while (true)
                {
                    bool is_exist = false;
                    cout << "Enter New Student Registration Number: ";
                    getline(cin, reg_number);

                    int length = reg_number.length();

                    for (int j = 0; j < size; j++)
                    {
                        if (j != i && reg_no[j] == reg_number)
                        {
                            cout << endl;
                            SetConsoleTextAttribute(h, 14);
                            cout << "Student with that Registration Number already Exists" << endl;
                            SetConsoleTextAttribute(h, 7);
                            is_exist = true;
                            break;
                        }
                    }

                    if (!is_exist)
                    {
                        if (length < 4)
                        {
                            SetConsoleTextAttribute(h, 14);
                            cout << "Registration Number Must be at least 4 characters" << endl;
                            SetConsoleTextAttribute(h, 7);
                        }
                        else
                        {
                            bool is_updated = true;
                            reg_no[i] = reg_number;
                            SetConsoleTextAttribute(h, 11);
                            is_updated = store_stu_record("stu_record.txt", name, reg_no, semester, quiz_marks, mids_marks, final_marks, std_count);

                            if (is_updated == true)
                            {
                                cout << right << setw(70) << "\n**************** UPDATED SUCCESSFULLY ****************" << endl;
                                system("pause");
                                SetConsoleTextAttribute(h, 7);
                                break;
                            }
                        }
                    }
                }
            }
            // Update Semester
            else if (choice == "3")
            {
                while (true)
                {
                    system("cls");
                    cout << right << setw(70) << "**************** UPDATE SEMESTER ****************" << endl;

                    cout << "Student Name: " << name[i];
                    cout << " Current Semester: " << semester[i] << endl;
                    cout << endl;

                    cout << "Enter New Semester(1-8): " << endl;

                    new_semester = semester_choice();

                    if (new_semester >= 1 && new_semester <= 8)
                    {
                        semester[i] = new_semester;
                        cout << endl;
                        cout << right << setw(70) << "\n**************** UPDATED SUCCESSFULLY****************" << endl;
                        system("pause");
                        break;
                    }
                    else
                    {
                        SetConsoleTextAttribute(h, 14);
                        cout << endl;
                        cout << "Invalid Semester! Please Enter a Semester Between 1 and 8." << endl;
                        SetConsoleTextAttribute(h, 7);
                    }
                }
            }

            // Update Marks
            else if (choice == "4")
            {
                // First Display Student Name and Semester and then ask for assessment marks
                cout << endl;
                cout << "Student Name: " << name[i] << endl;

                cout << "Current Semester: " << semester[i] << endl;
                cout << endl;

                // To keep in a assessment choice
                while (true)
                {
                    system("cls");
                    int choice = assessment_choice();
                    // Quiz Marks
                    if (choice == 1)
                    {
                        int marks;
                        cout << "\nEnter Total Marks of Each Subject: ";
                        cin >> quiz_t_marks;
                        cout << endl;
                        subjects_menu();

                        for (int j = 0; j < 6; j++)
                        {
                            while (true)
                            {
                                cout << endl;
                                cout << "Enter Marks In Subject " << j + 1 << ": ";
                                cin >> marks;
                                if (marks <= quiz_t_marks)
                                {
                                    quiz_marks[i][j] = marks;
                                    break;
                                }
                                else
                                {
                                    cout << endl;
                                    cout << right << setw(90) << "********* Marks Should Be Less than or Equal to Total Marks **********\n";
                                }
                            }
                        }

                        bool is_updated = store_stu_record("stu_record.txt", name, reg_no, semester, quiz_marks, mids_marks, final_marks, std_count);
                        
                        if (is_updated)
                        {
                            cout << right << setw(70) << "************** MARKS UPDATED ***************\n";
                            Sleep(1200);
                        }
                    }

                    // For Mids Marks
                    else if (choice == 2)
                    {
                        int marks;

                        cout << "Enter Total Marks of Each Subject: ";
                        cin >> mids_t_marks;

                        subjects_menu();

                        for (int j = 0; j < 6; j++)
                        {
                            while (true)
                            {
                                cout << "\nEnter Marks In Subject " << j + 1 << ": ";
                                cin >> marks;

                                if (marks <= mids_t_marks)
                                {
                                    mids_marks[i][j] = marks;
                                    break;
                                }
                                else
                                {
                                    cout << right << setw(90) << "********* Marks Should Be Less than or Equal to Total Marks **********\n";
                                }
                            }
                        }
                        bool is_updated = store_stu_record("stu_record.txt", name, reg_no, semester, quiz_marks, mids_marks, final_marks, std_count);
                        
                        if (is_updated)
                        {
                            cout << right << setw(70) << "************** MARKS UPDATED ***************\n";
                            Sleep(1200);
                        }
                    }

                    else if (choice == 3)
                    {
                        int marks;
                        cout << "Enter Total Marks of Each Subject: ";
                        cin >> final_t_marks;

                        subjects_menu();

                        for (int j = 0; j < 6; j++)
                        {
                            while (true)
                            {
                                cout << endl;
                                cout << "\nEnter Marks In Subject " << j + 1 << ": ";
                                cin >> marks;
                                if (marks <= final_t_marks)
                                {
                                    final_marks[i][j] = marks;
                                    break;
                                }
                                else
                                {
                                    cout << right << setw(90) << "********* Marks Should Be Less than or Equal to Total Marks **********\n";
                                }
                            }
                        }
                        bool is_updated = store_stu_record("stu_record.txt", name, reg_no, semester, quiz_marks, mids_marks, final_marks, std_count);
                        
                        if (is_updated)
                        {
                            cout << right << setw(70) << "************** MARKS UPDATED ***************\n";
                            Sleep(1200);
                        }
                    }
                    else if (choice == 4)
                    {
                        cout << endl;
                        cout << right << setw(90) << "************** Exiting From The Assessment Menu ***************\n";
                        Sleep(1200);
                        break;
                    }
                    else
                    {
                        invalid_input();
                        Sleep(1200);
                    }
                }
            }

            // Exit from Update Record
            else if (choice == "5")
            {
                cout << right << setw(90) << "\n************** Exited From The Update Menu ***************\n";
                Sleep(1200);
                break;
            }
        }
    }
    if (!found)
    {
        cout << "\nSorry!No Student Exists with that Registration Number.";
        Sleep(1500);
    }
}

void add_student(string name[], string reg_No[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int &std_count)
{

    bool added = false;
    string regno;
    int stu_semester;

    for (int i = 0; i < size; i++)
    {
        if (name[i] == "NV" && reg_No[i] == "NV" && semester[i] == 0)
        {
            add_student_banner();
            cout << "\nEnter Full Name: ";
            cin.ignore();
            getline(cin, name[i]);

            while (true)
            {
                bool is_exist = false; // To check that entered RegNO already exists or not

                cout << "Enter Registration Number e.g(2026-CS-X): ";
                getline(cin, regno);

                int length = regno.length();

                for (int j = 0; j < size; j++)
                {
                    if (j != i && reg_No[j] == regno)
                    {
                        cout << endl;
                        SetConsoleTextAttribute(h, 14);
                        cout << "Student with that Registration Number already Exists" << endl;
                        SetConsoleTextAttribute(h, 7);
                        is_exist = true;
                        break;
                    }
                }

                if (!is_exist)
                {
                    if (length < 4)
                    {
                        SetConsoleTextAttribute(h, 14);
                        cout << "Registration Number Must be at least 4 characters" << endl;
                        SetConsoleTextAttribute(h, 7);
                    }
                    else
                    {
                        reg_No[i] = regno;
                        break;
                    }
                }
            }

            for (int j = 0; j < 6; j++)
            {
                quiz_marks[i][j] = 0;
                mids_marks[i][j] = 0;
                final_marks[i][j] = 0;
            }

            stu_semester = semester_choice();
            semester[i] = stu_semester;
            cout << endl;
            SetConsoleTextAttribute(h, 10);
            cout << right << setw(70) << "******** Student is Added Succesfully ********" << endl;
            system("pause");
            SetConsoleTextAttribute(h, 7);
            added = true;

            std_count++;

            bool is_read = store_stu_record("stu_record.txt", name, reg_No, semester, quiz_marks, mids_marks, final_marks, std_count);
            if (is_read)
            {
                cout << "Data is Readed successfully" << endl;
            }
            break;
        }
    }
    if (!added)
    {
        cout << "\n\nMemory is Full. Student cannot be Added" << endl;
        system("pause");
    }
}

void delete_stu(string reg_no[], int size, string name[], int semester[], int quiz_marks[][6], int mid_marks[][6], int final_marks[][6])
{
    bool found = false;
    string Reg_no;

    system("cls");
    cout << right << setw(70) << "**************** DELETE STUDENT ****************" << endl;

    cout << "Enter Registration Number: ";
    cin >> Reg_no;

    for (int i = 0; i < size; i++)
    {
        if (reg_no[i] == Reg_no)
        {
            student_record_banner();
            cout << "Student Name: " << name[i] << endl;
            cout << endl;
            cout << "Student Semester: " << semester[i] << endl;
            cout << "Press any key to Delete Record....";
            cout << endl;
            getch();

            name[i] = "NV";
            reg_no[i] = "NV";
            semester[i] = 0;

            for (int j = 0; j < 6; j++)
            {
                quiz_marks[i][j] = 0;
                mid_marks[i][j] = 0;
                final_marks[i][j] = 0;
            }

            cout << right << setw(70) << "****** Record is Deleted Succesfully ******" << endl;
            system("pause");
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << right << setw(70) << "****** Student Record Not Found ******" << endl;
        cout << endl;
    }
}

float cal_GPA(int i, int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mid_t_marks, int final_t_marks)
{
    float sum = 0.0;
    float GPA;
    float total_marks = (quiz_t_marks + mid_t_marks + final_t_marks) * 6;

    for (int j = 0; j < 6; j++)
    {
        sum += quiz_marks[i][j] + mid_marks[i][j] + final_marks[i][j];
    }

    GPA = (sum * 4) / total_marks;

    return GPA;
}

string cal_Grade(int i, int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mid_t_marks, int final_t_marks)
{
    float GPA = cal_GPA(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mid_t_marks, final_t_marks);

    if (GPA >= 3.5)
        return "A";

    else if (GPA >= 3.0)
        return "B";

    else if (GPA >= 2.0)
        return "C";

    else
        return "F";
}

void stu_search(string regno[], string name[], int semester[], int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mid_t_marks, int final_t_marks)
{
    string RegNo;
    int Quiz_marks = 0;
    int Mids_marks = 0;
    int final_Marks = 0;
    bool is_found = false;
    int size = 100;

    cout << "Enter Registration Number To Search: ";
    cin.ignore();
    getline(cin, RegNo);

    for (int i = 0; i < size; i++)
    {
        if (regno[i] == RegNo)
        {
            student_record_banner();
            cout << endl;
            cout << left << setw(18) << "Name" << right << setw(12) << "REG.No" << setw(12) << "Semester" << setw(14) << "Quiz Marks" << setw(14) << "Mids Marks" << setw(14) << "Final Marks" << setw(10) << "GPA" << setw(10) << "GRADE" << endl;
            break;
        }
    }
    for (int i = 0; i < size; i++)
    {
        if (regno[i] == RegNo)
        {
            float gpa = cal_GPA(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mid_t_marks, final_t_marks);
            string grade = cal_Grade(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mid_t_marks, final_t_marks);

            for (int j = 0; j < 6; j++)
            {
                Quiz_marks += quiz_marks[i][j];
                Mids_marks += mid_marks[i][j];
                final_Marks += final_marks[i][j];
            }

            cout << endl;
            cout << left << setw(18) << name[i] << right << setw(12) << regno[i] << setw(12) << semester[i] << setw(14) << (to_string(Quiz_marks) + "/" + to_string(quiz_t_marks * 6)) << setw(14) << (to_string(Mids_marks) + "/" + to_string(mid_t_marks * 6))
                 << setw(14) << (to_string(final_Marks) + "/" + to_string(final_t_marks * 6))
                 << setw(10) << gpa
                 << setw(10) << grade << endl;
            cout << endl;

            is_found = true;
            system("pause");
            break;
        }
    }

    if (!is_found)
    {
        cout << right << setw(70) << "******** Record Not Found ********" << endl;
        cout << endl;
    }
}

void list_of_all_stu(string name[], string reg_no[], int semester[], int quiz_marks[][6], int mid_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks)
{
    bool is_found = false;
    int t_stu = 0;

    for (int i = 0; i < size; i++)
    {
        if (name[i] != "NV" && reg_no[i] != "NV")
        {
            system("cls");
            student_list_banner();
            cout << endl;
            SetConsoleTextAttribute(h, 11);
            cout << left << setw(15) << "Name" << right << setw(10) << "REG.No" << right << setw(10) << "Semester" << right << setw(10) << "GPA" << right << setw(10) << "GRADE" << endl;
            cout << endl;
            SetConsoleTextAttribute(h, 7);
            break;
        }
    }
    for (int i = 0; i < size; i++)
    {
        if (name[i] != "NV" && reg_no[i] != "NV")
        {
            t_stu += 1;
            float gpa = cal_GPA(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);
            string grade = cal_Grade(i, quiz_marks, mid_marks, final_marks, quiz_t_marks, mids_t_marks, final_t_marks);

            cout << left << setw(15) << name[i] << right << setw(10) << reg_no[i] << right << setw(10) << semester[i] << right << setw(10) << gpa << right << setw(10) << grade << endl;
            is_found = true;
            cout << endl;
        }
    }
    if (is_found)
    {
        SetConsoleTextAttribute(h, 11);
        cout << "\nTotal Number of Students in a System: " << t_stu << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);
        system("pause");
    }

    else
    {
        cout << right << setw(70) << "****** No Student Exist in this System ******" << endl;
        cout << endl;
        system("pause");
    }
}

void class_statistics_banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << right << setw(60) << "        Class Statistics    " << endl;
    cout << right << setw(60) << "----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

string class_statistics_dashboard()
{
    class_statistics_banner();

    string choice;
    cout << endl;
    cout << "Select one of the following options from the Menu..." << endl;
    cout << "1. Total Students" << endl;
    cout << "2. Average Marks" << endl;
    cout << "3. Highest Marks" << endl;
    cout << "4. Lowest Marks" << endl;
    cout << "5. Exit From Class Statistics" << endl;

    cout << "Enter Your Choice: ";
    cin >> choice;

    return choice;
}

int t_students(string reg_no[], string name[], int &std_count)
{
    std_count = 0;
    for (int i = 0; i < size; i++)
    {
        if (reg_no[i] != "NV" && name[i] != "NV")
        {
            std_count += 1;
        }
    }
    return std_count;
}

void semester_vice_stu(int semester[])
{
    int total_stu = 0;

    for (int choice = 1; choice <= 8; choice++)
    {
        for (int i = 0; i < size; i++)
        {
            if (semester[i] == choice)
            {
                total_stu++;
            }
        }
        cout << "Semester " << choice << " Students: " << total_stu << endl;
        total_stu = 0;
    }
}

string avg_marks_menu()
{
    string choice;

    cout << right << setw(60) << "******** CLASS STATISTICS ********" << endl;

    cout << "1. Quiz Average" << endl;
    cout << "2. Midterm Average" << endl;
    cout << "3. Final Exam Average" << endl;
    cout << "4. Overall Class Average" << endl;
    cout << "5. Back to Class Statistics Menu" << endl;

    cout << "Enter Your Choice: ";
    getline(cin, choice);
    return choice;
}

void avg_marks_banner()
{
    SetConsoleTextAttribute(h, 11);
    cout << endl;
    cout << right << setw(60) << "-----------------------------" << endl;
    cout << right << setw(60) << "          Average Marks      " << endl;
    cout << right << setw(60) << "-----------------------------" << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);
}

void avg_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int semester[])
{

    int semesterchoice = semester_choice();
    cin.ignore();
    system("cls");

    cout << "\nSemester Choice: " << semesterchoice << endl;
    cout << endl;

    while (true)
    {
        int total_stu = 0;
        int quiz_avg_marks = 0;
        int mids_avg_marks = 0;
        int final_avg_marks = 0;

        for (int i = 0; i < size; i++)
        {
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterchoice)
            {
                total_stu += 1;
                for (int j = 0; j < 6; j++)
                {
                    quiz_avg_marks += quiz_marks[i][j];
                    mids_avg_marks += mids_marks[i][j];
                    final_avg_marks += final_marks[i][j];
                }
            }
        }

        if (total_stu == 0)
        {
            cout << right << setw(60) << "********** No Students Found In This Semester **********" << endl;
            break;
        }

        avg_marks_banner();
        string choice = avg_marks_menu();

        // Quiz Avg
        if (choice == "1")
        {
            cout << right << setw(70) << "**************** Quiz Average Marks ****************" << endl;
            cout << endl;
            cout << "Quiz Average Marks in semester " << semesterchoice << ": " << quiz_avg_marks / float(total_stu) << "/" << quiz_t_marks * 6 << endl;
        }

        //  Mids Average Class
        else if (choice == "2")
        {
            cout << right << setw(70) << "**************** Mids Average Marks ****************" << endl;
            cout << endl;
            cout << "Mids Average Marks in semester " << semesterchoice << ": " << mids_avg_marks / float(total_stu) << "/" << mids_t_marks * 6 << endl;
        }
        // Final Average Marks
        else if (choice == "3")
        {
            cout << right << setw(70) << "**************** Final Average Marks ****************" << endl;
            cout << endl;
            cout << "Final Average Marks in semester " << semesterchoice << ": " << final_avg_marks / float(total_stu) << "/" << final_t_marks * 6.0 << endl;
        }
        // Overall Class Percentage
        else if (choice == "4")
        {
            cout << right << setw(70) << "**************** Overall Class Percentage ****************" << endl;
            cout << endl;
            cout << "Overall Class Percentage in semester " << semesterchoice << ": " << (quiz_avg_marks + mids_avg_marks + final_avg_marks) / (((quiz_t_marks + mids_t_marks + final_t_marks) * 6.0 * total_stu)) * 100 << "%" << endl;
        }

        else if (choice == "5")
        {
            cout << right << setw(70) << "************ Exited ***********" << endl;
            system("pause");
            system("cls");
            break;
        }
        else
        {
            invalid_input();
        }
    }
}

void highest_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int semester[])
{
    bool is_exist = false;
    int semesterChoice = semester_choice();
    int choice = assessment_choice();
    system("cls");

    int highest_marks = 0;
    int highest_index = -1;

    // Quiz higest Marks
    if (choice == 1)
    {
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "**************** Quiz Highest Marks ****************" << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);

        for (int i = 0; i < size; i++)
        {
            int sum = 0;
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterChoice)
            {
                is_exist = true;
                for (int j = 0; j < 6; j++)
                {
                    sum += quiz_marks[i][j];
                }
                if (sum > highest_marks)
                {
                    highest_marks = sum;
                    highest_index = i;
                }
            }
        }

        if (is_exist)
        {
            cout << endl;
            cout << left << setw(15) << "Name" << right << setw(15) << "Reg No" << right << setw(15) << "Semester" << right << setw(15) << "Highest Marks" << endl;
            cout << left << setw(15) << name[highest_index] << right << setw(15) << reg_no[highest_index] << right << setw(15) << semesterChoice << right << setw(15) << highest_marks << "/" << quiz_t_marks * 6 << endl;
            system("pause");
        }

        if (!is_exist)
        {
            SetConsoleTextAttribute(h, 12);
            cout << endl;
            cout << right << setw(70) << "******* No Student Exists In This Semester *******" << endl;
            SetConsoleTextAttribute(h, 7);
            Sleep(1200);
        }
    }

    // Mids Highest marks
    else if (choice == 2)
    {
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "**************** Mids Highest Marks ****************" << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);

        for (int i = 0; i < size; i++)
        {
            int sum = 0;
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterChoice)
            {
                is_exist = true;
                for (int j = 0; j < 6; j++)
                {
                    sum += mids_marks[i][j];
                }
                if (sum > highest_marks)
                {
                    highest_marks = sum;
                    highest_index = i;
                }
            }
        }

        if (is_exist)
        {
            cout << endl;
            cout << left << setw(15) << "Name" << right << setw(15) << "Reg No" << right << setw(15) << "Semester" << right << setw(15) << "Highest Marks" << endl;
            cout << left << setw(15) << name[highest_index] << right << setw(15) << reg_no[highest_index] << right << setw(15) << semesterChoice << right << setw(15) << highest_marks << "/" << mids_t_marks * 6 << endl;
            system("pause");
        }

        if (!is_exist)
        {
            SetConsoleTextAttribute(h, 11);
            cout << endl;
            cout << right << setw(70) << "******* No Student Exists In This Semester *******" << endl;
            SetConsoleTextAttribute(h, 7);
            system("pause");
        }
    }

    else if (choice == 3)
    {
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "**************** Final Highest Marks ****************" << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);

        for (int i = 0; i < size; i++)
        {
            int sum = 0;
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterChoice)
            {
                is_exist = true;
                for (int j = 0; j < 6; j++)
                {
                    sum += final_marks[i][j];
                }
                if (sum > highest_marks)
                {
                    highest_marks = sum;
                    highest_index = i;
                }
            }
        }

        if (is_exist)
        {
            cout << endl;
            cout << left << setw(15) << "Name" << right << setw(15) << "Reg No" << right << setw(15) << "Semester" << right << setw(15) << "Highest Marks" << endl;
            cout << left << setw(15) << name[highest_index] << right << setw(15) << reg_no[highest_index] << right << setw(15) << semesterChoice << right << setw(15) << highest_marks << "/" << final_t_marks * 6 << endl;
            system("pause");
        }

        if (!is_exist)
        {
            SetConsoleTextAttribute(h, 12);
            cout << endl;
            cout << right << setw(70) << "******* No Student Exists In This Semester *******" << endl;
            system("pause");
            SetConsoleTextAttribute(h, 7);
        }
    }

    else
    {
        invalid_input();
        Sleep(1200);
    }
}

void Lowest_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks, int semester[])
{
    int semesterChoice = semester_choice();
    system("cls");

    bool is_exist = false;
    int lowest_marks = 40;
    int lowest_index = -1;

    int choice = assessment_choice();

    // Quiz lowest Marks
    if (choice == 1)
    {
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "**************** Quiz Lowest Marks ****************" << endl;
        SetConsoleTextAttribute(h, 7);
        cout << endl;

        for (int i = 0; i < size; i++)
        {
            int sum = 0;
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterChoice)
            {
                is_exist = true;
                for (int j = 0; j < 6; j++)
                {
                    sum += quiz_marks[i][j];
                }
                if (sum < lowest_marks)
                {
                    lowest_marks = sum;
                    lowest_index = i;
                }
            }
        }
        if (is_exist)
        {
            cout << endl;
            cout << left << setw(15) << "Name" << right << setw(15) << "Reg No" << right << setw(15) << "Semester" << right << setw(15) << "Lowest Marks" << endl;
            cout << left << setw(15) << name[lowest_index] << right << setw(15) << reg_no[lowest_index] << right << setw(15) << semesterChoice << right << setw(15) << lowest_marks << "/" << quiz_t_marks * 6 << endl;
            system("pause");
        }

        if (!is_exist)
        {
            SetConsoleTextAttribute(h, 12);
            cout << endl;
            cout << right << setw(70) << "********** No Student Exists In This Semester **********" << endl;
            system("pause");
            SetConsoleTextAttribute(h, 7);
        }
    }

    // Mids Highest marks
    else if (choice == 2)
    {
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "**************** Mids Lowest Marks ****************" << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);

        for (int i = 0; i < size; i++)
        {
            int sum = 0;
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterChoice)
            {
                is_exist = true;
                for (int j = 0; j < 6; j++)
                {
                    sum += mids_marks[i][j];
                }
                if (sum < lowest_marks)
                {
                    lowest_marks = sum;
                    lowest_index = i;
                }
            }
        }

        if (is_exist)
        {
            cout << endl;
            cout << left << setw(15) << "Name" << right << setw(15) << "Reg No" << right << setw(15) << "Semester" << right << setw(15) << "Lowest Marks" << endl;
            cout << left << setw(15) << name[lowest_index] << right << setw(15) << reg_no[lowest_index] << right << setw(15) << semesterChoice << right << setw(15) << lowest_marks << "/" << mids_t_marks * 6 << endl;
            system("pause");
        }

        if (!is_exist)
        {
            SetConsoleTextAttribute(h, 12);
            cout << endl;
            cout << right << setw(70) << "********** No Student Exists In This Semester **********" << endl;
            system("pause");
            SetConsoleTextAttribute(h, 7);
        }
    }

    else if (choice == 3)
    {
        SetConsoleTextAttribute(h, 11);
        cout << right << setw(70) << "**************** Final Lowest Marks ****************" << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);

        for (int i = 0; i < size; i++)
        {
            int sum = 0;
            if (name[i] != "NV" && reg_no[i] != "NV" && semester[i] == semesterChoice)
            {
                is_exist = true;
                for (int j = 0; j < 6; j++)
                {
                    sum += final_marks[i][j];
                }
                if (sum < lowest_marks)
                {
                    lowest_marks = sum;
                    lowest_index = i;
                }
            }
        }

        if (is_exist)
        {
            cout << endl;
            cout << left << setw(15) << "Name" << right << setw(15) << "Reg No" << right << setw(15) << "Semester" << right << setw(15) << "Lowest Marks" << endl;
            cout << left << setw(15) << name[lowest_index] << right << setw(15) << reg_no[lowest_index] << right << setw(15) << semesterChoice << right << setw(15) << lowest_marks << "/" << final_t_marks * 6 << endl;
            system("pause");
        }

        if (!is_exist)
        {
            SetConsoleTextAttribute(h, 12);
            cout << endl;
            cout << right << setw(70) << "************* No Student Exists In This Semester *************" << endl;
            system("pause");
            SetConsoleTextAttribute(h, 7);
        }
    }

    else
    {
        invalid_input();
    }
}

void update_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int quiz_t_marks, int mids_t_marks, int final_t_marks)
{
    system("cls");
    string subjects[6] = {"Programming Fundamentals", "DM", "FE", "AICT", "Psycology", "Calculas"};
    string regNo;
    int quizMarks = 0;
    int midsmarks = 0;
    int finalMarks = 0;
    int new_marks = 0;
    int found_index = -1;
    bool found = false;

    update_marks_banner();
    cout << "Enter Registration Number to Search: ";
    cin >> regNo;

    for (int i = 0; i < size; i++)
    {
        if (reg_no[i] == regNo)
        {
            found_index = i;
            found = true;

            for (int j = 0; j < 6; j++)
            {
                quizMarks += quiz_marks[i][j];
                midsmarks += mids_marks[i][j];
                finalMarks += final_marks[i][j];
            }
            break;
        }
    }

    if (found)
    {
        student_record_banner();
        cout << left << setw(15) << "Name " << right << setw(15) << "Quiz Marks" << right << setw(15) << "Mids Marks" << right << setw(15) << "Final Marks" << endl;
        cout << left << setw(15) << name[found_index] << right << setw(15) << quizMarks << "/" << quiz_t_marks * 6 << right << setw(15) << midsmarks << "/" << mids_t_marks * 6 << right << setw(15) << finalMarks << "/" << final_t_marks << endl;
        cout << endl;

        int choice = assessment_choice();

        if (choice == 1)
        {
            update_marks_banner();

            for (int j = 0; j < 6; j++)
            {
                while (true)
                {
                    cout << "Enter New Marks in " << subjects[j];
                    cin >> new_marks;

                    if (new_marks <= quiz_t_marks && new_marks >= 0)
                    {
                        quiz_marks[found_index][j] = new_marks;
                        break;
                    }
                    else
                    {
                        SetConsoleTextAttribute(h, 12);
                        cout << "Marks Should Be Less or Equal to " << quiz_t_marks << endl;
                        SetConsoleTextAttribute(h, 7);
                    }
                }
            }
            SetConsoleTextAttribute(h, 11);
            cout << right << setw(70) << "**************** UPDATED SUCCESSFULLY****************";
            SetConsoleTextAttribute(h, 7);
        }
        else if (choice == 2)
        {
            update_marks_banner();

            for (int j = 0; j < 6; j++)
            {
                while (true)
                {
                    cout << "Enter New Marks in " << subjects[j] << ": ";
                    cin >> new_marks;

                    if (new_marks <= mids_t_marks && new_marks >= 0)
                    {
                        mids_marks[found_index][j] = new_marks;
                        break;
                    }
                    else
                    {
                        cout << "Marks Should Be Less or Equal to " << mids_t_marks << endl;
                    }
                }
            }
            cout << right << setw(70) << "**************** UPDATED SUCCESSFULLY****************";
        }

        else if (choice == 3)
        {
            update_marks_banner();

            for (int j = 0; j < 6; j++)
            {
                while (true)
                {
                    cout << "Enter New Marks in " << subjects[j];
                    cin >> new_marks;

                    if (new_marks <= final_t_marks && new_marks >= 0)
                    {
                        final_marks[found_index][j] = new_marks;
                        break;
                    }
                    else
                    {
                        cout << "Marks Should Be Less or Equal to " << final_t_marks << endl;
                    }
                }
            }
            cout << right << setw(70) << "**************** UPDATED SUCCESSFULLY****************";
        }
        else

        {
            invalid_input();
            Sleep(1200);
        }
    }

    if (!found)
    {
        SetConsoleTextAttribute(h, 12);
        cout << "\nSorry!No Student Exists with that Registration Number." << endl;
        SetConsoleTextAttribute(h, 7);
        cout << endl;
    }
}

void view_my_marks(string name[], string reg_no[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6])
{
    string RegNo;
    string subjects[6] = {"Programming Fundamentals", "DM", "FE", "AICT", "Psychology", "Calculas"};

    system("cls");
    bool is_found = false;
    SetConsoleTextAttribute(h, 11);
    cout << right << setw(70) << " ------------------------------------- " << endl;
    cout << right << setw(70) << " -------------- My Marks ------------- " << endl;
    cout << right << setw(70) << " ------------------------------------- " << endl;
    cout << endl;
    SetConsoleTextAttribute(h, 7);

    cout << "Enter Registration Number to Search: ";
    cin >> RegNo;

    for (int i = 0; i < size; i++)
    {
        if (RegNo == reg_no[i])
        {
            cout << "Name: " << name[i] << endl;
            cout << endl;
            SetConsoleTextAttribute(h, 9);
            cout << endl;
            cout << left << setw(30) << "Subject" << right << setw(13) << "Quiz" << right << setw(13) << "Mids" << right << setw(13) << "Final" << endl;
            cout << endl;
            SetConsoleTextAttribute(h, 7);

            for (int j = 0; j < 6; j++)
            {
                cout << left << setw(30) << subjects[j] << right << setw(13) << quiz_marks[i][j] << right << setw(13) << mids_marks[i][j] << right << setw(13) << final_marks[i][j] << endl;
                is_found = true;
                cout << endl;
            }
            break;
        }
    }

    if (is_found)
    {
        system("pause");
    }
    if (!is_found)
    {
        SetConsoleTextAttribute(h, 12);
        cout << right << setw(70) << "****** No Student Exists with that Registration Number ******" << endl;
        cout << endl;
        SetConsoleTextAttribute(h, 7);
        system("pause");
    }
}

string getfield(string record, int field) // field 1 contain email and field 2 contain password
{
    string result;
    int comma = 0;

    for (int i = 0; i < record.length(); i++)
    {
        if (record[i] == ',')
        {
            comma++;
        }
        else if (comma == field - 1)
        {
            result += record[i];
        }
    }
    return result;
}

bool readData(string path, string email[], string pass[], int &count)
{
    fstream file;
    string record;
    file.open(path, ios::in);

    while (getline(file, record))
    {
        email[count] = getfield(record, 1);
        pass[count] = getfield(record, 2);
        count++;
    }
    file.close();
    return true;
}

string get_stu_field(string record, int field)
{
    int comma = 0;
    string result;

    for (int i = 0; i < record.length(); i++)
    {
        if (record[i] == ',')
        {
            comma++;
        }
        else if (comma == field - 1)
        {
            result += record[i];
        }
    }
    return result;
}

// bool read_stu_data(int &std_count, string path, string name[], string reg_no[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6])
// {
//     fstream file;
//     string record;

//     file.open(path, ios::in);

//     while (getline(file, record))
//     {
//         name[std_count] = get_stu_field(record, 1);
//         reg_no[std_count] = get_stu_field(record, 2);
//         semester[std_count] = stoi(get_stu_field(record, 3));

//         for (int j = 0; j < 6; j++)
//         {
//             quiz_marks[std_count][j] = stoi(get_stu_field(record, 4 + j));

//             mids_marks[std_count][j] = stoi(get_stu_field(record, 10 + j));

//             final_marks[std_count][j] = stoi(get_stu_field(record, 16 + j));
//         }
//         std_count++;
//     }

//     file.close();
//     return true;
// }

string trim_ws(const string &s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos)
        return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

int safe_stoi(const string &raw, int line_no, int field_no, bool &ok)
{
    string s = trim_ws(raw);
    if (s.empty())
    {
        ok = false;
        cout << "Warning: empty int at line " << line_no << ", field " << field_no << endl;
        return 0;
    }
    try
    {
        size_t idx = 0;
        int val = stoi(s, &idx);
        if (idx != s.size())
        {
            ok = false;
            cout << "Warning: non-numeric suffix '" << s << "' at line " << line_no << ", field " << field_no << endl;
            return 0;
        }
        return val;
    }
    catch (...)
    {
        ok = false;
        cout << "Warning: invalid int '" << s << "' at line " << line_no << ", field " << field_no << endl;
        return 0;
    }
}

bool read_stu_data(int &std_count, string path, string name[], string reg_no[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6])
{
    ifstream file(path);
    if (!file.is_open())
        return false;

    string record;
    int line_no = 0;

    while (getline(file, record))
    {
        line_no++;
        if (trim_ws(record).empty())
            continue;

        if (std_count >= size)
            break;

        bool ok = true;
        string n = trim_ws(get_stu_field(record, 1));
        string r = trim_ws(get_stu_field(record, 2));
        int sem = safe_stoi(get_stu_field(record, 3), line_no, 3, ok);

        int q[6], m[6], f[6];
        for (int j = 0; j < 6; j++)
        {
            q[j] = safe_stoi(get_stu_field(record, 4 + j), line_no, 4 + j, ok);
            m[j] = safe_stoi(get_stu_field(record, 10 + j), line_no, 10 + j, ok);
            f[j] = safe_stoi(get_stu_field(record, 16 + j), line_no, 16 + j, ok);
        }

        if (!ok)
        {
            cout << "Skipping malformed row at line " << line_no << endl;
            continue;
        }

        name[std_count] = n;
        reg_no[std_count] = r;
        semester[std_count] = sem;
        for (int j = 0; j < 6; j++)
        {
            quiz_marks[std_count][j] = q[j];
            mids_marks[std_count][j] = m[j];
            final_marks[std_count][j] = f[j];
        }
        std_count++;
    }

    return true;
}

bool store_data(string path, string email, string pass)
{
    fstream file;
    file.open(path, ios::app);

    file << "\n"
         << email << "," << pass;
    file.close();
    return true;
}

bool store_stu_record(string path, string name[], string reg_no[], int semester[], int quiz_marks[][6], int mids_marks[][6], int final_marks[][6], int &std_count)
{
    fstream file;
    file.open(path, ios::out);

    for (int i = 0; i < size; i++)
    {
        if (name[i] != "NV")
        {
            file << name[i] << "," << reg_no[i] << "," << semester[i] << ",";

            for (int j = 0; j < 6; j++)
                file << quiz_marks[i][j] << ",";

            for (int j = 0; j < 6; j++)
                file << mids_marks[i][j] << ",";

            for (int j = 0; j < 6; j++)
            {
                if (j != 5)
                {
                    file << final_marks[i][j] << ",";
                }
                else
                {
                    file << final_marks[i][j] << "\n";
                }
            }
        }
    }
    return true;
}
