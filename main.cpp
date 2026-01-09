#include <iostream> //new 19/1/2025
#include <string> 
#include <conio.h> 
#include <mysql.h> //libmysql latest
#include <Windows.h>
#include <thread>
#include <iomanip>
#include <vector>
#include <ctime>
#include <sstream>
#include <chrono>
#include <cstdlib>
#include <map>
#include <algorithm>
#include <locale>
#include <unordered_map>
#include <regex>
#include <limits>
#include <fstream>

using namespace std;

bool isLoggedIn = false;

int qstate;
MYSQL* conn;
MYSQL_ROW row;
MYSQL_RES* res;
bool isConnected = false;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//Officer Function declaration
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void officermenu();
void registerofficer();
void officerlogin();
int OfficerID;
void officeraction(int OfficerID);
void PenaltyManagement(int OfficerID);
void GenerateReport(int OfficerID);
void AddPenalty(int OfficerID);
void UpdatePenalty(int OfficerID);
void RemovePenalty(int OfficerID);
void ChangeAccessKey(int OfficerID);
void UpdateOfficerDetails(int OfficerID);
void ViewRoadTaxRatesForUpdate(MYSQL* conn);
void ViewDataMenu(MYSQL* conn);
void ViewRoadTaxRenewals(MYSQL* conn);
void ViewPenaltyPayments(MYSQL* conn);
void ViewOfficers(MYSQL* conn);
void ViewPenalties(MYSQL* conn);
void ViewRoadTaxRates(MYSQL* conn);
void ViewVehicle(MYSQL* conn);
void SearchPenalties(MYSQL* conn);
void SearchOfficers(MYSQL* conn);
void SearchPenaltyPayments(MYSQL* conn);
void SearchRoadTaxRenewals(MYSQL* conn);
void SearchDataMenu(MYSQL* conn);
void SearchVehicle(MYSQL* conn);
void FetchAndVisualizeData(MYSQL* conn);
void GenerateGraphHTML(const vector<string>& labels, const vector<double>& values, const string& title);
void SelectTimeRangeForGraph(MYSQL* conn, const string& revenueType, const string& tableName, const string& dateColumn, const string& amountColumn);
void UpdateRoadTaxRates(MYSQL* conn);



//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//Owner Function declaration
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void ownermenu();
void registerowner();
void ownerlogin();
int OwnerID;
void owneraction(int OwnerID);
void VehicleManagment(int OwnerID);
void RoadtaxCalculator(int OwnerID);
void RoadtaxRenewal(int OwnerID);
void PenaltyPayment(int OwnerId);
void VehicleHistory(int OwnerID);
void VehicleRegister(int OwnerID);
double calculateRoadTax(MYSQL* conn, double engineCapacity, int regionChoice, int vehicleType, int ownershipType);
void updateVehicle(int OwnerID);
void removeVehicle(int OwnerID);
void UpdateOwnerDetails(int OwnerID);
void exportToCSV(const string& filename, MYSQL_RES* result);

//-------------------------------------------------------------------------------------------------------------------------------------------------------------

class db_response
{
public:
    static void ConnectionFunction()

    {

        if (!isConnected) // Only connect if not already connected
        {
            conn = mysql_init(0);
            if (conn)
                cout << "Database Connected" << endl;
            else
                cout << "Failed To Connect!" << endl;

            conn = mysql_real_connect(conn, "localhost", "root", "", "rtas", 3306, NULL, 0);
            if (conn)
                cout << "Database Connected To MySql" << endl;
            else
                cout << "Failed To Connect!" << endl;

            isConnected = true; // Set the flag to true after the first connection attempt
        }

    }
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//main
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
int main() {
    system("cls");
    system("title My Project");
    db_response::ConnectionFunction();
    this_thread::sleep_for(chrono::seconds(1));
    system("cls");

    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    

    
    while (true) {
        SetConsoleTextAttribute(h, 5);
        cout << "         ____       _______                  _____                    " << endl;
        cout << "        |  __ \\    |__   __|      /\\        / ____|        " << endl;
        cout << "        | |__) |      | |        /  \\      | (___            " << endl;
        cout << "        |  _  /       | |       / /\\ \\      \\___ \\                  " << endl;
        cout << "        | | \\ \\       | |      / ____ \\     ____) |                " << endl;
        cout << "        |_|  \\_\\      |_|     /_/    \\_\\   |_____/                      " << endl;
        SetConsoleTextAttribute(h, 1);
        cout << "\n";
        cout << endl;
        SetConsoleTextAttribute(h, 3);
        cout << "        WELCOME TO ROAD TRANSPORT AUTHORITY SYSTEM             ";
        SetConsoleTextAttribute(h, 1);
        cout << endl;
        cout << endl;
        cout << "\n";
        SetConsoleTextAttribute(h, 3);
        cout << "                   BY  : SHOMESWARAN                             \n";
        SetConsoleTextAttribute(h, 7);
        cout << endl;

        int userChoice;
        
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m                 <<< MAIN MENU >>>                  \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. RTAS Officer                         \033[1;34m|    ||\n"; 
        cout << "\033[1;34m||    |  \033[1;37m2. Vehicle Owner                        \033[1;34m|    ||\n"; 
        cout << "\033[1;34m||    |  \033[1;37m3. Exit                                 \033[1;34m|    ||\n"; 
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;37mPlease select an option from the menu above: \033[0m";




        if (cin >> userChoice) {

            switch (userChoice) {
            case 1:
                officermenu();
                break;  // Exit the main menu after performing the action
            case 2:
                ownermenu();
                break;  // Exit the main menu after performing the action
            case 3:
                cout << "Exiting the program. Goodbye!" << endl;
                exit(0);  // Exit the program
            default:
                cout << "\033[1;91mInvalid choice! Please choose a valid option.\033[0m\n";
                system("pause");
                system("cls");
                break;  // Invalid menu choice, loop back to input
            }
        }
        else {
            cout << "\033[1;91mInvalid choice! Please enter a valid number.\033[0m\n";
            cin.clear();                // Clear error state
            cin.ignore(INT_MAX, '\n');  // Ignore invalid input
            system("pause");

        }system("cls");
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//User Selection Menus
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void officermenu() {
    system("cls");
    int officerChoice;

    // Input validation loop for officer choice
    while (true) {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< RTAS OFFICER MENU >>>             \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Register New Officer                 \033[1;34m|    ||\n"; 
        cout << "\033[1;34m||    |  \033[1;37m2. Login                                \033[1;34m|    ||\n"; 
        cout << "\033[1;34m||    |  \033[1;37m3. Back to Main Menu                    \033[1;34m|    ||\n"; 
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;37mEnter your choice: \033[0m";

        if (cin >> officerChoice) {

            switch (officerChoice) {
            case 1:
                registerofficer();
                break;
            case 2:
                officerlogin();
                break;
            case 3:
                main();  // Go back to the main menu
                break;
            default:
                cout << "\033[1;91mInvalid choice! Please try again.\033[0m\n";
                system("pause");
                system("cls");
                break;  // Invalid menu choice, loop back to input
            }
        }
        else {
            cout << "\033[1;91mInvalid choice! Please enter a valid number.\033[0m\n";
            cin.clear();                // Clear error state
            cin.ignore(INT_MAX, '\n');  // Ignore invalid input
            system("pause");

        }system("cls");
    }
}

void ownermenu() {
   
    system("cls");
    // Implementation of the Admin menu goes here
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m             <<< VEHICLE OWNER MENU >>>             \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Register New Vehicle Owner           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Login                                \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m3. Back to Main Menu                    \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    


    int ownerChoice;
    cout << "\033[1;37mEnter your choice: \033[0m";
    cin >> ownerChoice;

    switch (ownerChoice) {
    case 1:
        registerowner();
        break;
    case 2:
        ownerlogin();
        break;
    case 3:
        main();
        break;
    default:
        string c;
        cout << "Invalid choice!!! Want to try again? (Y/N): ";
        cin >> c;
        if (c == "y" || c == "Y")
            ownermenu();
        else
            exit(3);
        break;
    }


}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//officer reg and log
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void registerofficer() {
    system("cls");

    string name, username, password;
    string phone, yearOfBirthStr;
    int accessKeyAttempts = 0;
    const int maxAccessKeyAttempts = 3;
    static int loop = 0;

    time_t t = time(nullptr);
    tm now;
    localtime_s(&now, &t);
    int currentYear = now.tm_year + 1900;

    // Access key verification loop
    while (accessKeyAttempts < maxAccessKeyAttempts) {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m         <<< OFFICER REGISTRATION >>>               \033[1;34m||\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n\n";
        cout << "\033[1;93mEnter Access Key: \033[0m";
        int enteredKey;
        cin >> enteredKey;

        // Query to check if the access key is valid
        string query = "SELECT * FROM OfficerAccessKey WHERE AccessKey = " + to_string(enteredKey);
        const char* q = query.c_str();
        qstate = mysql_query(conn, q);

        if (!qstate) {
            res = mysql_store_result(conn);
            if (res->row_count > 0) {
                cout << "\033[1;92mAccess Key is correct. Proceeding with registration.\033[0m\n" << endl;
                break;
            }
            else {
                accessKeyAttempts++;
                cout << "\033[1;91mIncorrect Access Key. Attempts remaining: \033[0m"
                    << (maxAccessKeyAttempts - accessKeyAttempts) << endl;
            }
        }
        else {
            cout << "\033[1;91mError checking Access Key.\033[0m" << endl;
        }
        system("pause");
        system("cls");
    }

    if (accessKeyAttempts == maxAccessKeyAttempts) {
        cout << "\033[1;91mAccess Key verification failed. Exiting registration.\033[0m" << endl;
        return;
    }
    system("pause");
    system("cls");
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m      <<< OFFICER REGISTRATION DETAILS >>>          \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n\n";

    if (loop == 0)
        cout << "\033[1;93mEnter Name: \033[0m";
    cin.ignore();
    getline(cin, name);
    while (!all_of(name.begin(), name.end(), [](char c) { return isalpha(c) || isspace(c); })) {
        cout << "\033[1;91mPlease enter a valid name (alphabets and spaces only)\033[0m" << endl;
        cout << "\033[1;93mEnter Name: \033[0m";
        getline(cin, name);
    }


    cout << "\033[1;93mEnter Phone Number: \033[0m";
    getline(cin, phone);
    while ((phone.length() != 10 && phone.length() != 11) || !all_of(phone.begin(), phone.end(), ::isdigit)) {
        cout << "\033[1;91mPlease enter a valid phone number with 10 or 11 digits\033[0m" << endl;
        cout << "\033[1;93mEnter Phone: \033[0m";
        getline(cin, phone);
    }

    cout << "\033[1;93mEnter Year of Birth: \033[0m";
    getline(cin, yearOfBirthStr);
    while (!all_of(yearOfBirthStr.begin(), yearOfBirthStr.end(), ::isdigit) ||
        stoi(yearOfBirthStr) > currentYear ||
        stoi(yearOfBirthStr) < 1900) {
        cout << "\033[1;91mPlease enter a valid year of birth (1900-" << currentYear << ")\033[0m" << endl;
        cout << "\033[1;93mEnter Year of Birth: \033[0m";
        getline(cin, yearOfBirthStr);
    }

    // Calculate age
    int yearOfBirth = stoi(yearOfBirthStr);
    int age = currentYear - yearOfBirth;

    while (true) {
        cout << "\033[1;93mEnter Username : \033[0m";
        getline(cin, username);

        // Check if username already exists in the database
        string checkUser_query = "SELECT * FROM Officer WHERE Username = '" + username + "'";
        const char* cu = checkUser_query.c_str();
        qstate = mysql_query(conn, cu);

        if (!qstate) {
            res = mysql_store_result(conn);
            if (res->row_count > 0) {
                cout << "\033[1;91mUsername already exists. Please choose a different username.\033[0m" << endl;
            }
            else {
                break; // Username is unique
            }
        }
        else {
            cout << "\033[1;91mError checking username.\033[0m" << endl;
        }
    }

    cout << "\033[1;93mEnter Password : \033[0m";
    char ch;
    ch = _getch();
    while (ch != 13) {
        if (ch == '\b') {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            password.push_back(ch);
            cout << '*';
        }
        ch = _getch();
    }
    cout << endl;

    // Insert officer details into the database
    string Register_query = "INSERT INTO Officer(Name, Age, Phone, Username, Password) VALUES('" +
        name + "', '" + to_string(age) + "', '" + phone + "', '" + username + "', '" + password + "')";
    const char* q = Register_query.c_str();
    qstate = mysql_query(conn, q);

    if (!qstate) {
        cout << endl << "\033[1;92mOfficer registered successfully. Press Enter to continue...\033[0m";
        char dummy = _getch();
        officermenu();
    }
    else {
        cout << "\033[1;91mQuery Execution Problem!\033[0m" << mysql_errno(conn) << endl;
    }
    password.clear();
}

void officerlogin() {

    system("cls");

    string username, password;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m              <<< OFFICER LOGIN >>>                 \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;93mPlease enter your login credentials below:            \033[0m\n\n";
    cout << endl;

    cout << "\033[1;93mUsername: \033[0m";
    cin.ignore();
    getline(cin, username);

    // Input password
    cout << "\033[1;93mEnter Password: \033[0m";
    char ch;
    ch = _getch(); // Hide password input
    while (ch != 13) { // 13 is the ASCII value of Enter
        if (ch == '\b') {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            password.push_back(ch);
            cout << '*'; // Print * instead of the actual character
        }
        ch = _getch();
    }
    cout << endl;

    string checkUser_query = "SELECT OfficerID, Name FROM officer WHERE Username = '" + username + "' AND Password = '" + password + "'";
    const char* cu = checkUser_query.c_str();

    qstate = mysql_query(conn, cu);
    if (!qstate) {
        res = mysql_store_result(conn);
        if (res != NULL && res->row_count == 1) {
            while (row = mysql_fetch_row(res)) {
                OfficerID = stoi(row[0]);  // Convert string to int
                string officerName = row[1];
                cout << endl;
                
                cout << "\033[1;34mLogin Successful! Welcome, Officer \033[1;34m";
                cout << "\033[1;32m" << officerName << "\033[1;34m\n";
                
            }

            cout << "\n\033[1;94mRedirecting to the Officer menu";
            for (int i = 0; i < 3; ++i) {
                cout << ".";
                cout.flush();
                this_thread::sleep_for(chrono::milliseconds(1000));
            }
            cout << "\033[0m\n";
            officeraction(OfficerID); 
        }
        else {
            cout << endl;
            string c;
            cout << "\033[1;34m\033[1;91mInvalid Username or Password.\033[1;34m\n";
            cout << "\033[1;34m\033[1;91mWould you like to try again? (Y/N):\033[0m";
            cin >> c;
            if (c == "y" || c == "Y")
                officerlogin();
            else
                main();
        }
    }
    else {
        cout << "\033[1;91mQuery Execution Problem!\033[0m" << mysql_errno(conn) << endl;
    }

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//owner reg and log
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void registerowner() {
    system("cls");

    string name, username, password;
    string phone, yearOfBirthStr;
    static int loop = 0;

    // Get the current year using localtime_s
    time_t t = time(nullptr);
    tm now;
    localtime_s(&now, &t);
    int currentYear = now.tm_year + 1900;

    while (true) {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m       <<< VEHICLE OWNER REGISTRATION >>>           \033[1;34m||\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n\n";
        cout << "\033[1;93mPlease fill in the details below to register:        \033[0m\n\n";

        cout << endl;

        if (loop == 0) {
            // Input user details
            cout << "\033[1;94mEnter Name (press 'q' to quit): \033[0m";
        }
        cin.ignore();
        getline(cin, name);

        while (true) {
            if (name == "q" || name == "Q") {
                cout << "\033[1;94mExiting registration process\033[0m";
                for (int i = 0; i < 3; ++i) {
                    cout << ".";
                    cout.flush(); // Ensure each dot appears immediately
                    this_thread::sleep_for(chrono::milliseconds(1500)); // Delay for 1.5 seconds
                }
                cout << "\033[0m\n"; // Reset text color
                return; // Exit the function
            }

            // Allow alphabetic characters and spaces
            if (all_of(name.begin(), name.end(), [](char c) { return isalpha(c) || isspace(c); })) {
                break; // Valid name entered, exit the loop
            }

            cout << "\033[1;91mPlease enter a valid name (alphabets and spaces only) or press 'q' to quit\033[0m" << endl;
            cout << "\033[1;94mEnter Name (press 'q' to quit): \033[0m";
            getline(cin, name);
        }


        cout << endl;
        // Input and validate phone number (exactly 10 or 11 digits)
        cout << "\033[1;94mEnter Phone Number: \033[0m";
        getline(cin, phone);
        while ((phone.length() != 10 && phone.length() != 11) || !all_of(phone.begin(), phone.end(), ::isdigit)) {
            cout << "\033[1;91mPlease enter a valid phone number with 10 or 11 digits in DIGITS ONLY\033[0m" << endl;
            cout << "\033[1;94mEnter Phone: \033[0m";
            cin.ignore();
            getline(cin, phone);
        }
        cout << endl;
        // Input and validate year of birth
        cout << "\033[1;94mEnter Year of Birth: \033[0m";
        getline(cin, yearOfBirthStr);
        while (!all_of(yearOfBirthStr.begin(), yearOfBirthStr.end(), ::isdigit) ||
            stoi(yearOfBirthStr) > currentYear ||
            stoi(yearOfBirthStr) < 1900) {
            cout << "\033[1;91mPlease enter a valid year of birth (1900-" << currentYear << ")\033[0m" << endl;
            cout << "\033[1;94mEnter Year of Birth: \033[0m";
            getline(cin, yearOfBirthStr);
        }

        // Calculate age
        int yearOfBirth = stoi(yearOfBirthStr);
        int age = currentYear - yearOfBirth;
        cout << endl;
        // Display age
        cout << "\033[1;94mAge: " << age << "\033[0m" << endl;
        cout << endl;

        // Input and validate username
        while (true) {
            cout << "\033[1;94mEnter Username : \033[0m";
            getline(cin, username);

            // Check if username already exists
            string checkUser_query = "SELECT * FROM VehicleOwner WHERE Username = '" + username + "'";
            const char* cu = checkUser_query.c_str();
            qstate = mysql_query(conn, cu);

            if (!qstate) {
                res = mysql_store_result(conn);
                if (res->row_count > 0) {
                    cout << "\033[1;91mUsername already exists. Please choose a different username.\033[0m" << endl;
                }
                else {
                    break; // Username is unique, exit the loop
                }
            }
            else {
                cout << "\033[1;91mQuery Execution Problem!\033[0m" << mysql_errno(conn) << endl;
            }
        }

        // Input password
        cout << "\033[1;94mEnter Password: \033[0m";
        char ch;
        ch = _getch(); // Hide password input
        while (ch != 13) { // 13 is the ASCII value of Enter
            if (ch == '\b') {
                if (!password.empty()) {
                    cout << "\b \b";
                    password.pop_back();
                }
            }
            else {
                password.push_back(ch);
                cout << '*'; // Print * instead of the actual character
            }
            ch = _getch();
        }
        cout << endl;
        cout << endl;
        cout << endl;

        // Confirmation step
        cout << "\033[1;91mConfirm your registration? (y/n): \033[0m";
        char confirmation;
        cin >> confirmation;

        if (tolower(confirmation) == 'y') {
            // Insert the new owner into the database
            string Register_query = "INSERT INTO VehicleOwner(Name, Age, Phone, Username, Password) VALUES ('" +
                name + "', '" + to_string(age) + "', '" + phone + "', '" + username + "', '" + password + "')";
            const char* q = Register_query.c_str();
            qstate = mysql_query(conn, q);

            if (!qstate) {
                cout << endl << "\033[1;92mYou have been registered. Press Enter to continue...\033[0m";
                char dummy = _getch();
                ownermenu(); // Call the owner menu function
            }
            else {
                cout << "\033[1;91mQuery Execution Problem!\033[0m" << mysql_errno(conn) << endl;
            }

            password.clear();
            break; // Exit the loop after successful registration
        }
        else if (tolower(confirmation) == 'n') {
            cout << "\033[1;94mRe-enter your details.\033[0m" << endl;
            system("cls");
            continue;
        }
        else {
            cout << "\033[1;91mInvalid option. Please try again.\033[0m" << endl;
            continue;
        }
    }
}

void ownerlogin()
{
    system("cls");

    string username, password;
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m           <<< VEHICLE OWNER LOGIN >>>              \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n\n";
    cout << "\033[1;93mPlease enter your login credentials below:            \033[0m\n\n";
    cout << "\033[1;93mOwner Username: \033[0m";
    cin >> username;
    cout << "\033[1;93mOwner Password: \033[0m";

    char ch;
    ch = _getch(); // Hide password input
    while (ch != 13) { // 13 is the ASCII value of Enter
        if (ch == '\b') {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            password.push_back(ch);
            cout << '*'; // Print * instead of the actual character
        }
        ch = _getch();
    }
    cout << endl;

    string checkUser_query = "SELECT OwnerID, Name FROM VehicleOwner WHERE Username = '" + username + "' AND Password = '" + password + "'";
    const char* cu = checkUser_query.c_str();

    qstate = mysql_query(conn, cu);

    if (!qstate)
    {
        res = mysql_store_result(conn);
        if (res != NULL && res->row_count == 1)
        {
            while (row = mysql_fetch_row(res))
            {
                OwnerID = stoi(row[0]);  // Convert string to int
                string ownerName = row[1];
                cout << "\033[1;92mWelcome, \033[0m" << ownerName << "\033[1;92m!\033[0m" << endl;
            }

            isLoggedIn = true; // Set isLoggedIn to true upon successful login

            cout << "\n\033[1;94mRedirecting to the owner menu";
            for (int i = 0; i < 3; ++i) {
                cout << ".";
                cout.flush();
                this_thread::sleep_for(chrono::milliseconds(500));
            }
            cout << "\033[0m\n";

            owneraction(OwnerID); // Redirect to owner menu after successful login
        }
        else
        {
            string c;
            cout << endl;
            cout << "\033[1;91mInvalid username or password.\033[0m" <<endl;
            cout << "\033[1;91mWant to try again? (Y/N): \033[0m";
            cin >> c;
            if (c == "y" || c == "Y")
                ownerlogin();
            else
                main();
        }
    }
    else
        cout << "\033[1;91mQuery Execution Problem!\033[0m" << mysql_errno(conn) << endl;
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//owner funtions definition
//-------------------------------------------------------------------------------------------------------------------------------------------------------------

void owneraction(int OwnerID) {
    system("cls");
  
    // Display Owner ID
    cout << "VEHICLE OWNER ID: " << OwnerID << endl;

    // Check for pending penalties
    string penaltyCheckQuery = "SELECT COUNT(*) "
        "FROM Penalty P "
        "JOIN Vehicle V ON P.VehicleID = V.VehicleID "
        "JOIN vehicleowner O ON V.OwnerID = O.OwnerID "
        "WHERE O.OwnerID = " + to_string(OwnerID) + " AND P.Status != 'Paid'";
    const char* penaltyQuery = penaltyCheckQuery.c_str();
    qstate = mysql_query(conn, penaltyQuery);

    if (qstate) {
        cout << "\033[1;91mError checking penalties: \033[0m" << mysql_error(conn) << endl;
    }
    else {
        res = mysql_store_result(conn);
        if (res != NULL) {
            row = mysql_fetch_row(res);
            int penaltyCount = atoi(row[0]);
            if (penaltyCount > 0) {
                cout << "\033[1;91mWARNING: You have " << penaltyCount << " pending penalty(ies). Please address them promptly.\033[0m" << endl;
            }
            else {
                cout << "\033[1;92mYou have no pending penalties. Great job!\033[0m" << endl;
            }
            mysql_free_result(res);
        }
    }

    cout << endl;

    char ownerChoice;

    do {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m             <<< VEHICLE OWNER MENU >>>             \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Vehicle Management                   \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. RoadTax Calculator                   \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. RoadTax Renewal                      \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Penalty Payment                      \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. My Vehicle                           \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. Change Personal Details              \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m7. Logout                               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;93mChoose a number from (1-7): \033[0m";

        cin >> ownerChoice;

        switch (ownerChoice) {
        case '1':
            VehicleManagment(OwnerID);
            break;
        case '2':
            RoadtaxCalculator(OwnerID);
            break;
        case '3':
            RoadtaxRenewal(OwnerID);
            break;
        case '4':
            PenaltyPayment(OwnerID);
            break;
        case '5':
            VehicleHistory(OwnerID);
            break;
        case '6':
            UpdateOwnerDetails(OwnerID);
            break;
        case '7':
            cout << endl;
            cout << "\033[1;94mLogging out\033[0m";
            for (int i = 0; i < 3; ++i) {
                cout << "."; // Print dot
                cout.flush(); // Ensure each dot appears immediately
                this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
            }
            main();
        default:
            cout << "\033[1;91m Invalid Choice ... \033[0m" << endl;
            break;
        }
    } while (true);
}

void VehicleManagment(int OwnerID) {
    system("cls");

    cout << "VEHILCE OWNER ID: " << OwnerID << endl;
    cout << endl;

    char ownerChoice;

    do {

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m            <<< VEHICLE MANAGEMENT >>>              \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Vehicle Register                     \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Update Vehicle Information           \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Remove Vehicle                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Back                                 \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;93mChoose a number from (1-4): \033[0m";

        cin >> ownerChoice;

        switch (ownerChoice) {
        case '1':
            VehicleRegister(OwnerID);
            break;
        case '2':
            updateVehicle(OwnerID);
            break;
        case '3':
            removeVehicle(OwnerID);
            break;
        case '4':
            cout << "\033[1;93m 5. Return to Customer Menu \033[0m" << endl;
            owneraction(OwnerID);
            break;
        default:
            cout << "\033[1;91m Invalid Choice in Customer Action... \033[0m" << endl;
            break;
        }
    } while (true);

}

void RoadtaxCalculator(int OwnerID) {
    system("cls"); // clear the console
    double engineCapacity;
    int regionChoice, vehicleType, ownershipType;

    // Display header with blue box and white text
    cout << "\033[1;34m+----------------------------------------------------+\n";
    cout << "|\033[1;37m                                                    \033[1;34m|\n";
    cout << "|\033[1;37m             <<< ROAD TAX CALCULATOR >>>            \033[1;34m|\n";
    cout << "|\033[1;37m                                                    \033[1;34m|\n";
    cout << "\033[1;34m+----------------------------------------------------+\n\n";

    // Get engine capacity input with validation
    cout << "\033[1;34m+----------------------------------------------------+\n";
    cout << "|\033[1;37m Enter Engine Capacity (in CC):                     \033[1;34m|\n";
    cout << "\033[1;34m+----------------------------------------------------+\n";
    while (true) {
        cout << "\033[1;37m> ";
        if (cin >> engineCapacity && engineCapacity > 0 && engineCapacity <= 10000) {
            break;
        }
        else {
            cout << "\033[1;91mInvalid input. Please enter a value between 1 and 10,000.\033[0m\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Vehicle type selection
    cout << "\n\033[1;34m+--------------------------------------------------------------+\n";
    cout << "|\033[1;37m SELECT THE VEHICLE TYPE:                                     \033[1;34m|\n";
    cout << "|\033[1;37m  1. Saloon (Sedan / Hatchback / Coupe / Wagon / Convertible) \033[1;34m|\n";
    cout << "|\033[1;37m  2. Non-Saloon (MPV / SUV / Pick-up / Commercial)            \033[1;34m|\n";
    cout << "\033[1;34m+--------------------------------------------------------------+\n";
    while (true) {
        cout << "\033[1;37m> ";
        if (cin >> vehicleType && (vehicleType == 1 || vehicleType == 2)) {
            break;
        }
        else {
            cout << "\033[1;91mInvalid choice. Please enter 1 or 2 for the vehicle type.\033[0m\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Ownership type selection
    cout << "\n\033[1;34m+------------------------------------------------------+\n";
    cout << "|\033[1;37m SELECT THE OWNERSHIP TYPE:                           \033[1;34m|\n";
    cout << "|\033[1;37m  1. Private                                          \033[1;34m|\n";
    cout << "|\033[1;37m  2. Company                                          \033[1;34m|\n";
    cout << "\033[1;34m+------------------------------------------------------+\n";
    while (true) {
        cout << "\033[1;37m> ";
        if (cin >> ownershipType && (ownershipType == 1 || ownershipType == 2)) {
            break;
        }
        else {
            cout << "\033[1;91mInvalid choice. Please enter 1 or 2 for the ownership type.\033[0m\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Region selection
    cout << "\n\033[1;34m+------------------------------------------------------+\n";
    cout << "|\033[1;37m SELECT THE REGION:                                   \033[1;34m|\n";
    cout << "|\033[1;37m  1. Peninsular Malaysia                              \033[1;34m|\n";
    cout << "|\033[1;37m  2. Sabah/Sarawak                                    \033[1;34m|\n";
    cout << "\033[1;34m+------------------------------------------------------+\n";
    while (true) {
        cout << "\033[1;37m> ";
        if (cin >> regionChoice && (regionChoice == 1 || regionChoice == 2)) {
            break;
        }
        else {
            cout << "\033[1;91mInvalid choice. Please enter 1 or 2 for the region.\033[0m\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    cout << "\n\033[1;94mCalculating the road tax price";
    for (int i = 0; i < 3; ++i) {
        cout << ".";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(1500));
    }
    cout << "\033[0m\n";

    // Calculate road tax
    double roadTax = calculateRoadTax(conn, engineCapacity, regionChoice, vehicleType, ownershipType);

    // Display the calculated road tax
    cout << "\n\033[1;34m+----------------------------------------------------+\n";
    cout << "|\033[1;32m The calculated road tax is: RM " << fixed << setprecision(3) << roadTax << "             \033[1;34m|\n";
    cout << "\033[1;34m+----------------------------------------------------+\033[0m\n";
    system("pause");
    system("cls");
}

void GenerateHTMLReceipt(const string& OwnerName, const string& RegistrationNumber, const string& Brand, const string& Model, double RoadTaxAmount, const string& PaymentMethod,
    const string& PaymentDetails, double DiscountAmount, double DiscountedTotalAmount, int YearsRenewed, const string& NewExpiryDate) {
    try {
        // Get the current date and time
        time_t now = time(0);
        tm timeStruct;
#ifdef _WIN32
        localtime_s(&timeStruct, &now); // Safe alternative to localtime on Windows
#else
        localtime_r(&now, &timeStruct); // Safe alternative for Linux/macOS
#endif

        // Create an HTML file
        ofstream receipt("RoadTaxReceipt.html");
        if (!receipt) {
            throw runtime_error("Failed to create HTML file.");
        }

        // Write HTML content for the receipt
        receipt << "<!DOCTYPE html>\n<html>\n<head>\n<title>Road Tax Receipt</title>\n";
        receipt << "<style>\n"
            "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; margin: 20px; background-color: #f4f4f9; }\n"
            "h1 { text-align: center; color: #2c3e50; }\n"
            ".receipt { border: 2px solid #2c3e50; border-radius: 10px; background: #ffffff; box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1); max-width: 600px; margin: auto; padding: 20px; }\n"
            ".header { text-align: center; margin-bottom: 20px; }\n"
            ".header img { width: 100px; margin-bottom: 10px; }\n"
            ".details { margin: 10px 0; padding: 10px; background-color: #ecf0f1; border-radius: 5px; }\n"
            ".label { font-weight: bold; color: #34495e; display: inline-block; width: 200px; }\n"
            ".footer { text-align: center; margin-top: 20px; font-size: 12px; color: #7f8c8d; }\n"
            "</style>\n</head>\n<body>\n";

        receipt << "<div class='receipt'>\n";
        receipt << "<div class='header'>\n";
        receipt << "<img src='RTASLogo.png' alt='RTAS Logo' style='width: 200px; margin-bottom: 10px;'>\n";
        receipt << "<h1>ROAD TAX RENEWAL</h1>\n";
        receipt << "<h3>Payment Receipt</h3>\n";
        receipt << "</div>\n";

        receipt << "<div class='details'>\n";
        receipt << "<div><span class='label'>Owner Name:</span> " << OwnerName << "</div>\n";
        receipt << "<div><span class='label'>Vehicle:</span> " << RegistrationNumber << " - " << Brand << " - " << Model << "</div>\n";
        receipt << "<div><span class='label'>Road Tax Amount:</span> RM " << RoadTaxAmount << "</div>\n";
        receipt << "<div><span class='label'>Discount Amount:</span> RM " << DiscountAmount << "</div>\n";
        receipt << "<div><span class='label'>Final Amount Paid:</span> RM " << DiscountedTotalAmount << "</div>\n";
        receipt << "<div><span class='label'>Years Renewed:</span> " << YearsRenewed << " year(s)</div>\n";
        receipt << "<div><span class='label'>New Expiry Date:</span> " << NewExpiryDate << "</div>\n";
        receipt << "<div><span class='label'>Payment Method:</span> " << PaymentMethod << "</div>\n";
        receipt << "<div><span class='label'>Date Paid:</span> " << put_time(&timeStruct, "%Y-%m-%d %H:%M:%S") << "</div>\n";
        receipt << "</div>\n";

        receipt << "<p style='text-align: center; color: #2ecc71; font-weight: bold;'>Thank you for your payment!</p>\n";

        receipt << "<div class='footer'>\n";
        receipt << "<p>&copy; " << (timeStruct.tm_year + 1900) << " Road Transport Authority System (RTAS). All rights reserved.</p>\n";
        receipt << "</div>\n";

        receipt << "</div>\n</body>\n</html>";

        receipt.close();

        cout << "HTML receipt generated as 'RoadTaxReceipt.html'.\n";

        // Open the HTML receipt in the default browser
#ifdef _WIN32
        system("start RoadTaxReceipt.html");  // For Windows
#else
        system("xdg-open RoadTaxReceipt.html");  // For Linux/macOS
#endif

    }
    catch (const exception& e) {
        cerr << "Error generating HTML receipt: " << e.what() << endl;
    }
}

void RoadtaxRenewal(int OwnerID) {
    system("cls");
    cout << "\033[1;93m ROAD TAX RENEWAL :\033[0m\n\n";

    string query = "SELECT v.VehicleID, v.Registration_Number, v.Brand, v.Model, v.RoadTax_Expiry_Date, "
        "v.EngineCapacity, v.Region, v.VehicleType, v.OwnershipType, vo.Name AS OwnerName, vo.Points "
        "FROM Vehicle v "
        "JOIN VehicleOwner vo ON v.OwnerID = vo.OwnerID "
        "WHERE v.OwnerID = " + to_string(OwnerID);

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to fetch results.\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    time_t t = time(0);
    tm now;
    localtime_s(&now, &t);
    int currentYear = now.tm_year + 1900;
    int currentMonth = now.tm_mon + 1;
    int currentDay = now.tm_mday;

    vector<vector<string>> dueVehicles;
    MYSQL_ROW row;
    int index = 1;
    string ownerName;
    int currentPoints = 0;

    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";
    cout << "\033[1;34m| No. | \033[1;37mRegistration No.   \033[1;34m| \033[1;37mBrand            \033[1;34m| \033[1;37mModel          \033[1;34m|\033[0m\n";
    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";

    while ((row = mysql_fetch_row(res)) != nullptr) {
        string vehicleID = row[0] ? row[0] : "";
        string expiryDate = row[4] ? row[4] : "";

        if (expiryDate.empty()) continue;

        int expiryYear = stoi(expiryDate.substr(0, 4));
        int expiryMonth = stoi(expiryDate.substr(5, 2));
        int expiryDay = stoi(expiryDate.substr(8, 2));

        if (currentYear > expiryYear || (currentYear == expiryYear && (currentMonth > expiryMonth || (currentMonth == expiryMonth && currentDay > expiryDay)))) {
            if (index == 1) {
                ownerName = row[9];
                currentPoints = stoi(row[10]);
            }

            cout << "\033[1;34m| \033[1;37m";
            printf("%-3d \033[1;34m| \033[1;37m%-18s \033[1;34m| \033[1;37m%-16s \033[1;34m| \033[1;37m%-14s \033[1;34m|\n",
                index++, row[1], row[2], row[3]);

            dueVehicles.push_back({
                row[0], // VehicleID
                row[1], // Registration_Number
                row[5] ? row[5] : "", // EngineCapacity
                row[2], // Brand
                row[3], // Model
                row[6] ? row[6] : "", // Region
                row[7] ? row[7] : "", // VehicleType
                row[8] ? row[8] : ""  // OwnershipType
                });
        }
    }

    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";

    if (dueVehicles.empty()) {
        cout << "\033[1;92mAll your vehicles have up-to-date road tax.\033[0m\n";
        mysql_free_result(res);
        return;
    }

    cout << "\nYou currently have " << currentPoints << " points.\n";

    int choice;
    cout << endl;
    cout << "\033[1;34m| \033[1;37mEnter the number of the vehicle you want to renew: ";
    while (!(cin >> choice) || choice < 1 || choice > dueVehicles.size()) {
        cout << "\033[1;91mInvalid choice. Please enter a valid number.\033[0m\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }

    auto& selectedVehicle = dueVehicles[choice - 1];
    double engineCapacity = stod(selectedVehicle[2]);

    int region = (selectedVehicle[5] == "Peninsular Malaysia") ? 1 : 2;
    int vehicleType = (selectedVehicle[6] == "Saloon") ? 1 : 2;
    int ownershipType = (selectedVehicle[7] == "Private") ? 1 : 2;
    double roadTaxAmount = calculateRoadTax(conn, engineCapacity, region, vehicleType, ownershipType);

    cout << "\nThe current road tax amount is RM" << roadTaxAmount << ".\n";
    cout << endl;
    int renewalYears;
    cout << "\033[1;34m| \033[1;37mHow many years would you like to renew the road tax for? ";
    while (!(cin >> renewalYears) || renewalYears <= 0) {
        cout << "\033[1;91mInvalid number of years. Please enter a valid number.\033[0m\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }

    double totalAmount = roadTaxAmount * renewalYears;
    cout << endl;
    cout << "\033[1;37mThe total amount for " << renewalYears << " years is RM" << totalAmount << ".\n";

    double discount = 0.0;
    int pointsUsed = 0;
    cout << endl;
    cout << "\033[1;34m| \033[1;37mDo you want to redeem points for a discount? (Y/N): ";
    char redeemChoice;
    cin >> redeemChoice;
    double DiscountedTotalAmount = totalAmount;
    double discountAmount = 0;
    if (redeemChoice == 'Y' || redeemChoice == 'y') {
        discount = (currentPoints / 10) * 1.0;  // Example: 1% discount for every 10 points
        pointsUsed = (currentPoints / 10) * 10;  // Redeem points in multiples of 10
        discountAmount = (totalAmount * discount / 100); // Calculate discount amount
        DiscountedTotalAmount -= discountAmount; // Apply discount
        cout << "\nA discount of " << discount << "% has been applied. Discounted RM" << discountAmount << ". Final amount to pay: RM" << DiscountedTotalAmount << "\n";
    }
    cout << endl;
    cout << "\033[1;34m| \033[1;37mPress Y to confirm payment and renew road tax, or N to cancel: ";
    char confirmation;
    cin >> confirmation;
    if (confirmation != 'Y' && confirmation != 'y') {
        cout << "\033[1;91mRoad tax renewal cancelled.\033[0m\n";
        mysql_free_result(res);
        return;
    }

    int paymentChoice;
    cout << endl;
    cout << "\033[1;37mSelect payment method:\n";
    cout << "1. Cash\n2. Debit Card\n3. Credit Card\n";
    while (!(cin >> paymentChoice) || paymentChoice < 1 || paymentChoice > 3) {
        cout << "\033[1;91mInvalid choice. Please enter a valid payment method number.\033[0m\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }

    string paymentMethod = (paymentChoice == 1) ? "Cash" : (paymentChoice == 2) ? "Debit Card" : "Credit Card";
    string paymentDetails;

    if (paymentChoice == 2 || paymentChoice == 3) {
        string cardNumber, expirationDate, cardHolderName;
        cout << "\033[1;34m| \033[1;37mEnter Card Number: ";
        cin >> cardNumber;
        cout << "\033[1;34m| \033[1;37mEnter Expiration Date (MM/YY): ";
        cin >> expirationDate;
        cout << "\033[1;34m| \033[1;37mEnter Card Holder Name: ";
        cin.ignore();
        getline(cin, cardHolderName);

        paymentDetails = "Card Number: " + cardNumber + ", Expiry: " + expirationDate + ", Name: " + cardHolderName;
    }
    cout << endl;
    string insertQuery = "INSERT INTO RoadtaxRenewal (VehicleID, AmountPaid, PaidDate, PaymentMethod, PaymentDetails) VALUES ('" +
        selectedVehicle[0] + "', '" + to_string(DiscountedTotalAmount) + "', CURDATE(), '" + paymentMethod + "', '" + paymentDetails + "')";
    if (mysql_query(conn, insertQuery.c_str()) == 0) {
        cout << "\033[1;92mRoad tax renewed successfully!\033[0m\n";

        string updateQuery = "UPDATE Vehicle SET RoadTax_Expiry_Date = DATE_ADD(CURDATE(), INTERVAL " + to_string(renewalYears) + " YEAR) WHERE VehicleID = '" + selectedVehicle[0] + "'";
        if (mysql_query(conn, updateQuery.c_str()) == 0) {
            cout << "Expiry date updated successfully!\n";
        }
        else {
            cout << "\033[1;91mFailed to update expiry date. Error: " << mysql_errno(conn) << "\033[0m\n";
        }

        if (pointsUsed > 0) {
            string deductPointsQuery = "UPDATE VehicleOwner SET Points = Points - " + to_string(pointsUsed) +
                " WHERE OwnerID = " + to_string(OwnerID);
            if (mysql_query(conn, deductPointsQuery.c_str()) == 0) {
                cout << pointsUsed << " points have been deducted from your account.\n";
            }
            else {
                cout << "\033[1;91mFailed to deduct points. Error: " << mysql_errno(conn) << "\033[0m\n";
            }
        }

        int pointsAdded = 20;
        string addPointsQuery = "UPDATE VehicleOwner SET Points = Points + " + to_string(pointsAdded) +
            " WHERE OwnerID = " + to_string(OwnerID);
        if (mysql_query(conn, addPointsQuery.c_str()) == 0) {
            cout << "Points have been added to your account! (" << pointsAdded << " points added)\n";
        }
        else {
            cout << "\033[1;91mFailed to update points. Error: " << mysql_errno(conn) << "\033[0m\n";
        }

        struct tm newExpiryDate;
        time_t now = time(0);
        localtime_s(&newExpiryDate, &now);
        newExpiryDate.tm_year += renewalYears;
        mktime(&newExpiryDate);

        char formattedDate[11];
        strftime(formattedDate, sizeof(formattedDate), "%Y-%m-%d", &newExpiryDate);
        string newExpiryDateStr(formattedDate);
        cout << endl;
        cout << "\033[1;34m| \033[1;37mDo you want a receipt for this renewal? (Y/N): ";
        char receiptChoice;
        cin >> receiptChoice;
        if (receiptChoice == 'Y' || receiptChoice == 'y') {
            GenerateHTMLReceipt(ownerName, selectedVehicle[1], selectedVehicle[3], selectedVehicle[4], totalAmount, paymentMethod, paymentDetails, discountAmount, DiscountedTotalAmount, renewalYears, newExpiryDateStr);
        }
    }
    else {
        cout << "\033[1;91mFailed to renew road tax. Error: " << mysql_errno(conn) << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
    system("cls");
}

void GenerateHTMLReceipts(const string& OwnerName, const string& RegistrationNumber, const string& Brand, const string& Model,
    double AmountPaid, const string& PaymentMethod, const string& PaymentDetails, double DiscountPercentage, double OriginalAmount, const string& PenaltyReason) {
    try {
        // Get the current date and time
        time_t now = time(0);
        tm timeStruct;
#ifdef _WIN32
        localtime_s(&timeStruct, &now); // Safe alternative to localtime on Windows
#else
        localtime_r(&now, &timeStruct); // Safe alternative for Linux/macOS
#endif

        // Create an HTML file
        ofstream receipt("PenaltyReceipt.html");
        if (!receipt) {
            throw runtime_error("Failed to create HTML file.");
        }

        // Write HTML content for the receipt
        receipt << "<!DOCTYPE html>\n<html>\n<head>\n<title>Penalty Receipt</title>\n";
        receipt << "<style>\n"
            "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; margin: 20px; background-color: #f4f4f9; }\n"
            "h1 { text-align: center; color: #2c3e50; }\n"
            ".receipt { border: 2px solid #2c3e50; border-radius: 10px; background: #ffffff; box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1); max-width: 600px; margin: auto; padding: 20px; }\n"
            ".header { text-align: center; margin-bottom: 20px; }\n"
            ".header img { width: 100px; margin-bottom: 10px; }\n"
            ".details { margin: 10px 0; padding: 10px; background-color: #ecf0f1; border-radius: 5px; }\n"
            ".label { font-weight: bold; color: #34495e; display: inline-block; width: 200px; }\n"
            ".footer { text-align: center; margin-top: 20px; font-size: 12px; color: #7f8c8d; }\n"
            "</style>\n</head>\n<body>\n";

        receipt << "<div class='receipt'>\n";
        receipt << "<div class='header'>\n";
        receipt << "<img src='RTASLogo.png' alt='RTAS Logo' style='width: 200px; margin-bottom: 10px;'>\n";
        receipt << "<h1>PENALTY PAYMENT</h1>\n";
        receipt << "<h3>Payment Receipt</h3>\n";
        receipt << "</div>\n";

        receipt << "<div class='details'>\n";
        receipt << "<div><span class='label'>Owner Name:</span> " << OwnerName << "</div>\n";
        receipt << "<div><span class='label'>Vehicle:</span> " << RegistrationNumber << " - " << Brand << " - " << Model << "</div>\n";
        receipt << "<div><span class='label'>Penalty Amount:</span> RM " << OriginalAmount << "</div>\n";
        receipt << "<div><span class='label'>Penalty Reason:</span> " << PenaltyReason << "</div>\n";
        receipt << "<div><span class='label'>Discount:</span> " << DiscountPercentage << "% (RM " << (OriginalAmount - AmountPaid) << ")</div>\n";
        receipt << "<div><span class='label'>Final Amount Paid:</span> RM " << AmountPaid << "</div>\n";
        receipt << "<div><span class='label'>Payment Method:</span> " << PaymentMethod << "</div>\n";
        receipt << "<div><span class='label'>Date Paid:</span> " << put_time(&timeStruct, "%Y-%m-%d %H:%M:%S") << "</div>\n";
        receipt << "</div>\n";

        receipt << "<p style='text-align: center; color: #2ecc71; font-weight: bold;'>Thank you for your payment!</p>\n";

        receipt << "<div class='footer'>\n";
        receipt << "<p>&copy; " << (timeStruct.tm_year + 1900) << " Road Transport Authority System (RTAS). All rights reserved.</p>\n";
        receipt << "</div>\n";

        receipt << "</div>\n</body>\n</html>";

        receipt.close();

        cout << "HTML receipt generated as 'PenaltyReceipt.html'.\n";

        // Open the HTML receipt in the default browser
#ifdef _WIN32
        system("start PenaltyReceipt.html");  // For Windows
#else
        system("xdg-open PenaltyReceipt.html");  // For Linux/macOS
#endif

    }
    catch (const exception& e) {
        cerr << "Error generating HTML receipt: " << e.what() << endl;
    }
}

void PenaltyPayment(int OwnerID) {
    system("cls");
    cout << "\033[1;93m PENALTY PAYMENT :\033[0m\n\n";

    // Query to fetch penalties associated with the owner's vehicles and the owner's name
    string query = "SELECT P.PenaltyID, V.Registration_Number, P.Penalty_Reason, P.Penalty_Amount, P.Status, O.Name, O.Points "
        "FROM Penalty P "
        "JOIN Vehicle V ON P.VehicleID = V.VehicleID "
        "JOIN VehicleOwner O ON V.OwnerID = O.OwnerID "
        "WHERE V.OwnerID = " + to_string(OwnerID);
    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to fetch results.\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    vector<vector<string>> duePenalties;
    MYSQL_ROW row;
    int index = 1;
    string ownerName;
    int currentPoints = 0;

    // Display penalties and collect their details
    cout << "Penalties associated with your vehicles:\n";
    while ((row = mysql_fetch_row(res)) != nullptr) {
        if (string(row[4]) == "Unpaid") {
            if (index == 1) {
                ownerName = row[5];  // Fetch owner's name only once
                currentPoints = stoi(row[6]); // Fetch owner's points
            }
            cout << index << ". " << row[1] << " - " << row[2] << " (Amount: RM" << row[3] << ", Status: " << row[4] << ")\n";
            duePenalties.push_back({ row[0], row[3] });
            index++;
        }
    }

    if (duePenalties.empty()) {
        cout << "\033[1;92mNo unpaid penalties found for your vehicles.\033[0m\n";
        mysql_free_result(res);
        system("pause");
        system("cls");
        return;
    }

    // Show current points
    cout << "\nYou currently have " << currentPoints << " points.\n";

    // Select penalty to pay
    int choice;
    cout << endl;
    cout << "\033[1;34m| \033[1;37mEnter the number of the penalty you want to pay: ";
    while (!(cin >> choice) || choice < 1 || choice > duePenalties.size()) {
        cout << "\033[1;91mInvalid choice. Please enter a valid number.\033[0m\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }

    auto& selectedPenalty = duePenalties[choice - 1];
    int penaltyID = stoi(selectedPenalty[0]);
    double penaltyAmount = stod(selectedPenalty[1]);
    double originalAmount = penaltyAmount; // Store original amount for receipt

    // Ask if user wants to redeem points
    cout << "\nPenalty Amount: RM" << penaltyAmount << "\n";
    cout << "\033[1;34m| \033[1;37mDo you want to redeem points for a discount? (Y/N): ";
    char redeemChoice;
    cin >> redeemChoice;

    double discount = 0.0;
    int pointsUsed = 0; // Track the number of points used
    double discountAmount = 0;
    if (redeemChoice == 'Y' || redeemChoice == 'y') {
        discount = (currentPoints / 10) * 1.0; // 1% discount for every 10 points
        pointsUsed = (currentPoints / 10) * 10; // Calculate points to be used
        discountAmount = (penaltyAmount * discount / 100);
        penaltyAmount -= discountAmount; // Apply discount
        cout << "\nA discount of " << discount << "% has been applied.Discounted RM" << discountAmount << ". Final amount to pay : RM" << penaltyAmount << "\n";
    }
    cout << endl;
    // Confirm payment
    cout << "\033[1;34m| \033[1;37mPress Y to confirm payment, or N to cancel: ";
    char confirmation;
    cin >> confirmation;
    if (confirmation != 'Y' && confirmation != 'y') {
        cout << "\033[1;91mPenalty payment cancelled.\033[0m\n";
        mysql_free_result(res);
        return;
    }

    // Select payment method
    int paymentChoice;
    cout << "\nSelect payment method:\n";
    cout << "1. Cash\n2. Debit Card\n3. Credit Card\n";
    while (!(cin >> paymentChoice) || paymentChoice < 1 || paymentChoice > 3) {
        cout << "\033[1;91mInvalid choice. Please enter a valid payment method number.\033[0m\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }

    string paymentMethod = (paymentChoice == 1) ? "Cash" : (paymentChoice == 2) ? "Debit Card" : "Credit Card";
    string paymentDetails;

    // Prompt for payment information if necessary
    if (paymentChoice == 2 || paymentChoice == 3) {
        string cardNumber, expirationDate, cardHolderName;
        cout << "Enter Card Number: ";
        cin >> cardNumber;
        cout << "Enter Expiration Date (MM/YY): ";
        cin >> expirationDate;
        cout << "Enter Card Holder Name: ";
        cin.ignore(); // Clear buffer before getline
        getline(cin, cardHolderName);

        paymentDetails = "Card Number: " + cardNumber + ", Expiry: " + expirationDate + ", Name: " + cardHolderName;
    }


    string penaltyReason;

    // Query to fetch Penalty_Reason for a specific penalty
    string reasonQuery = "SELECT Penalty_Reason FROM Penalty WHERE PenaltyID = " + to_string(penaltyID);

    if (mysql_query(conn, reasonQuery.c_str())) {
        cerr << "\033[1;91mFailed to execute query for Penalty_Reason. Error: " << mysql_error(conn) << "\033[0m\n";
    }
    else {
        MYSQL_RES* res = mysql_store_result(conn);
        if (res) {
            MYSQL_ROW row = mysql_fetch_row(res);
            if (row) {
                penaltyReason = row[0] ? row[0] : "N/A"; // Fetch Penalty_Reason and assign to variable
            }
            else {
                cerr << "\033[1;91mNo result found for Penalty_Reason query.\033[0m\n";
            }
            mysql_free_result(res);
        }
        else {
            cerr << "\033[1;91mFailed to fetch result set for Penalty_Reason query. Error: " << mysql_error(conn) << "\033[0m\n";
        }
    }

    // Insert payment record into PenaltyPayment table
    string insertQuery = "INSERT INTO PenaltyPayment (PenaltyID, OwnerID, Amount, DatePaid, PaymentMethod, PaymentDetails) VALUES (" +
        to_string(penaltyID) + ", " + to_string(OwnerID) + ", " + to_string(penaltyAmount) + ", CURDATE(), '" + paymentMethod + "', '" + paymentDetails + "')";

    if (mysql_query(conn, insertQuery.c_str()) == 0) {
        cout << "\033[1;92mPenalty payment recorded successfully!\033[0m\n";

        // Update the penalty status to "Paid"
        string updatePenaltyQuery = "UPDATE Penalty SET Status = 'Paid' WHERE PenaltyID = " + to_string(penaltyID);
        if (mysql_query(conn, updatePenaltyQuery.c_str()) == 0) {
            cout << "Penalty status updated to 'Paid' successfully!\n";
        }
        else {
            cout << "\033[1;91mFailed to update penalty status. Error: " << mysql_errno(conn) << "\033[0m\n";
        }

        // Deduct used points from the user's account
        if (pointsUsed > 0) {
            string deductPointsQuery = "UPDATE VehicleOwner SET Points = Points - " + to_string(pointsUsed) +
                " WHERE OwnerID = " + to_string(OwnerID);
            if (mysql_query(conn, deductPointsQuery.c_str()) == 0) {
                cout << pointsUsed << " points have been deducted from your account.\n";
            }
            else {
                cout << "\033[1;91mFailed to deduct points. Error: " << mysql_errno(conn) << "\033[0m\n";
            }
        }

        // Add points to the user's account
        int pointsAdded = 10; // Example: Add 10 points for a successful penalty payment
        string addPointsQuery = "UPDATE VehicleOwner SET Points = Points + " + to_string(pointsAdded) +
            " WHERE OwnerID = " + to_string(OwnerID);
        if (mysql_query(conn, addPointsQuery.c_str()) == 0) {
            cout << "Points have been added to your account! (" << pointsAdded << " points added)\n";
        }
        else {
            cout << "\033[1;91mFailed to update points. Error: " << mysql_errno(conn) << "\033[0m\n";
        }

        string vehicleQuery = "SELECT V.Registration_Number, V.Brand, V.Model FROM Vehicle V "
            "JOIN Penalty P ON V.VehicleID = P.VehicleID "
            "WHERE P.PenaltyID = " + to_string(penaltyID);
        if (mysql_query(conn, vehicleQuery.c_str())) {
            cerr << "\033[1;91mFailed to execute vehicle query. Error: " << mysql_error(conn) << "\033[0m\n";
            return;
        }

        MYSQL_RES* vehicleRes = mysql_store_result(conn);
        if (!vehicleRes) {
            cerr << "\033[1;91mFailed to fetch vehicle details. Error: " << mysql_error(conn) << "\033[0m\n";
            return;
        }

        // Fetch vehicle details
        MYSQL_ROW vehicleRow = mysql_fetch_row(vehicleRes);
        string registrationNumber = vehicleRow[0] ? vehicleRow[0] : "N/A";
        string brand = vehicleRow[1] ? vehicleRow[1] : "N/A";
        string model = vehicleRow[2] ? vehicleRow[2] : "N/A";

        mysql_free_result(vehicleRes);

        // Ask if receipt is needed
        cout << endl;
        cout << "\033[1;34m| \033[1;37mDo you want a receipt for this payment? (Y/N): ";
        char receiptChoice;
        cin >> receiptChoice;
        if (receiptChoice == 'Y' || receiptChoice == 'y') {
            // Generate receipt as HTML with the owner's name
            GenerateHTMLReceipts(ownerName, registrationNumber, brand, model, penaltyAmount, paymentMethod, paymentDetails, discount, originalAmount, penaltyReason);

        }

        cout << "Press Enter to continue...";
        cin.ignore(); // Clear buffer
        cin.get();
        system("cls");
    }
    else {
        cout << "\033[1;91mFailed to record penalty payment. Error: " << mysql_errno(conn) << "\033[0m\n";
    }

    mysql_free_result(res);

}

void VehicleHistory(int OwnerID) {
    system("cls");

    // Fetch all vehicles owned by the given OwnerID
    string vehicleQuery = "SELECT VehicleID, Registration_Number, Brand, Model, VehicleType, OwnershipType, Region, Color, EngineCapacity, RoadTax, RoadTax_Expiry_Date, Manufacturing_Year FROM Vehicle WHERE OwnerID = " + to_string(OwnerID);
    const char* vehicle_query = vehicleQuery.c_str();
    qstate = mysql_query(conn, vehicle_query);

    if (qstate) {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL || mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo vehicles found for this owner.\033[0m\n";
        system("pause");
        return;
    }

    // Define headers
    vector<string> headers = { "Reg. Number", "Brand", "Model", "Type", "Ownership", "Region", "Color", "Engine Capacity", "Road Tax", "Expiry Date", "Manufacture Year", "Penalty Count" };
    vector<size_t> columnWidths(headers.size(), 0);

    // Initialize column widths based on header length
    for (size_t i = 0; i < headers.size(); ++i) {
        columnWidths[i] = headers[i].length();
    }

    // Process rows to determine max column widths
    vector<vector<string>> rows;
    while ((row = mysql_fetch_row(res)) != NULL) {
        vector<string> rowValues;

        // Add values from the query
        for (int i = 1; i <= 11; i++) {
            string value = row[i] ? row[i] : "";
            rowValues.push_back(value);
            columnWidths[i - 1] = max(columnWidths[i - 1], value.length());
        }

        // Fetch penalty count for each vehicle
        int vehicleID = atoi(row[0]);
        string penaltyQuery = "SELECT COUNT(*) FROM Penalty WHERE VehicleID = " + to_string(vehicleID) + " AND Status != 'Paid'";
        const char* penalty_query = penaltyQuery.c_str();
        qstate = mysql_query(conn, penalty_query);

        if (qstate) {
            cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
            return;
        }

        MYSQL_RES* penaltyRes = mysql_store_result(conn);
        MYSQL_ROW penaltyRow = mysql_fetch_row(penaltyRes);
        string penaltyCount = penaltyRow ? penaltyRow[0] : "0";
        rowValues.push_back(penaltyCount);
        columnWidths[11] = max(columnWidths[11], penaltyCount.length());
        mysql_free_result(penaltyRes);

        rows.push_back(rowValues);
    }

    mysql_free_result(res);

    // Calculate total table width
    size_t totalWidth = 1; // Start with left border
    for (size_t width : columnWidths) {
        totalWidth += width + 3; // Add column width and spacing for "| " and " "
    }
    string separator(totalWidth, '-');

    // Print table header
    cout << "\033[1;97;40m" << separator << "\033[0m\n";
    cout << "\033[1;97;40m";
    for (size_t i = 0; i < headers.size(); ++i) {
        cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
    }
    cout << "|\033[0m\n";
    cout << "\033[1;97;40m" << separator << "\033[0m\n";

    // Print table rows with alternating colors
    int rowCounter = 0;
    for (const auto& rowValues : rows) {
        if (rowCounter % 2 == 0) {
            cout << "\033[1;97;44m"; // White text on blue background
        }
        else {
            cout << "\033[1;97;40m"; // White text on black background
        }
        for (size_t i = 0; i < rowValues.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << rowValues[i] << " ";
        }
        cout << "|\033[0m\n";
        rowCounter++;
    }

    // Print final separator
    cout << "\033[1;97;40m" << separator << "\033[0m\n";
    system("pause");
    system("cls");
}

void VehicleRegister(int OwnerID) {
    system("cls");

    string registrationNumber, brand, model, color, engineCapacityStr, roadTax;
    string manufacturingYear, roadTaxExpiryDate, vehicleTypeStr, ownershipTypeStr, regionStr;
    int vehicleType, ownershipType, regionChoice;
    bool valid_date = false;

    cout << "\033[1;93m VEHICLE REGISTRATION :\033[0m\n";
    cout << endl;

    cout << "\033[1;34m| \033[1;93mEnter Registration Number (or press 'q' to return to Vehicle Management): \033[0m";
    cin.ignore(); // Clear any lingering input
    getline(cin, registrationNumber);

    // Check if user wants to return to menu
    if (registrationNumber == "q" || registrationNumber == "Q") {
        cout << "\n\033[1;94mReturning to the Vehicle Management menu"; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1500)); // Delay for 1.5 seconds
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Return to the Vehicle Management menu
    }

    cout << "\033[1;34m| \033[1;93mEnter Brand: \033[0m";
    getline(cin, brand);

    cout << "\033[1;34m| \033[1;93mEnter Model: \033[0m";
    getline(cin, model);

    cout << "\033[1;34m| \033[1;93mEnter Color: \033[0m";
    getline(cin, color);

    double engineCapacity;
    while (true) {
        cout << "\033[1;34m| \033[1;93mEnter Engine Capacity: \033[0m";
        getline(cin, engineCapacityStr);

        // Check if input is numeric using regex
        if (regex_match(engineCapacityStr, regex("^[0-9]*\\.?[0-9]+$"))) {
            try {
                engineCapacity = stod(engineCapacityStr);
                break; // Valid input, exit loop
            }
            catch (...) {
                cout << "\033[1;91mError: Unable to process engine capacity. Please enter a valid number.\033[0m\n";
            }
        }
        else {
            cout << "\033[1;91mInvalid input. Please enter a numeric value for engine capacity.\033[0m\n";
        }
    }

    // Vehicle type selection
    cout << endl;
    cout << "\033[1;93mSELECT THE VEHICLE TYPE:\n1. Saloon (Sedan / Hatchback / Coupe / Wagon / Convertible) \n2. Non-Saloon (MPV / SUV / Pick-up / Commercial) \n\033[1;34m| \033[93mEnter your choice: ";
    while (true) {
        if (cin >> vehicleType && (vehicleType == 1 || vehicleType == 2)) {
            vehicleTypeStr = (vehicleType == 1) ? "Saloon" : "Non-Saloon";
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2 for the vehicle type." << endl;
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Ownership type selection
    cout << endl;
    cout << "\033[1;93mSELECT THE OWNERSHIP TYPE:\n1. Private\n2. Company\n\033[1;34m| \033[93mEnter your choice: \033[0m";
    while (true) {
        if (cin >> ownershipType && (ownershipType == 1 || ownershipType == 2)) {
            ownershipTypeStr = (ownershipType == 1) ? "Private" : "Company";
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2 for the ownership type." << endl;
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Region selection
    cout << endl;
    while (true) {
        cout << "\033[1;93mSELECT THE REGION:\n1. Peninsular Malaysia\n2. Sabah/Sarawak\n\033[1;34m| \033[93mEnter your choice: \033[0m";
        if (cin >> regionChoice && (regionChoice == 1 || regionChoice == 2)) {
            regionStr = (regionChoice == 1) ? "Peninsular Malaysia" : "Sabah/Sarawak";
            cin.ignore();
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2 for the region." << endl;
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Calculate road tax
    roadTax = to_string(calculateRoadTax(conn, engineCapacity, regionChoice, vehicleType, ownershipType));

    // Input and validate Manufacturing Year
    while (true) {
        cout << "\033[1;34m| \033[1;93mEnter Manufacturing Year (YYYY): \033[0m";
        getline(cin, manufacturingYear);

        if (regex_match(manufacturingYear, regex("\\d{4}"))) { // Check format
            int year = stoi(manufacturingYear);
            if (year >= 1886 && year <= 2024) { // Reasonable range for manufacturing year
                break;
            }
            else {
                cout << "\033[1;91mInvalid year. Please enter a realistic manufacturing year (e.g., 2000).\033[0m\n";
            }
        }
        else {
            cout << "\033[1;91mInvalid format. Please enter year in YYYY format.\033[0m\n";
        }
    }

    // Input and validate Road Tax Expiry Date
    while (!valid_date) {
        cout << "\033[1;34m| \033[1;93mEnter Road Tax Expiry Date (YYYY-MM-DD): \033[0m";
        getline(cin, roadTaxExpiryDate);

        if (regex_match(roadTaxExpiryDate, regex("\\d{4}-\\d{2}-\\d{2}"))) {
            int year = stoi(roadTaxExpiryDate.substr(0, 4));
            int month = stoi(roadTaxExpiryDate.substr(5, 2));
            int day = stoi(roadTaxExpiryDate.substr(8, 2));

            if (month >= 1 && month <= 12 && day >= 1 && day <= 31) {
                valid_date = true;
            }
            else {
                cout << "\033[1;91mInvalid date. Please enter a valid date in YYYY-MM-DD format.\033[0m\n";
            }
        }
        else {
            cout << "\033[1;91mInvalid format. Please enter date in YYYY-MM-DD format.\033[0m\n";
        }
    }

    char ch;
    // Check if registration number already exists in the database
    string checkVehicle_query = "SELECT * FROM Vehicle WHERE Registration_Number = '" + registrationNumber + "'";
    const char* check_query = checkVehicle_query.c_str();
    qstate = mysql_query(conn, check_query);
    if (!qstate) {
        res = mysql_store_result(conn);
        if (res != NULL && res->row_count == 1) {
            cout << "\033[1;91mRegistration Number already exists. Press Enter to try again...\033[0m";
            ch = _getch();
            VehicleRegister(OwnerID); // Recursive call if registration fails
            return;
        }
        else {
            // Insert the new vehicle record into the database
            string register_query = "INSERT INTO Vehicle(VehicleID, Registration_Number, Brand, Model, VehicleType, OwnershipType, Region, Color, EngineCapacity, RoadTax, RoadTax_Expiry_Date, Manufacturing_Year, OwnerID) "
                "VALUES (NULL, '" + registrationNumber + "', '" + brand + "', '" + model + "', '" + vehicleTypeStr + "', '" + ownershipTypeStr + "', '" + regionStr + "', '" + color + "', '" + engineCapacityStr + "','" + roadTax + "', '" + roadTaxExpiryDate + "', '" + manufacturingYear + "', " + to_string(OwnerID) + ")";
            const char* insert_query = register_query.c_str();
            qstate = mysql_query(conn, insert_query);

            if (!qstate) {
                cout << "\033[1;92mVehicle registration successful! Press Enter to continue...\033[0m";
                ch = _getch();
                VehicleManagment(OwnerID); // Go back to the owner menu
            }
            else {
                cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
            }
        }
    }
    else {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
    }
}

double calculateRoadTax(MYSQL* conn, double engineCapacity, int regionChoice, int vehicleType, int ownershipType) {
    string region = (regionChoice == 1) ? "Peninsular" : "Sabah/Sarawak";
    string vehicleTypeStr = (vehicleType == 1) ? "Saloon" : "Non-Saloon";
    string ownershipTypeStr = (ownershipType == 1) ? "Private" : "Company";

    string query = "SELECT base_tax, tax_rate, min_capacity FROM road_tax_rates WHERE "
        "region = '" + region + "' AND "
        "vehicle_type = '" + vehicleTypeStr + "' AND "
        "ownership_type = '" + ownershipTypeStr + "' AND "
        "min_capacity <= " + to_string(engineCapacity) + " "
        "ORDER BY min_capacity DESC LIMIT 1";

    if (mysql_query(conn, query.c_str())) {
        cout << "Query failed: " << mysql_error(conn) << endl;
        return 0.0;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    MYSQL_ROW row = mysql_fetch_row(result);

    if (row) {
        double baseTax = atof(row[0]);
        double taxRate = atof(row[1]);
        double minCapacity = atof(row[2]);
        mysql_free_result(result);

        double progressiveTax = (engineCapacity - (minCapacity - 1)) * taxRate;
        return baseTax + (progressiveTax > 0 ? progressiveTax : 0);
    }
    else {
        cout << "No matching road tax rate found.\n";
        return 0.0;
    }
}

void updateVehicle(int OwnerID) {
    system("cls");

    string registrationNumber, brand, model, color, engineCapacityStr, roadTax;
    string manufacturingYear, vehicleTypeStr, ownershipTypeStr, regionStr;
    int vehicleType, ownershipType, regionChoice;
    bool valid_date = false;

    cout << "\033[1;93m VEHICLE UPDATE :\033[0m\n";
    cout << endl;

    // Query to fetch vehicles owned by the current owner
    string vehicleListQuery = "SELECT VehicleID, Registration_Number, Brand, Model FROM Vehicle WHERE OwnerID = " + to_string(OwnerID);
    const char* vehicleListQuery_str = vehicleListQuery.c_str();
    qstate = mysql_query(conn, vehicleListQuery_str);

    if (qstate) {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL || res->row_count == 0) {
        cout << "\033[1;91mYou don't own any vehicles.\033[0m\n";
        return;
    }

    // Display list of vehicles owned by the user with an index number
    int index = 1, rowCounter = 0;

    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";
    cout << "\033[1;34m| No. | \033[1;37mRegistration No.   \033[1;34m| \033[1;37mBrand            \033[1;34m| \033[1;37mModel          \033[1;34m|\033[0m\n";
    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";

    vector<string> vehicleRegistrationNumbers; // Store registration numbers for later use

    while (row = mysql_fetch_row(res)) {
        // Format each row into table format with consistent color
        cout << "\033[1;34m| \033[1;37m"; // Blue box and white text
        printf("%-3d \033[1;34m| \033[1;37m%-18s \033[1;34m| \033[1;37m%-16s \033[1;34m| \033[1;37m%-14s \033[1;34m|\n",
            index++, row[1], row[2], row[3]);

        vehicleRegistrationNumbers.push_back(row[1]); // Store the registration number for reference
    }

    // Close the table
    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";



    // Ask user to select a vehicle to update
    string choice;
    cout << "\033[1;93mEnter the number of the vehicle you want to update (or press 'q' to quit): \033[0m";
    while (true) {
        cin >> choice;

        // Allow quitting to Vehicle Management menu
        if (choice == "q" || choice == "Q") {
            cout << "\n\033[1;94mReturning to the Vehicle Management menu"; // Set text color to blue
            for (int i = 0; i < 3; ++i) {
                cout << ".";
                cout.flush(); // Ensure each dot appears immediately
                this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
            }
            cout << "\033[0m\n"; // Reset text color
            system("cls");
            VehicleManagment(OwnerID); // Redirect to Vehicle Management menu
            return;
        }

        // Validate the choice
        int indexChoice;
        try {
            indexChoice = stoi(choice);
            if (indexChoice >= 1 && indexChoice < index) {
                registrationNumber = vehicleRegistrationNumbers[indexChoice - 1];
                break;
            }
            else {
                throw invalid_argument("Invalid index");
            }
        }
        catch (invalid_argument&) {
            cout << "\033[1;91mInvalid choice. Please enter a valid number or 'q' to quit.\033[0m\n";
        }
    }

    // Fetch the selected vehicle details based on the registration number and OwnerID
    string checkVehicle_query = "SELECT * FROM Vehicle WHERE Registration_Number = '" + registrationNumber + "' AND OwnerID = " + to_string(OwnerID);
    const char* check_query = checkVehicle_query.c_str();
    qstate = mysql_query(conn, check_query);
    if (qstate) {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL || res->row_count == 0) {
        cout << "\033[1;91mNo vehicle found with the provided registration number for this owner.\033[0m\n";
        return;
    }

    // Retrieve current vehicle details for updating
    row = mysql_fetch_row(res);
    brand = row[2];
    model = row[3];
    color = row[4];
    engineCapacityStr = row[5];
    vehicleTypeStr = row[8];
    ownershipTypeStr = row[9];
    regionStr = row[10];
    manufacturingYear = row[11];

    // Input new vehicle details, with option to keep current data by pressing Enter
    cout << "\033[1;93mEnter New Brand (current: " << brand << "): \033[0m";
    cin.ignore();
    getline(cin, brand);
    if (brand.empty()) {
        brand = row[2];  // Retain current brand if no new input
    }

    cout << "\033[1;93mEnter New Model (current: " << model << "): \033[0m";
    getline(cin, model);
    if (model.empty()) {
        model = row[3];  // Retain current model if no new input
    }

    cout << "\033[1;93mEnter New Color (current: " << color << "): \033[0m";
    getline(cin, color);
    if (color.empty()) {
        color = row[4];  // Retain current color if no new input
    }

    double engineCapacity = 0;
    while (true) {
        cout << "\033[1;93mEnter New Engine Capacity (current: " << engineCapacityStr << "): \033[0m";
        getline(cin, engineCapacityStr);

        if (engineCapacityStr.empty()) {
            engineCapacityStr = row[5];
            engineCapacity = stod(engineCapacityStr);
            break;
        }

        // Check if input is numeric using regex
        if (regex_match(engineCapacityStr, regex("^[0-9]*\\.?[0-9]+$"))) {
            try {
                engineCapacity = stod(engineCapacityStr);
                break; // Valid input, exit loop
            }
            catch (...) {
                cout << "\033[1;91mError: Unable to process engine capacity. Please enter a valid number.\033[0m\n";
            }
        }
        else {
            cout << "\033[1;91mInvalid input. Please enter a numeric value for engine capacity.\033[0m\n";
        }
    }

    // Vehicle type selection
    cout << endl;
    cout << "\033[93mSELECT THE VEHICLE TYPE:\n1. Saloon (Sedan / Hatchback / Coupe / Wagon / Convertible) \n2. Non-Saloon (MPV / SUV / Pick-up / Commercial) \nEnter your choice: ";
    while (true) {
        if (cin >> vehicleType && (vehicleType == 1 || vehicleType == 2)) {
            vehicleTypeStr = (vehicleType == 1) ? "Saloon" : "Non-Saloon";
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2 for the vehicle type." << endl;
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Ownership type selection
    cout << endl;
    cout << "\033[93mSELECT THE OWNERSHIP TYPE:\n1. Private\n2. Company\nEnter your choice: ";
    while (true) {
        if (cin >> ownershipType && (ownershipType == 1 || ownershipType == 2)) {
            ownershipTypeStr = (ownershipType == 1) ? "Private" : "Company";
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2 for the ownership type." << endl;
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Region selection
    cout << endl;
    while (true) {
        cout << "\033[93mSELECT THE REGION:\n1. Peninsular Malaysia\n2. Sabah/Sarawak\nEnter your choice: ";
        if (cin >> regionChoice && (regionChoice == 1 || regionChoice == 2)) {
            regionStr = (regionChoice == 1) ? "Peninsular Malaysia" : "Sabah/Sarawak";
            cin.ignore();
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 or 2 for the region." << endl;
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }
    }

    // Calculate road tax
    roadTax = to_string(calculateRoadTax(conn, engineCapacity, regionChoice, vehicleType, ownershipType));

    // Input and validate Manufacturing Year
    while (true) {
        cout << "\033[1;93mEnter New Manufacturing Year (YYYY): \033[0m";
        getline(cin, manufacturingYear);

        if (manufacturingYear.empty()) {
            manufacturingYear = row[11];  // Retain current year if no new input
            break;
        }

        if (regex_match(manufacturingYear, regex("\\d{4}"))) { // Check format
            int year = stoi(manufacturingYear);
            if (year >= 1886 && year <= 2024) { // Reasonable range for manufacturing year
                break;
            }
            else {
                cout << "\033[1;91mInvalid year. Please enter a realistic manufacturing year (e.g., 2000).\033[0m\n";
            }
        }
        else {
            cout << "\033[1;91mInvalid format. Please enter year in YYYY format.\033[0m\n";
        }
    }

    // Update the vehicle record in the database
    string update_query = "UPDATE Vehicle SET Brand = '" + brand + "', Model = '" + model + "', VehicleType = '" + vehicleTypeStr +
        "', OwnershipType = '" + ownershipTypeStr + "', Region = '" + regionStr + "', Color = '" + color +
        "', EngineCapacity = '" + engineCapacityStr + "', RoadTax = '" + roadTax +
        "', Manufacturing_Year = '" + manufacturingYear + "' WHERE Registration_Number = '" + registrationNumber +
        "' AND OwnerID = " + to_string(OwnerID);
    const char* update_query_str = update_query.c_str();
    qstate = mysql_query(conn, update_query_str);

    if (!qstate) {
        cout << "\033[1;92mVehicle information updated successfully! Press Enter to continue...\033[0m";
        cin.get();
        VehicleManagment(OwnerID); // Go back to the owner menu
    }
    else {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
    }
}

void removeVehicle(int OwnerID) {
    system("cls");

    cout << "\033[1;93m VEHICLE REMOVE :\033[0m\n\n";

    string query = "SELECT VehicleID, Registration_Number, Brand, Model FROM Vehicle WHERE OwnerID = " + to_string(OwnerID);
    const char* query_str = query.c_str();

    qstate = mysql_query(conn, query_str);
    if (qstate) {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == NULL || mysql_num_rows(res) == 0) {
        cout << "\033[1;91mYou do not own any vehicles.\033[0m\n";
        return;
    }

    // Display vehicles
    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";
    cout << "\033[1;34m| No. | \033[1;37mRegistration No.   \033[1;34m| \033[1;37mBrand            \033[1;34m| \033[1;37mModel          \033[1;34m|\033[0m\n";
    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";

    int index = 1;
    vector<string> vehicleIDs;
    while (row = mysql_fetch_row(res)) {
        cout << "\033[1;34m| \033[1;37m";
        printf("%-3d \033[1;34m| \033[1;37m%-18s \033[1;34m| \033[1;37m%-16s \033[1;34m| \033[1;37m%-15s\033[1;34m|\n",
            index++, row[1], row[2], row[3]);
        vehicleIDs.push_back(row[0]);
    }
    cout << "\033[1;34m+-----+--------------------+------------------+----------------+\033[0m\n";

    string choice;
    cout << "\nEnter the number of the vehicle you want to remove (or press 'q' to quit): ";
    while (true) {
        cin >> choice;

        if (choice == "q" || choice == "Q") {
            cout << "\033[1;94mReturning to the Vehicle Management menu\033[0m\n";
            for (int i = 0; i < 3; ++i) {
                cout << ".";
                cout.flush(); // Ensure each dot appears immediately
                this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
            }
            system("cls");
            return;
        }

        int indexChoice;
        try {
            indexChoice = stoi(choice);
            if (indexChoice >= 1 && indexChoice <= vehicleIDs.size()) {
                string vehicleID = vehicleIDs[indexChoice - 1];

                // Export related data before deletion
                string penaltyQuery = "SELECT * FROM Penalty WHERE VehicleID = " + vehicleID;
                if (mysql_query(conn, penaltyQuery.c_str()) == 0) {
                    MYSQL_RES* penaltyRes = mysql_store_result(conn);
                    if (penaltyRes) {
                        exportToCSV("Penalty.csv", penaltyRes);
                        mysql_free_result(penaltyRes);
                    }
                }

                string penaltyPaymentQuery = "SELECT * FROM PenaltyPayment WHERE PenaltyID IN (SELECT PenaltyID FROM Penalty WHERE VehicleID = " + vehicleID + ")";
                if (mysql_query(conn, penaltyPaymentQuery.c_str()) == 0) {
                    MYSQL_RES* penaltyPaymentRes = mysql_store_result(conn);
                    if (penaltyPaymentRes) {
                        exportToCSV("PenaltyPayment.csv", penaltyPaymentRes);
                        mysql_free_result(penaltyPaymentRes);
                    }
                }

                string roadtaxQuery = "SELECT * FROM RoadtaxRenewal WHERE VehicleID = " + vehicleID;
                if (mysql_query(conn, roadtaxQuery.c_str()) == 0) {
                    MYSQL_RES* roadtaxRes = mysql_store_result(conn);
                    if (roadtaxRes) {
                        exportToCSV("RoadtaxRenewal.csv", roadtaxRes);
                        mysql_free_result(roadtaxRes);
                    }
                }

                string vehicleQuery = "SELECT * FROM Vehicle WHERE VehicleID = " + vehicleID;
                if (mysql_query(conn, vehicleQuery.c_str()) == 0) {
                    MYSQL_RES* vehicleRes = mysql_store_result(conn);
                    if (vehicleRes) {
                        exportToCSV("Vehicle.csv", vehicleRes);
                        mysql_free_result(vehicleRes);
                    }
                }

                // Proceed with deletions
                string deleteQueries[] = {
                    "DELETE FROM PenaltyPayment WHERE PenaltyID IN (SELECT PenaltyID FROM Penalty WHERE VehicleID = " + vehicleID + ")",
                    "DELETE FROM Penalty WHERE VehicleID = " + vehicleID,
                    "DELETE FROM RoadtaxRenewal WHERE VehicleID = " + vehicleID,
                    "DELETE FROM Vehicle WHERE VehicleID = " + vehicleID
                };

                for (const string& deleteQuery : deleteQueries) {
                    if (mysql_query(conn, deleteQuery.c_str()) != 0) {
                        cout << "\033[1;91mFailed to execute: " << deleteQuery << "\nError: " << mysql_errno(conn) << "\033[0m\n";
                        return;
                    }
                }

                cout << "\033[1;92mVehicle removed successfully! Press Enter to continue...\033[0m";
                cin.ignore();
                cin.get();
                return;
            }
            else {
                throw invalid_argument("Invalid index");
            }
        }
        catch (invalid_argument&) {
            cout << "\033[1;91mInvalid choice. Please enter a valid number or 'q' to quit.\033[0m\n";
        }
    }

    mysql_free_result(res);
    system("cls");
}

void UpdateOwnerDetails(int OwnerID) {
    system("cls");

    // Display the header with styled design
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m           <<< UPDATE OWNER DETAILS >>>             \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    string name, phone, birthdate, oldPassword, newPassword, confirmPassword;
    int age = -1;

    cout << "\033[1;34m|  \033[1;37mEnter new name (leave blank to keep unchanged) or 'q' to quit: \033[0m";
    cin.ignore(); // Clear input buffer
    getline(cin, name);

    // Check if the user wants to quit
    if (name == "q" || name == "Q") {
        cout << "\n\033[1;94mExiting the update process..."; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1500)); // Delay for 1.5 seconds
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Exit the function
    }

    cout << endl;

    cout << "\033[1;34m| \033[1;37mEnter new phone number (leave blank to keep unchanged): \033[0m";
    getline(cin, phone);
    cout << endl;

    cout << "\033[1;34m| \033[1;37mEnter year of birth (leave blank to keep unchanged): \033[0m";
    getline(cin, birthdate);
    cout << endl;

    // Calculate age if the year of birth is provided
    if (!birthdate.empty()) {
        // Validate the year of birth
        if (!all_of(birthdate.begin(), birthdate.end(), ::isdigit)) {
            cout << "\033[1;91m| Invalid year of birth. Please enter a valid year.\033[0m\n";
            system("pause");
            return UpdateOwnerDetails(OwnerID);
        }

        int yearOfBirth = stoi(birthdate);

        // Get the current year
        time_t t = time(0);
        tm now;
        localtime_s(&now, &t);
        int currentYear = now.tm_year + 1900;

        if (yearOfBirth < 1900 || yearOfBirth > currentYear) {
            cout << "\033[1;91m| Invalid year of birth. Please enter a year between 1900 and " << currentYear << ".\033[0m\n";
            system("pause");
            return UpdateOwnerDetails(OwnerID);
        }

        // Calculate age
        age = currentYear - yearOfBirth;
    }

    // Build update query for non-password fields
    string query = "UPDATE VehicleOwner SET ";
    bool first = true;
    bool hasUpdate = false;  // Flag to check if any field is updated

    if (!name.empty()) {
        query += "Name = '" + name + "'";
        first = false;
        hasUpdate = true;
    }
    if (!phone.empty()) {
        if (!first) query += ", ";
        query += "Phone = '" + phone + "'";
        first = false;
        hasUpdate = true;
    }
    if (age != -1) {
        if (!first) query += ", ";
        query += "Age = " + to_string(age);
        hasUpdate = true;
    }

    // If no fields are updated, show a message
    if (!hasUpdate) {
        cout << "\033[1;91m| No changes to update.\033[0m\n";
    }
    else {
        query += " WHERE OwnerID = " + to_string(OwnerID);


        if (mysql_query(conn, query.c_str()) == 0) {
            cout << "\033[1;92m| Owner details updated successfully.\033[0m\n";
        }
        else {
            cout << "\033[1;91m| Error updating owner details: \033[0m" << mysql_error(conn) << endl;
            system("pause");
            return;
        }
    }

    // Ask if the user wants to change the password (always ask, even if no details are updated)
    char changePasswordChoice;
    cout << "\033[1;34m| \033[1;37mDo you want to change your password? (Y/N): \033[0m";
    cin >> changePasswordChoice;

    if (changePasswordChoice == 'Y' || changePasswordChoice == 'y') {
        cin.ignore(); // Clear input buffer
        cout << endl;

        // Verify old password
        cout << "\033[1;34m| \033[1;37mEnter old password: \033[0m";
        getline(cin, oldPassword);

        string verifyQuery = "SELECT OwnerID FROM VehicleOwner WHERE OwnerID = " + to_string(OwnerID) + " AND Password = '" + oldPassword + "'";
        if (mysql_query(conn, verifyQuery.c_str()) != 0) {
            cout << "\033[1;91m| Error verifying password: \033[0m" << mysql_error(conn) << endl;
            system("pause");
            return;
        }

        MYSQL_RES* res = mysql_store_result(conn);
        if (res && mysql_num_rows(res) == 0) {
            cout << "\033[1;91m| Incorrect old password. Cannot proceed with password change.\033[0m\n";
            mysql_free_result(res);
            system("pause");
            return;
        }
        mysql_free_result(res);
        cout << endl;

        // Input and confirm new password
        cout << "\033[1;34m| \033[1;37mEnter new password: \033[0m";
        getline(cin, newPassword);
        cout << endl;
        cout << "\033[1;34m| \033[1;37mRe-enter new password: \033[0m";
        getline(cin, confirmPassword);
        cout << endl;

        if (newPassword != confirmPassword) {
            cout << "\033[1;91m| Passwords do not match. Please try again.\033[0m\n";
            system("pause");
            return UpdateOwnerDetails(OwnerID);
        }

        // Update password in database
        string passwordQuery = "UPDATE VehicleOwner SET Password = '" + newPassword + "' WHERE OwnerID = " + to_string(OwnerID);
        if (mysql_query(conn, passwordQuery.c_str()) == 0) {
            cout << "\033[1;92m| Password updated successfully.\033[0m\n";
        }
        else {
            cout << "\033[1;91m| Error updating password: \033[0m" << mysql_error(conn) << endl;
        }
    }

    system("pause");
    ownermenu(); // Return to the owner menu
}

void exportToCSV(const string& filename, MYSQL_RES* result) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        cout << "\033[1;91mFailed to open file for writing: " << filename << "\033[0m\n";
        return;
    }

    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    int numFields = mysql_num_fields(result);

    // Write headers
    for (int i = 0; i < numFields; ++i) {
        file << fields[i].name;
        if (i < numFields - 1)
            file << ",";
    }
    file << "\n";

    // Write rows
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))) {
        for (int i = 0; i < numFields; ++i) {
            file << (row[i] ? row[i] : "");
            if (i < numFields - 1)
                file << ",";
        }
        file << "\n";
    }

    file.close();
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//officer funtions definition
//-------------------------------------------------------------------------------------------------------------------------------------------------------------

void officeraction(int OfficerID) {
    system("cls");

    cout << "OFFICER ID: " << OfficerID << endl;
    cout << endl;

    int officerChoice;

    // Input validation loop for officer choice
    while (true) {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m               <<< OFFICER ACTIONS >>>              \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Penalty Management                   \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Generate Report                      \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. View Data                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Search Data                          \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. Update Road Tax Rates                \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. Change Access Key                    \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m7. Change Personal Details              \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m8. Graph generation                     \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m9. Logout                               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;93m Choose a number from (1-9) : \033[0m ";

        // Read user input and validate
        if (cin >> officerChoice) {
            switch (officerChoice) {
            case 1:
                PenaltyManagement(OfficerID); // Function to manage penalties
                break;
            case 2:
                GenerateReport(OfficerID); // Function to generate reports
                break;
            case 3:
                ViewDataMenu(conn);
                system("pause");
                break;
            case 4:
                SearchDataMenu(conn);
                break;
            case 5:
                UpdateRoadTaxRates(conn);
                break;
            case 6:
                ChangeAccessKey(OfficerID); // Function to change access key
                break;
            case 7:
                UpdateOfficerDetails(OfficerID);
                break;
            case 8:
                FetchAndVisualizeData(conn);
                break;
            case 9:
                cout << "\033[1;93m Returning to Main Menu... \033[0m" << endl;
                main();  // Replace with mainMenu() or appropriate function to return to the main menu
                break;
            default:
                cout << "\033[1;91mInvalid choice! Please try again.\033[0m\n";
                system("pause");
                system("cls");
                break;  // Invalid menu choice, loop back to input
            }
        }
        else {
            cout << "\033[1;91mInvalid choice! Please enter a valid number.\033[0m\n";
            cin.clear();                // Clear error state
            cin.ignore(INT_MAX, '\n');  // Ignore invalid input
            system("pause");
        }
        system("cls");
    }
}

void ChangeAccessKey(int OfficerID) {
    system("cls");

    string newAccessKeyInput, confirmAccessKeyInput;
    int newAccessKey, confirmAccessKey;

    cout << "\033[1;93mChange Access Key\033[0m\n";
    cout << "Officer ID: " << OfficerID << endl;

    // Prompt for new access key
    cout << "\033[1;93mEnter New Access Key (or press 'q' to quit): \033[0m";
    cin >> newAccessKeyInput;

    // Check if user entered 'q' to quit
    if (newAccessKeyInput == "q" || newAccessKeyInput == "Q") {
        cout << "\n\033[1;94mReturning to the Officer menu"; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << ".";
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1 seconds
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        officeraction(OfficerID);
        return;
    }

    // Convert input to integer
    try {
        newAccessKey = stoi(newAccessKeyInput);
    }
    catch (...) {
        cout << "\033[1;91mInvalid input. Please enter a numeric value.\033[0m\n";
        system("pause");
        officeraction(OfficerID);
        return;
    }

    // Prompt for confirmation
    cout << "\033[1;93mConfirm New Access Key (or press 'q' to quit): \033[0m";
    cin >> confirmAccessKeyInput;

    // Check if user entered 'q' to quit
    if (confirmAccessKeyInput == "q" || confirmAccessKeyInput == "Q") {
        cout << "\033[1;91mOperation canceled by the user.\033[0m\n";
        system("pause");
        officeraction(OfficerID);
        return;
    }

    // Convert input to integer
    try {
        confirmAccessKey = stoi(confirmAccessKeyInput);
    }
    catch (...) {
        cout << "\033[1;91mInvalid input. Please enter a numeric value.\033[0m\n";
        system("pause");
        officeraction(OfficerID);
        return;
    }

    // Validate access key match
    if (newAccessKey != confirmAccessKey) {
        cout << "\033[1;91mNew Access Keys do not match. Please try again.\033[0m\n";
        system("pause");
        officeraction(OfficerID);
        return;
    }

    // Move all current keys to history
    string selectQuery = "SELECT OfficerID, AccessKey FROM OfficerAccessKey";
    const char* selectQ = selectQuery.c_str();
    qstate = mysql_query(conn, selectQ);

    if (!qstate) {
        res = mysql_store_result(conn);
        while ((row = mysql_fetch_row(res))) {
            int oldOfficerID = atoi(row[0]);
            int oldAccessKey = atoi(row[1]);

            // Insert into OfficerAccessKeyHistory
            string historyInsertQuery = "INSERT INTO OfficerAccessKeyHistory (OfficerID, AccessKey, ChangeTimestamp) VALUES (" +
                to_string(oldOfficerID) + ", " + to_string(oldAccessKey) + ", NOW())";
            const char* historyInsertQ = historyInsertQuery.c_str();
            if (mysql_query(conn, historyInsertQ)) {
                cout << "\033[1;91mFailed to store the old access key in history.\033[0m\n";
                system("pause");
                officeraction(OfficerID);
                return;
            }
        }
    }

    // Delete all records from OfficerAccessKey
    string deleteQuery = "DELETE FROM OfficerAccessKey";
    const char* deleteQ = deleteQuery.c_str();
    if (mysql_query(conn, deleteQ)) {
        cout << "\033[1;91mFailed to delete the old access keys.\033[0m\n";
        system("pause");
        officeraction(OfficerID);
        return;
    }

    // Insert the new access key into OfficerAccessKey
    string insertQuery = "INSERT INTO OfficerAccessKey (OfficerID, AccessKey) VALUES (" +
        to_string(OfficerID) + ", " + to_string(newAccessKey) + ")";
    const char* insertQ = insertQuery.c_str();
    if (mysql_query(conn, insertQ)) {
        cout << "\033[1;91mFailed to insert the new access key.\033[0m\n";
        system("pause");
        officeraction(OfficerID);
        return;
    }

    cout << "\033[1;92mAccess Key has been successfully changed!\033[0m\n";
    system("pause");
    officeraction(OfficerID);
}

void PenaltyManagement(int OfficerID) {
    system("cls");

    cout << "OFFICER ID: " << OfficerID << endl;
    cout << endl;

    int officerChoice;

    // Input validation loop for officer choice
    while (true) {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                         ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< PENALTY MANAGEMENT >>>                 \033[1;34m||\n";
        cout << "||                                                         ||\n";
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||                                                         ||\n";
        cout << "\033[1;34m||    +-----------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Add Penalty                               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Update Penalty                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Remove Penalty                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Back                                      \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +-----------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                         ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;93mChoose a number from (1-4): \033[0m";


        // Read user input and validate
        if (cin >> officerChoice) {
            switch (officerChoice) {
            case 1:
                AddPenalty(OfficerID); // Function to add a penalty
                break;
            case 2:
                UpdatePenalty(OfficerID); // Function to update an existing penalty
                break;
            case 3:
                RemovePenalty(OfficerID); // Function to remove a penalty
                break;
            case 4:
                cout << endl;
                cout << "\033[1;94mReturning to Officer Menu\033[0m" ;
                for (int i = 0; i < 3; ++i) {
                    cout << "."; // Print dot
                    cout.flush(); // Ensure each dot appears immediately
                    this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
                }
                cout << "\033[0m" << endl; // Reset text color
                
                officeraction(OfficerID); // Return to the officer action menu

                break;
            default:
                cout << "\033[1;91m Invalid Choice in Penalty Management... \033[0m" << endl;
                system("pause");
                system("cls");
                break;
            }
        }
        else {
            cout << "\033[1;91m Invalid input! Please enter a valid number.\033[0m\n";
            cin.clear();                // Clear error state
            cin.ignore(INT_MAX, '\n');  // Ignore invalid input
            system("pause");

        }system("cls");
    }
}

void GenerateReport(int OfficerID) {
    system("cls");

    cout << "\033[1;34m``===============================================================``\n";
    cout << "||                                                              ||\n";
    cout << "\033[1;34m||\033[1;37m                 <<< RTAS - Generate Report >>>               \033[1;34m||\n";
    cout << "||                                                              ||\n";
    cout << "\033[1;34m``===============================================================``\n";
    cout << "\033[1;34m||    +-----------------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Vehicle with the highest penalty                \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Owner with the highest penalty                  \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m3. Most common penalty reason                      \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m4. Owner with the highest number of penalties      \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m5. Total revenue from penalties                    \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m6. Total revenue from road tax                     \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m7. Vehicles due for road tax renewal in 30 days    \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m8. Total number of vehicles registered             \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m9. Total number of penalties issued                \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m10. Percentage of penalties paid vs unpaid         \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m11. Average penalty amount                         \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m12. Owners with no penalties                       \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m13. View all reports                               \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m14. Back to Officer Menu                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +-----------------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                               ||\n";
    cout << "\033[1;34m``===============================================================``\n";
    cout << "\033[1;93mEnter your choice: \033[0m";


    int choice;
    cin >> choice;

    if (choice == 14) {
        officeraction(OfficerID);
        return;
    }

    if (choice < 1 || choice > 13) {
        cout << "\033[1;91mInvalid choice! Please enter a number between 1 and 14.\033[0m\n";
        system("pause");
        GenerateReport(OfficerID);
        return;
    }

    // Helper function to display a section title
    auto displaySectionTitle = [](const string& title) {
        cout << "\n---------------------------------------------------------------\n";
        cout << " " << title << "\n";
        cout << "---------------------------------------------------------------\n";
        };

    // Display all reports if choice is 13
    bool viewAll = (choice == 13);

    if (viewAll || choice == 1) {
        displaySectionTitle("Vehicle with the Highest Penalty");
        string query = "SELECT V.Registration_Number, MAX(P.Penalty_Amount) AS HighestPenalty "
            "FROM Penalty P "
            "JOIN Vehicle V ON P.VehicleID = V.VehicleID "
            "GROUP BY V.Registration_Number "
            "ORDER BY HighestPenalty DESC LIMIT 1";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res && (mysql_num_rows(res) > 0)) {
                MYSQL_ROW row = mysql_fetch_row(res);
                cout << "Vehicle with the highest penalty: " << row[0] << " (RM " << row[1] << ")\n";
            }
            else {
                cout << "No penalties found.\n";
            }
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 2) {
        displaySectionTitle("Owner with the Highest Total Penalties");
        string query = "SELECT O.Name, SUM(P.Penalty_Amount) AS TotalPenalty "
            "FROM Penalty P "
            "JOIN Vehicle V ON P.VehicleID = V.VehicleID "
            "JOIN VehicleOwner O ON V.OwnerID = O.OwnerID "
            "GROUP BY O.OwnerID "
            "ORDER BY TotalPenalty DESC LIMIT 1";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res && (mysql_num_rows(res) > 0)) {
                MYSQL_ROW row = mysql_fetch_row(res);
                cout << "Owner with the highest total penalties: " << row[0] << " (RM " << row[1] << ")\n";
            }
            else {
                cout << "No penalties found for owners.\n";
            }
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 3) {
        displaySectionTitle("Most Common Penalty Reason");
        string query = "SELECT Penalty_Reason, COUNT(*) AS Frequency "
            "FROM Penalty "
            "GROUP BY Penalty_Reason "
            "ORDER BY Frequency DESC LIMIT 1";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res && (mysql_num_rows(res) > 0)) {
                MYSQL_ROW row = mysql_fetch_row(res);
                cout << "Most common penalty reason: " << row[0] << " (Issued " << row[1] << " times)\n";
            }
            else {
                cout << "No penalty data found.\n";
            }
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 4) {
        displaySectionTitle("Owner with the Highest Number of Penalties");
        string query = "SELECT O.Name, COUNT(P.PenaltyID) AS PenaltyCount "
            "FROM VehicleOwner O "
            "JOIN Vehicle V ON O.OwnerID = V.OwnerID "
            "JOIN Penalty P ON V.VehicleID = P.VehicleID "
            "GROUP BY O.OwnerID "
            "ORDER BY PenaltyCount DESC LIMIT 1";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res && (mysql_num_rows(res) > 0)) {
                MYSQL_ROW row = mysql_fetch_row(res);
                cout << "Owner with the highest number of penalties: " << row[0] << " (" << row[1] << " penalties)\n";
            }
            else {
                cout << "No penalty data found for owners.\n";
            }
            mysql_free_result(res);
        }
    }


    if (viewAll || choice == 5) {
        displaySectionTitle("Total Revenue from Penalties");
        string query = "SELECT SUM(Penalty_Amount) FROM Penalty WHERE Status = 'Paid'";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res && (mysql_num_rows(res) > 0)) {
                MYSQL_ROW row = mysql_fetch_row(res);
                cout << "Total revenue from penalties: RM " << row[0] << "\n";
            }
            else {
                cout << "No penalty revenue data found.\n";
            }
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 6) {
        displaySectionTitle("Total Revenue from Road Tax");

        // Query to fetch total revenue from RoadTaxRenew table
        string query = "SELECT SUM(AmountPaid) AS TotalRevenue FROM roadtaxrenewal";

        // Execute query
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res) {
                MYSQL_ROW row = mysql_fetch_row(res);

                // Check if result is valid
                if (row && row[0]) {
                    double totalRevenue = atof(row[0]);
                    cout << "Total revenue from road tax: RM "
                        << std::fixed << std::setprecision(2) << totalRevenue << "\n";
                }
                else {
                    cout << "No road tax revenue data found (Table might be empty).\n";
                }

                mysql_free_result(res);
            }
            else {
                // Error in fetching results
                cout << "Error fetching results: " << mysql_error(conn) << "\n";
            }
        }
        else {
            // Error in executing query
            cout << "Query execution failed: " << mysql_error(conn) << "\n";
        }
    }



    if (viewAll || choice == 7) {
        displaySectionTitle("Vehicles Due for Road Tax Renewal Soon");
        string query = "SELECT Registration_Number, RoadTax_Registration_Date "
            "FROM Vehicle "
            "WHERE RoadTax_Registration_Date BETWEEN CURDATE() AND CURDATE() + INTERVAL 30 DAY";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (res && (mysql_num_rows(res) > 0)) {
                MYSQL_ROW row;
                while ((row = mysql_fetch_row(res)) != nullptr) {
                    cout << " - " << row[0] << " (Renewal Date: " << row[1] << ")\n";
                }
            }
            else {
                cout << "No vehicles due for road tax renewal found.\n";
            }
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 8) {
        displaySectionTitle("Total Number of Vehicles Registered");
        string query = "SELECT COUNT(*) FROM Vehicle";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            MYSQL_ROW row = mysql_fetch_row(res);
            cout << "Total vehicles registered: " << row[0] << "\n";
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 9) {
        displaySectionTitle("Total Number of Penalties Issued");
        string query = "SELECT COUNT(*) FROM Penalty";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            MYSQL_ROW row = mysql_fetch_row(res);
            cout << "Total penalties issued: " << row[0] << "\n";
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 10) {
        displaySectionTitle("Percentage of Penalties Paid vs Unpaid");
        string query = "SELECT "
            "(SELECT COUNT(*) FROM Penalty WHERE Status = 'Paid') AS Paid, "
            "(SELECT COUNT(*) FROM Penalty WHERE Status = 'Unpaid') AS Unpaid";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            MYSQL_ROW row = mysql_fetch_row(res);
            int paid = atoi(row[0]);
            int unpaid = atoi(row[1]);
            int total = paid + unpaid;
            cout << "Penalties Paid: " << (paid * 100.0 / total) << "%\n";
            cout << "Penalties Unpaid: " << (unpaid * 100.0 / total) << "%\n";
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 11) {
        displaySectionTitle("Average Penalty Amount");
        string query = "SELECT AVG(Penalty_Amount) FROM Penalty";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            MYSQL_ROW row = mysql_fetch_row(res);
            cout << "Average penalty amount: RM " << row[0] << "\n";
            mysql_free_result(res);
        }
    }

    if (viewAll || choice == 12) {
        displaySectionTitle("Owners with No Penalties");
        string query = "SELECT Name FROM VehicleOwner O "
            "WHERE NOT EXISTS (SELECT * FROM Vehicle V "
            "JOIN Penalty P ON V.VehicleID = P.VehicleID WHERE V.OwnerID = O.OwnerID)";
        if (mysql_query(conn, query.c_str()) == 0) {
            MYSQL_RES* res = mysql_store_result(conn);
            if (mysql_num_rows(res) > 0) {
                MYSQL_ROW row;
                while ((row = mysql_fetch_row(res)) != nullptr) {
                    cout << " - " << row[0] << "\n";
                }
            }
            else {
                cout << "All owners have penalties.\n";
            }
            mysql_free_result(res);
        }
    }

    cout << "\nReport generation complete. Press any key to return.";
    char ch = _getch();
    GenerateReport(OfficerID); // Allow the officer to view more reports
}

void AddPenalty(int OfficerID) {
    system("cls");
    string registrationNumber, penaltyReason, penaltyAmountStr;
    double penaltyAmount;
    int vehicleID;

    cout << "\033[1;93m ADD PENALTY:\033[0m\n";
    cout << endl;

    // Input Registration Number
    cout << "\033[1;93mEnter Vehicle Registration Number (or 'q' to quit): \033[0m";
    cin.ignore(); // Clear any lingering input
    getline(cin, registrationNumber);

    // Check if the user wants to quit
    if (registrationNumber == "q" || registrationNumber == "Q") {
        cout << "\n\033[1;94mExiting the penalty addition process..."; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1000)); 
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Exit the function
    }

    // Check if vehicle exists and retrieve VehicleID
    string checkVehicle_query = "SELECT VehicleID FROM Vehicle WHERE Registration_Number = '" + registrationNumber + "'";
    const char* check_query = checkVehicle_query.c_str();
    qstate = mysql_query(conn, check_query);

    if (qstate || (res = mysql_store_result(conn)) == NULL || mysql_num_rows(res) == 0) {
        cout << "\033[1;91mVehicle not found. Please check the registration number and try again.\033[0m" << endl;
        system("pause");
        return;
    }

    row = mysql_fetch_row(res);
    vehicleID = atoi(row[0]); // Retrieve VehicleID

    // Input Penalty Reason
    cout << "\033[1;93mEnter Reason for Penalty: \033[0m";
    getline(cin, penaltyReason);

    // Input Penalty Amount
    while (true) {
        cout << "\033[1;93mEnter Penalty Amount: \033[0m";
        getline(cin, penaltyAmountStr);

        // Validate numeric input
        if (regex_match(penaltyAmountStr, regex("^[0-9]*\\.?[0-9]+$"))) {
            try {
                penaltyAmount = stod(penaltyAmountStr);
                if (penaltyAmount > 0) break; // Valid positive amount
                else cout << "\033[1;91mAmount must be greater than zero.\033[0m\n";
            }
            catch (...) {
                cout << "\033[1;91mError: Unable to process amount. Please enter a valid number.\033[0m\n";
            }
        }
        else {
            cout << "\033[1;91mInvalid input. Please enter a numeric value for penalty amount.\033[0m\n";
        }
    }

    // Get Current Date using localtime_s
    time_t now = time(0);
    tm localTime;
    localtime_s(&localTime, &now);

    string dateIssued = to_string(1900 + localTime.tm_year) + "-" +
        (localTime.tm_mon + 1 < 10 ? "0" : "") + to_string(localTime.tm_mon + 1) + "-" +
        (localTime.tm_mday < 10 ? "0" : "") + to_string(localTime.tm_mday);

    // Insert Penalty Record into Database
    string insertPenalty_query = "INSERT INTO Penalty(PenaltyID, VehicleID, OfficerID, Penalty_Reason, Penalty_Amount, Date_Issued, Status) "
        "VALUES (NULL, " + to_string(vehicleID) + ", " + to_string(OfficerID) + ", '" + penaltyReason + "', " + to_string(penaltyAmount) + ", '" + dateIssued + "', 'Unpaid')";
    const char* insert_query = insertPenalty_query.c_str();
    qstate = mysql_query(conn, insert_query);

    if (!qstate) {
        cout << "\033[1;92mPenalty added successfully! Press Enter to continue...\033[0m" << endl;
    }
    else {
        cout << "\033[1;91mQuery Execution Problem!\033[0m " << mysql_errno(conn) << endl;
    }
    system("pause");


}

void UpdatePenalty(int OfficerID) {
    system("cls");

    string registrationNumber;
    vector<int> penaltyIDs; // To store penalty IDs for validation
    int penaltyID;
    string newReason, newAmountStr;
    double newAmount = 0;
    string newStatus;
    bool isUpdated = false; // Flag to check if any updates were made

    cout << "\033[1;93m UPDATE PENALTY:\033[0m\n";
    cout << endl;

    // Input Vehicle Registration Number
    cout << "\033[1;93mEnter Vehicle Registration Number (or 'q' to quit): \033[0m";
    cin.ignore(); // Clear input buffer
    getline(cin, registrationNumber);

    // Check if user wants to quit
    if (registrationNumber == "q" || registrationNumber == "Q") {
        cout << "\n\033[1;94mExiting the penalty update process..."; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1000)); 
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Exit the function
    }

    // Query to fetch penalties for the given registration number
    string query = "SELECT p.PenaltyID, p.Penalty_Reason, p.Penalty_Amount, p.Date_Issued, p.Status "
        "FROM Penalty p "
        "JOIN Vehicle v ON p.VehicleID = v.VehicleID "
        "WHERE v.Registration_Number = '" + registrationNumber + "'";
    const char* q = query.c_str();
    qstate = mysql_query(conn, q);

    if (!qstate) {
        res = mysql_store_result(conn);

        // Check if penalties exist for the vehicle
        if (res->row_count > 0) {
            cout << "\033[1;93mPenalties for Vehicle Registration Number: " << registrationNumber << "\033[0m\n";
            cout << "\033[1;93m--------------------------------------------------------------------------------\033[0m\n";
            cout << left << setw(10) << "ID"
                << setw(20) << "Reason"
                << setw(15) << "Amount"
                << setw(15) << "Date Issued"
                << setw(10) << "Status" << endl;
            cout << "\033[1;93m--------------------------------------------------------------------------------\033[0m\n";

            // Display penalties in a table
            while ((row = mysql_fetch_row(res))) {
                int currentPenaltyID = stoi(row[0]);
                penaltyIDs.push_back(currentPenaltyID);

                cout << left << setw(10) << row[0]   // PenaltyID
                    << setw(20) << row[1]   // Penalty_Reason
                    << setw(15) << row[2]   // Penalty_Amount
                    << setw(15) << row[3]   // Date_Issued
                    << setw(10) << row[4]   // Status
                    << endl;
            }
            cout << "\033[1;93m--------------------------------------------------------------------------------\033[0m\n";

            // Input Penalty ID to update
            while (true) {
                cout << "\033[1;93mEnter Penalty ID to update: \033[0m";
                cin >> penaltyID;

                // Check if the entered ID is valid
                if (find(penaltyIDs.begin(), penaltyIDs.end(), penaltyID) != penaltyIDs.end()) {
                    break;
                }
                else {
                    cout << "\033[1;91mInvalid Penalty ID. Please select a valid ID from the list.\033[0m\n";
                }
            }

            cin.ignore(); // Clear input buffer for subsequent inputs

            // Input new reason
            cout << "\033[1;93mEnter New Reason (press Enter to skip): \033[0m";
            getline(cin, newReason);

            // Input new amount
            while (true) {
                cout << "\033[1;93mEnter New Amount (press Enter to skip): \033[0m";
                getline(cin, newAmountStr);

                if (newAmountStr.empty()) {
                    break; // Skip updating amount
                }

                // Validate that the input is a numeric value
                try {
                    newAmount = stod(newAmountStr);
                    break;
                }
                catch (...) {
                    cout << "\033[1;91mInvalid input. Please enter a valid numeric value.\033[0m\n";
                }
            }

            // Input new status
            cout << "\033[1;93mEnter New Status (Paid/Unpaid, press Enter to skip): \033[0m";
            while (true) {
                getline(cin, newStatus);
                if (newStatus.empty()) {
                    break; // Skip updating status
                }
                if (newStatus == "Paid" || newStatus == "Unpaid") {
                    break;
                }
                else {
                    cout << "\033[1;91mInvalid status. Please enter either 'Paid' or 'Unpaid'.\033[0m\n";
                }
            }

            // Build the update query only if there are updates
            string updateQuery = "UPDATE Penalty SET ";
            bool firstField = true;
            bool hasUpdate = false;

            if (!newReason.empty()) {
                updateQuery += "Penalty_Reason = '" + newReason + "'";
                hasUpdate = true; // Mark as updated
                firstField = false;
            }
            if (!newAmountStr.empty()) {
                if (!firstField) updateQuery += ", ";
                updateQuery += "Penalty_Amount = " + to_string(newAmount);
                hasUpdate = true; // Mark as updated
                firstField = false;
            }
            if (!newStatus.empty()) {
                if (!firstField) updateQuery += ", ";
                updateQuery += "Status = '" + newStatus + "'";
                hasUpdate = true; // Mark as updated
            }

            // If no changes were made, skip the update query and inform the user
            if (!hasUpdate) {
                cout << "\033[1;91mNo changes made to the penalty.\033[0m\n";
            }
            else {
                updateQuery += " WHERE PenaltyID = " + to_string(penaltyID);

                // Execute the update query
                const char* update_q = updateQuery.c_str();
                qstate = mysql_query(conn, update_q);

                if (!qstate) {
                    cout << "\033[1;92mPenalty updated successfully!\033[0m\n";
                }
                else {
                    cout << "\033[1;91mError updating penalty: \033[0m" << mysql_error(conn) << endl;
                }
            }
        }
        else {
            cout << "\033[1;91mNo penalties found for the given Vehicle Registration Number.\033[0m\n";
        }
    }
    else {
        cout << "\033[1;91mQuery Execution Problem: \033[0m" << mysql_error(conn) << endl;
    }

    char ch;
    cout << "\033[1;93mPress Enter to continue...\033[0m";
    ch = _getch();
}

void RemovePenalty(int OfficerID) {
    system("cls");

    string registrationNumber;
    vector<int> penaltyIDs; // To store penalty IDs for validation
    int penaltyID;

    cout << "\033[1;93m REMOVE PENALTY:\033[0m\n";
    cout << endl;

    // Input Vehicle Registration Number
    cout << "\033[1;93mEnter Vehicle Registration Number (or 'q' to quit): \033[0m";
    cin.ignore(); // Clear input buffer
    getline(cin, registrationNumber);

    // Check if user wants to quit
    if (registrationNumber == "q" || registrationNumber == "Q") {
        cout << "\n\033[1;94mExiting the penalty update process..."; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1000)); 
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Exit the function
    }

    // Query to fetch penalties for the given registration number
    string query = "SELECT p.PenaltyID, p.Penalty_Reason, p.Penalty_Amount, p.Date_Issued, p.Status "
        "FROM Penalty p "
        "JOIN Vehicle v ON p.VehicleID = v.VehicleID "
        "WHERE v.Registration_Number = '" + registrationNumber + "'";
    const char* q = query.c_str();
    qstate = mysql_query(conn, q);

    if (!qstate) {
        res = mysql_store_result(conn);

        // Check if penalties exist for the vehicle
        if (res->row_count > 0) {
            cout << "\033[1;93mPenalties for Vehicle Registration Number: " << registrationNumber << "\033[0m\n";
            cout << "\033[1;93m--------------------------------------------------------------------------------\033[0m\n";
            cout << left << setw(10) << "ID"
                << setw(20) << "Reason"
                << setw(15) << "Amount"
                << setw(15) << "Date Issued"
                << setw(10) << "Status" << endl;
            cout << "\033[1;93m--------------------------------------------------------------------------------\033[0m\n";

            // Display penalties in a table
            while ((row = mysql_fetch_row(res))) {
                int currentPenaltyID = stoi(row[0]);
                penaltyIDs.push_back(currentPenaltyID);

                cout << left << setw(10) << row[0]   // PenaltyID
                    << setw(20) << row[1]   // Penalty_Reason
                    << setw(15) << row[2]   // Penalty_Amount
                    << setw(15) << row[3]   // Date_Issued
                    << setw(10) << row[4]   // Status
                    << endl;
            }
            cout << "\033[1;93m--------------------------------------------------------------------------------\033[0m\n";

            // Input Penalty ID to remove
            while (true) {
                cout << "\033[1;93mEnter Penalty ID to remove: \033[0m";
                cin >> penaltyID;

                // Check if the entered ID is valid
                if (find(penaltyIDs.begin(), penaltyIDs.end(), penaltyID) != penaltyIDs.end()) {
                    break;
                }
                else {
                    cout << "\033[1;91mInvalid Penalty ID. Please select a valid ID from the list.\033[0m\n";
                }
            }

            // Remove associated records from penaltypayment table
            string deletePaymentQuery = "DELETE FROM penaltypayment WHERE PenaltyID = " + to_string(penaltyID);
            const char* delete_payment_q = deletePaymentQuery.c_str();
            qstate = mysql_query(conn, delete_payment_q);

            if (!qstate) {
                // Proceed to remove from penalty table
                string deleteQuery = "DELETE FROM Penalty WHERE PenaltyID = " + to_string(penaltyID);
                const char* delete_q = deleteQuery.c_str();
                qstate = mysql_query(conn, delete_q);

                if (!qstate) {
                    cout << "\033[1;92mPenalty removed successfully!\033[0m\n";
                }
                else {
                    cout << "\033[1;91mError removing penalty from Penalty table: \033[0m" << mysql_error(conn) << endl;
                }
            }
            else {
                cout << "\033[1;91mError removing penalty from penaltypayment table: \033[0m" << mysql_error(conn) << endl;
            }
        }
        else {
            cout << "\033[1;91mNo penalties found for the given Vehicle Registration Number.\033[0m\n";
        }
    }
    else {
        cout << "\033[1;91mQuery Execution Problem: \033[0m" << mysql_error(conn) << endl;
    }

    char ch;
    cout << "\033[1;93mPress Enter to continue...\033[0m";
    ch = _getch();
}

void ViewDataMenu(MYSQL* conn) {
    int choice;

    while (true) {  // Infinite loop to keep the menu open until the user chooses to exit
        system("cls");

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m               <<< VIEW DATA MENU >>>               \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. View Penalties                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. View Officers                        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. View Penalty Payments                \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. View Road Tax Renewals               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. View Road Tax Rates                  \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. View Vehicles                        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m7. Back to Main Menu                    \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;93mChoose a number from (1-7) : \033[0m ";

        // Input validation loop
        if (cin >> choice) {
            switch (choice) {
            case 1:
                ViewPenalties(conn);
                break;
            case 2:
                ViewOfficers(conn);
                break;
            case 3:
                ViewPenaltyPayments(conn);
                break;
            case 4:
                ViewRoadTaxRenewals(conn);
                break;
            case 5:
                ViewRoadTaxRates(conn);
                break;
            case 6:
                ViewVehicle(conn);
                break;
            case 7:
                // Return to main menu
                cout << "\033[1;94mReturning to the main menu\033[0m";
                for (int i = 0; i < 3; ++i) {
                    cout << "."; // Print dot
                    cout.flush(); // Ensure each dot appears immediately
                    this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
                }
                cout << "\033[0m" << endl; // Reset text color
                officeraction(OfficerID);
                break;  // Exit the function to return to the main menu
            default:
                cout << "\033[1;91mInvalid choice, please select a valid option.\033[0m\n";
                break;
            }
        }
        else {
            cout << "\033[1;91mInvalid choice! Please enter a valid number.\033[0m\n";
            cin.clear();                // Clear error state
            cin.ignore(INT_MAX, '\n');  // Ignore invalid input
        }

        system("cls");  // Clear the screen for the next loop iteration
    }
}

void ViewPenalties(MYSQL* conn) {
    system("cls");
    string baseQuery = "SELECT PenaltyID, VehicleID, OfficerID, Penalty_Reason, Penalty_Amount, Date_Issued, Status FROM penalty";
    string query = baseQuery;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m               <<< VIEW PENALTIES >>>               \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Ascending                            \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Descending                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << endl;

    cout << "\033[1;93mChoose order: \033[0m";
    int orderChoice;
    cin >> orderChoice;
    cout << endl;
    system("cls");

    if (orderChoice == 1 || orderChoice == 2) {
        string order = (orderChoice == 1) ? "ASC" : "DESC";

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< SORT BY ATTRIBUTES >>>            \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. PenaltyID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. VehicleID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. OfficerID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Penalty_Reason                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. Penalty_Amount                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. Date_Issued                          \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m7. Status                               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;34m\033[1;37mChoose attribute: \033[1;34m\n";

        int attrChoice;
        cin >> attrChoice;
        system("cls");

        switch (attrChoice) {
        case 1: query += " ORDER BY PenaltyID " + order; break;
        case 2: query += " ORDER BY VehicleID " + order; break;
        case 3: query += " ORDER BY OfficerID " + order; break;
        case 4: query += " ORDER BY Penalty_Reason " + order; break;
        case 5: query += " ORDER BY Penalty_Amount " + order; break;
        case 6: query += " ORDER BY Date_Issued " + order; break;
        case 7: query += " ORDER BY Status " + order; break;
        default:
            cout << "\033[1;91mInvalid attribute choice.\033[0m\n";
            return;
        }
    }
    else {
        cout << "\033[1;91mInvalid order choice.\033[0m\n";
        return;
    }

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo penalties found.\033[0m\n";
    }
    else {
        vector<size_t> columnWidths(7, 0);
        vector<string> headers = { "PenaltyID", "VehicleID", "OfficerID", "Penalty_Reason", "Penalty_Amount", "Date_Issued", "Status" };
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0);

        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        string separator(totalWidth, '-');

        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            cout << ((rowCounter++ % 2 == 0) ? "\033[1;97;44m" : "\033[1;97;40m");
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void ViewOfficers(MYSQL* conn) {
    system("cls");
    string baseQuery = "SELECT OfficerID, Name, Age, Phone, Username FROM officer";
    string query = baseQuery;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m               <<< VIEW OFFICERS ORDER >>>          \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Ascending                            \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Descending                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << endl;

    cout << "\033[1;93mChoose order: \033[0m";
    int orderChoice;
    cin >> orderChoice;
    cout << endl;
    cout << endl;
    system("cls");

    if (orderChoice == 1 || orderChoice == 2) {
        string order = (orderChoice == 1) ? "ASC" : "DESC";

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< SORT BY ATTRIBUTES >>>            \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. OfficerID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Name                                 \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Age                                  \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Phone                                \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. Username                             \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;34m\033[1;37mChoose attribute: \033[1;34m\n";
       
        cout << endl;



        int attrChoice;
        cin >> attrChoice;
        system("cls");

        switch (attrChoice) {
        case 1: query += " ORDER BY OfficerID " + order; break;
        case 2: query += " ORDER BY Name " + order; break;
        case 3: query += " ORDER BY Age " + order; break;
        case 4: query += " ORDER BY Phone " + order; break;
        case 5: query += " ORDER BY Username " + order; break;
        default:
            cout << "\033[1;91mInvalid attribute choice.\033[0m\n";
            return;
        }
    }
    else {
        cout << "\033[1;91mInvalid order choice.\033[0m\n";
        return;
    }

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo officers found.\033[0m\n";
    }
    else {
        // Get column widths
        vector<size_t> columnWidths(5, 0);
        vector<string> headers = { "OfficerID", "Name", "Age", "Phone", "Username" };
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0); // Reset result pointer to the start

        // Calculate total table width
        size_t totalWidth = 1; // Starting with the leftmost border
        for (size_t width : columnWidths) {
            totalWidth += width + 3; // Column width + spaces for "| " and " "
        }

        string separator(totalWidth, '-');

        // Print header row
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m"; // White text on black background
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows with alternating colors
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // White text on blue background
            }
            else {
                cout << "\033[1;97;40m"; // White text on black background
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void ViewPenaltyPayments(MYSQL* conn) {
    system("cls");
    string baseQuery = "SELECT PaymentID, PenaltyID, OwnerID, Amount, DatePaid, PaymentMethod FROM penaltypayment";
    string query = baseQuery;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m            <<< VIEW PENALTY PAYMENTS ORDER >>>      \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Ascending                            \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Descending                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << endl;

    cout << "\033[1;93mChoose order: \033[0m";
    int orderChoice;
    cin >> orderChoice;
    cout << endl;
    system("cls");

    if (orderChoice == 1 || orderChoice == 2) {
        string order = (orderChoice == 1) ? "ASC" : "DESC";

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m             <<< SORT BY ATTRIBUTES >>>            \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. PaymentID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. PenaltyID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. OwnerID                              \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Amount                               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. DatePaid                             \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. PaymentMethod                        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;34m\033[1;37mChoose attribute: \033[1;34m";

        int attrChoice;
        cin >> attrChoice;
        system("cls");

        switch (attrChoice) {
        case 1: query += " ORDER BY PaymentID " + order; break;
        case 2: query += " ORDER BY PenaltyID " + order; break;
        case 3: query += " ORDER BY OwnerID " + order; break;
        case 4: query += " ORDER BY Amount " + order; break;
        case 5: query += " ORDER BY DatePaid " + order; break;
        case 6: query += " ORDER BY PaymentMethod " + order; break;
        default:
            cout << "\033[1;91mInvalid attribute choice.\033[0m\n";
            return;
        }
    }
    else {
        cout << "\033[1;91mInvalid order choice.\033[0m\n";
        return;
    }

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo penalty payments found.\033[0m\n";
    }
    else {
        // Get column widths
        vector<size_t> columnWidths(6, 0);
        vector<string> headers = { "PaymentID", "PenaltyID", "OwnerID", "Amount", "DatePaid", "PaymentMethod" };
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0); // Reset result pointer to the start

        // Calculate total table width
        size_t totalWidth = 1; // Starting with the leftmost border
        for (size_t width : columnWidths) {
            totalWidth += width + 3; // Column width + spaces for "| " and " "
        }

        string separator(totalWidth, '-');

        // Print header row
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m"; // White text on black background
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows with alternating colors
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // White text on blue background
            }
            else {
                cout << "\033[1;97;40m"; // White text on black background
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void ViewRoadTaxRenewals(MYSQL* conn) {
    system("cls");
    string baseQuery = "SELECT ID, VehicleID, AmountPaid, PaidDate, PaymentMethod FROM roadtaxrenewal";
    string query = baseQuery;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m           <<< VIEW ROAD TAX RENEWALS >>>          \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Ascending                            \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Descending                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << endl;

    cout << "\033[1;93mChoose order: \033[0m";
    int orderChoice;
    cin >> orderChoice;
    cout << endl;
    cout << endl;
    system("cls");

    if (orderChoice == 1 || orderChoice == 2) {
        string order = (orderChoice == 1) ? "ASC" : "DESC";

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< SORT BY ATTRIBUTES >>>            \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. ID                                   \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. VehicleID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. AmountPaid                           \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. PaidDate                             \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. PaymentMethod                        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;34m\033[1;37mChoose attribute: \033[1;34m";

        cout << endl;

        int attrChoice;
        cin >> attrChoice;
        system("cls");

        switch (attrChoice) {
        case 1: query += " ORDER BY ID " + order; break;
        case 2: query += " ORDER BY VehicleID " + order; break;
        case 3: query += " ORDER BY AmountPaid " + order; break;
        case 4: query += " ORDER BY PaidDate " + order; break;
        case 5: query += " ORDER BY PaymentMethod " + order; break;
        default:
            cout << "\033[1;91mInvalid attribute choice.\033[0m\n";
            return;
        }
    }
    else {
        cout << "\033[1;91mInvalid order choice.\033[0m\n";
        return;
    }

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo road tax renewals found.\033[0m\n";
    }
    else {
        // Get column widths
        vector<size_t> columnWidths(5, 0);
        vector<string> headers = { "ID", "VehicleID", "AmountPaid", "PaidDate", "PaymentMethod" };
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0); // Reset result pointer to the start

        // Calculate total table width
        size_t totalWidth = 1; // Starting with the leftmost border
        for (size_t width : columnWidths) {
            totalWidth += width + 3; // Column width + spaces for "| " and " "
        }

        string separator(totalWidth, '-');

        // Print header row
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m"; // White text on black background
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows with alternating colors
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // White text on blue background
            }
            else {
                cout << "\033[1;97;40m"; // White text on black background
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void ViewRoadTaxRates(MYSQL* conn) {
    system("cls");
    string baseQuery = "SELECT id, region, vehicle_type, ownership_type, min_capacity, "
        "IFNULL(max_capacity, 'Unlimited') AS max_capacity, base_tax, tax_rate FROM road_tax_rates";
    string query = baseQuery;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m             <<< VIEW ROAD TAX RATES >>>            \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    // Ask for the sort order
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Ascending                            \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Descending                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << endl;

    cout << "\033[1;93mChoose order: \033[0m";
    int orderChoice;
    cin >> orderChoice;
    cout << endl;
    system("cls");

    string order;
    if (orderChoice == 1 || orderChoice == 2) {
        order = (orderChoice == 1) ? "ASC" : "DESC";

        // Ask for the attribute to sort by
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m               <<< SORT BY ATTRIBUTES >>>           \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. ID                                   \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Region                               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Vehicle Type                         \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Ownership Type                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. Min Capacity                         \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. Max Capacity                         \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m7. Base Tax (RM)                        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m8. Tax Rate                             \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;

        cout << "\033[1;34m\033[1;37mChoose attribute: \033[1;34m\n";
        int attrChoice;
        cin >> attrChoice;
        system("cls");

        switch (attrChoice) {
        case 1: query += " ORDER BY id " + order; break;
        case 2: query += " ORDER BY region " + order; break;
        case 3: query += " ORDER BY vehicle_type " + order; break;
        case 4: query += " ORDER BY ownership_type " + order; break;
        case 5: query += " ORDER BY min_capacity " + order; break;
        case 6: query += " ORDER BY max_capacity " + order; break;
        case 7: query += " ORDER BY base_tax " + order; break;
        case 8: query += " ORDER BY tax_rate " + order; break;
        default:
            cout << "\033[1;91mInvalid attribute choice.\033[0m\n";
            return;
        }
    }
    else {
        cout << "\033[1;91mInvalid order choice.\033[0m\n";
        return;
    }

    // Execute the query
    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo road tax rates found.\033[0m\n";
    }
    else {
        // Get column widths
        vector<size_t> columnWidths(8, 0);
        vector<string> headers = { "ID", "Region", "Vehicle Type", "Ownership Type", "Min Capacity",
                                   "Max Capacity", "Base Tax (RM)", "Tax Rate" };
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0); // Reset result pointer to the start

        // Calculate total table width
        size_t totalWidth = 1; // Starting with the leftmost border
        for (size_t width : columnWidths) {
            totalWidth += width + 3; // Column width + spaces for "| " and " "
        }

        string separator(totalWidth, '-');

        // Print header row
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m"; // White text on black background
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows with alternating colors
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // White text on blue background
            }
            else {
                cout << "\033[1;97;40m"; // White text on black background
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void UpdateOfficerDetails(int OfficerID) {
    system("cls");

    // Display the header with styled design
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m           <<< UPDATE OFFICER DETAILS >>>           \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    string name, phone, birthdate, oldPassword, newPassword, confirmPassword;
    int age = -1;

    // Input new details
    cout << "\033[1;34m|  \033[1;37mEnter new name (leave blank to keep unchanged or press q to quit): \033[0m";
    cin.ignore(); // Clear input buffer
    getline(cin, name);
    if (name == "q" || name == "Q") {
        cout << "\n\033[1;94mExiting the update process..."; // Set text color to blue
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Exit the function
    }
    
    cout << endl;

    cout << "\033[1;34m| \033[1;37mEnter new phone number (leave blank to keep unchanged): \033[0m";
    getline(cin, phone);
    cout << endl;

    cout << "\033[1;34m| \033[1;37mEnter year of birth (leave blank to keep unchanged): \033[0m";
    getline(cin, birthdate);
    cout << endl;

    // Calculate age if the year of birth is provided
    if (!birthdate.empty()) {
        // Validate the year of birth
        if (!all_of(birthdate.begin(), birthdate.end(), ::isdigit)) {
            cout << "\033[1;91m| Invalid year of birth. Please enter a valid year.\033[0m\n";
            system("pause");
            return UpdateOfficerDetails(OfficerID);
        }

        int yearOfBirth = stoi(birthdate);

        // Get the current year
        time_t t = time(0);
        tm now;
        localtime_s(&now, &t);
        int currentYear = now.tm_year + 1900;

        if (yearOfBirth < 1900 || yearOfBirth > currentYear) {
            cout << "\033[1;91m| Invalid year of birth. Please enter a year between 1900 and " << currentYear << ".\033[0m\n";
            system("pause");
            return UpdateOfficerDetails(OfficerID);
        }

        // Calculate age
        age = currentYear - yearOfBirth;
    }

    // Build update query for non-password fields
    string query = "UPDATE Officer SET ";
    bool first = true;

    if (!name.empty()) {
        query += "Name = '" + name + "'";
        first = false;
    }
    if (!phone.empty()) {
        if (!first) query += ", ";
        query += "Phone = '" + phone + "'";
        first = false;
    }
    if (age != -1) {
        if (!first) query += ", ";
        query += "Age = " + to_string(age);
    }

    query += " WHERE OfficerID = " + to_string(OfficerID);

    if (mysql_query(conn, query.c_str()) == 0) {
        cout << "\033[1;92m| Officer details updated successfully.\033[0m\n";
    }
    else {
        cout << "\033[1;91m| Error updating officer details: \033[0m" << mysql_error(conn) << endl;
        system("pause");
        return;
    }
    cout << endl;
    // Ask if the user wants to change the password
    char changePasswordChoice;
    cout << "\033[1;34m| \033[1;37mDo you want to change your password? (Y/N): \033[0m";
    cin >> changePasswordChoice;

    if (changePasswordChoice == 'Y' || changePasswordChoice == 'y') {
        cin.ignore(); // Clear input buffer
        cout << endl;
        // Verify old password
        cout << "\033[1;34m| \033[1;37mEnter old password: \033[0m";
        getline(cin, oldPassword);

        string verifyQuery = "SELECT OfficerID FROM Officer WHERE OfficerID = " + to_string(OfficerID) + " AND Password = '" + oldPassword + "'";
        if (mysql_query(conn, verifyQuery.c_str()) != 0) {
            cout << "\033[1;91m| Error verifying password: \033[0m" << mysql_error(conn) << endl;
            system("pause");
            return;
        }

        MYSQL_RES* res = mysql_store_result(conn);
        if (res && mysql_num_rows(res) == 0) {
            cout << "\033[1;91m| Incorrect old password. Cannot proceed with password change.\033[0m\n";
            mysql_free_result(res);
            system("pause");
            return;
        }
        mysql_free_result(res);
        cout << endl;
        // Input and confirm new password
        cout << "\033[1;34m| \033[1;37mEnter new password: \033[0m";
        getline(cin, newPassword);
        cout << endl;
        cout << "\033[1;34m| \033[1;37mRe-enter new password: \033[0m";
        getline(cin, confirmPassword);
        cout << endl;
        if (newPassword != confirmPassword) {
            cout << "\033[1;91m| Passwords do not match. Please try again.\033[0m\n";
            system("pause");
            return UpdateOfficerDetails(OfficerID);
        }

        // Update password in database
        string passwordQuery = "UPDATE Officer SET Password = '" + newPassword + "' WHERE OfficerID = " + to_string(OfficerID);
        if (mysql_query(conn, passwordQuery.c_str()) == 0) {
            cout << "\033[1;92m| Password updated successfully.\033[0m\n";
        }
        else {
            cout << "\033[1;91m| Error updating password: \033[0m" << mysql_error(conn) << endl;
        }
    }

   
    system("pause");
    officermenu(); // Return to the officer menu
}

void ViewRoadTaxRatesForUpdate(MYSQL* conn) {
    system("cls");
    string query = "SELECT id, region, vehicle_type, ownership_type, min_capacity, "
        "IFNULL(max_capacity, 'Unlimited') AS max_capacity, base_tax, tax_rate FROM road_tax_rates";

    // Execute the query
    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo road tax rates found.\033[0m\n";
    }
    else {
        // Get column widths
        vector<size_t> columnWidths(8, 0);
        vector<string> headers = { "ID", "Region", "Vehicle Type", "Ownership Type", "Min Capacity",
                                   "Max Capacity", "Base Tax (RM)", "Tax Rate" };
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0); // Reset result pointer to the start

        // Calculate total table width
        size_t totalWidth = 1; // Starting with the leftmost border
        for (size_t width : columnWidths) {
            totalWidth += width + 3; // Column width + spaces for "| " and " "
        }

        string separator(totalWidth, '-');

        // Print header row
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m"; // White text on black background
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows with alternating colors
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // White text on blue background
            }
            else {
                cout << "\033[1;97;40m"; // White text on black background
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
}

void ViewVehicle(MYSQL* conn) {
    system("cls");
    string baseQuery = "SELECT VehicleID, Registration_Number, Brand, Model, Color, EngineCapacity, RoadTax, OwnerID, VehicleType, OwnershipType, Region, Manufacturing_Year, RoadTax_Expiry_Date FROM vehicle";
    string query = baseQuery;

    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m               <<< VIEW VEHICLE DETAILS >>>         \033[1;34m||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. Ascending                            \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. Descending                           \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << endl;

    cout << "\033[1;93mChoose order: \033[0m";
    int orderChoice;
    cin >> orderChoice;
    cout << endl;
    system("cls");

    if (orderChoice == 1 || orderChoice == 2) {
        string order = (orderChoice == 1) ? "ASC" : "DESC";

        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< SORT BY ATTRIBUTES >>>            \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. VehicleID                            \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Registration_Number                  \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Brand                                \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Model                                \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. Color                                \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. EngineCapacity                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m7. RoadTax                              \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m8. Manufacturing_Year                   \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m9. RoadTax_Expiry_Date                  \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << endl;
        cout << "\033[1;34m\033[1;37mChoose attribute: \033[1;34m";

        int attrChoice;
        cin >> attrChoice;
        system("cls");

        switch (attrChoice) {
        case 1: query += " ORDER BY VehicleID " + order; break;
        case 2: query += " ORDER BY Registration_Number " + order; break;
        case 3: query += " ORDER BY Brand " + order; break;
        case 4: query += " ORDER BY Model " + order; break;
        case 5: query += " ORDER BY Color " + order; break;
        case 6: query += " ORDER BY EngineCapacity " + order; break;
        case 7: query += " ORDER BY RoadTax " + order; break;
        case 8: query += " ORDER BY Manufacturing_Year " + order; break;
        case 9: query += " ORDER BY RoadTax_Expiry_Date " + order; break;
        default:
            cout << "\033[1;91mInvalid attribute choice.\033[0m\n";
            return;
        }
    }
    else {
        cout << "\033[1;91mInvalid order choice.\033[0m\n";
        return;
    }

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo vehicle details found.\033[0m\n";
    }
    else {
        vector<string> headers = { "VehicleID", "Registration_Number", "Brand", "Model", "Color", "EngineCapacity", "RoadTax", "OwnerID", "VehicleType", "OwnershipType", "Region", "Manufacturing_Year", "RoadTax_Expiry_Date" };
        vector<size_t> columnWidths(headers.size(), 0);

        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        mysql_data_seek(res, 0);
        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        string separator(totalWidth, '-');
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m";
            }
            else {
                cout << "\033[1;97;40m";
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void UpdateRoadTaxRates(MYSQL* conn) {
    ViewRoadTaxRatesForUpdate(conn);

    string rateIDInput;
    double newBaseTax, newTaxRate;

    // Input Rate ID
    cout << "\033[1;93mEnter the Rate ID you want to update (or 'q' to quit): \033[0m";
    cin.ignore(); // Clear any lingering input
    getline(cin, rateIDInput);

    // Check if the user wants to quit
    if (rateIDInput == "q" || rateIDInput == "Q") {
        cout << "\n\033[1;94mExiting the road tax rate update process";
        for (int i = 0; i < 3; ++i) {
            cout << "."; // Print dot
            cout.flush(); // Ensure each dot appears immediately
            this_thread::sleep_for(chrono::milliseconds(500)); // Delay for 0.5 seconds
        }
        cout << "\033[0m\n"; // Reset text color
        system("cls");
        return; // Exit the function
    }

    // Convert Rate ID to integer and validate
    int rateID;
    try {
        rateID = stoi(rateIDInput);
        if (rateID <= 0) {
            throw invalid_argument("Invalid Rate ID");
        }
    }
    catch (...) {
        cout << "\033[1;91mInvalid input. Please enter a valid Rate ID.\033[0m\n";
        return;
    }

    // Query to check if the Rate ID exists
    string checkQuery = "SELECT * FROM road_tax_rates WHERE id = " + to_string(rateID);
    if (mysql_query(conn, checkQuery.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res && mysql_num_rows(res) > 0) {
        // Input new base tax
        cout << "Enter the new base tax for this ID: ";
        while (!(cin >> newBaseTax) || newBaseTax < 0) {
            cout << "\033[1;91mInvalid input. Please enter a non-negative number for the base tax.\033[0m\n";
            cin.clear();
            cin.ignore(10000, '\n'); // Clear the input buffer
        }

        // Input new tax rate
        cout << "Enter the new tax rate (%) for this ID: ";
        while (!(cin >> newTaxRate) || newTaxRate < 0) {
            cout << "\033[1;91mInvalid input. Please enter a non-negative number for the tax rate.\033[0m\n";
            cin.clear();
            cin.ignore(10000, '\n'); // Clear the input buffer
        }

        // Update query
        string updateQuery = "UPDATE road_tax_rates SET base_tax = " + to_string(newBaseTax) +
            ", tax_rate = " + to_string(newTaxRate) + " WHERE id = " + to_string(rateID);
        if (mysql_query(conn, updateQuery.c_str())) {
            cout << "\033[1;91mUpdate failed: " << mysql_error(conn) << "\033[0m\n";
        }
        else {
            cout << "\033[1;92mRate ID " << rateID << " has been updated to base tax RM "
                << newBaseTax << " and tax rate " << newTaxRate << "%.\033[0m\n";
        }
    }
    else {
        cout << "\033[1;91mRate ID not found in the database.\033[0m\n";
    }
    mysql_free_result(res);
    system("pause");
    system("cls");
}

//Graph for officer report

void GenerateGraphHTML(const vector<string>& labels, const vector<double>& values, const string& title) {
    try {
        ofstream htmlFile("graph_report.html");
        if (!htmlFile) {
            throw runtime_error("Failed to create HTML file.");
        }

        htmlFile << "<!DOCTYPE html>\n<html>\n<head>\n<title>Graph Report</title>\n";
        htmlFile << "<script src='https://cdn.plot.ly/plotly-latest.min.js'></script>\n</head>\n<body>\n";
        htmlFile << "<div id='graph'></div>\n";

        htmlFile << "<script>\n";
        htmlFile << "var data = [{\n";
        htmlFile << "  x: [";
        for (size_t i = 0; i < labels.size(); ++i) {
            htmlFile << '"' << labels[i] << '"';
            if (i != labels.size() - 1) htmlFile << ", ";
        }
        htmlFile << "],\n";
        htmlFile << "  y: [";
        for (size_t i = 0; i < values.size(); ++i) {
            htmlFile << values[i];
            if (i != values.size() - 1) htmlFile << ", ";
        }
        htmlFile << "],\n";
        htmlFile << "  type: 'scatter',\n";
        htmlFile << "  mode: 'lines+markers'\n";
        htmlFile << "}];\n";

        htmlFile << "var layout = {\n";
        htmlFile << "  title: '" << title << "',\n";
        htmlFile << "  xaxis: { title: 'Date' },\n";
        htmlFile << "  yaxis: { title: 'Revenue (RM)' }\n";
        htmlFile << "};\n";

        htmlFile << "Plotly.newPlot('graph', data, layout);\n";
        htmlFile << "</script>\n";
        htmlFile << "</body>\n</html>\n";

        htmlFile.close();
        cout << "Graph report generated successfully as 'graph_report.html'.\n";

#ifdef _WIN32
        system("start graph_report.html");  // For Windows
#else
        system("xdg-open graph_report.html");  // For Linux/macOS
#endif

    }
    catch (const exception& e) {
        cerr << "Error generating graph report: " << e.what() << endl;
    }
}

void FetchAndVisualizeData(MYSQL* conn) {
    system("cls");
    if (!conn) {
        cerr << "Database connection failed." << endl;
        return;
    }

    int graphChoice;
    while (true) {
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m               <<< GENERATE GRAPH >>>               \033[1;34m||\n";
        cout << "||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Revenue from Road Tax Renewal        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Revenue from Penalty Payments        \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Return to Officer Menu               \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;93m Choose a number from (1-3): \033[0m ";

        if (cin >> graphChoice) {
            switch (graphChoice) {
            case 1:
                SelectTimeRangeForGraph(conn, "Road Tax Renewal", "RoadtaxRenewal", "PaidDate", "AmountPaid");
                break;
            case 2:
                SelectTimeRangeForGraph(conn, "Penalty Payments", "penaltypayment", "DatePaid", "Amount");
                break;
            case 3:
                cout << "\033[1;93m Returning to Officer Menu... \033[0m\n";
                return;
            default:
                cout << "\033[1;91mInvalid choice! Please try again.\033[0m\n";
                break;
            }
        }
        else {
            cout << "\033[1;91mInvalid input! Please enter a number.\033[0m\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }

        system("pause");
        system("cls");
    }
}

void SelectTimeRangeForGraph(MYSQL* conn, const string& revenueType, const string& tableName, const string& dateColumn, const string& amountColumn) {
    system("cls");
    int timeRangeChoice;
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m         <<< SELECT TIME GROUPING >>>               \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m1. By Day                               \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m2. By Month                             \033[1;34m|    ||\n";
    cout << "\033[1;34m||    |  \033[1;37m3. By Year                              \033[1;34m|    ||\n";
    cout << "\033[1;34m||    +------------------------------------------+    ||\n";
    cout << "\033[1;34m||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "\033[1;93m Choose a number from (1-3): \033[0m ";

    if (cin >> timeRangeChoice) {
        string groupByClause;
        string titleSuffix;

        switch (timeRangeChoice) {
        case 1:
            groupByClause = "DATE(" + dateColumn + ")";
            titleSuffix = "Daily";
            break;
        case 2:
            groupByClause = "DATE_FORMAT(" + dateColumn + ", '%Y-%m')";
            titleSuffix = "Monthly";
            break;
        case 3:
            groupByClause = "YEAR(" + dateColumn + ")";
            titleSuffix = "Yearly";
            break;
        default:
            cout << "\033[1;91mInvalid choice! Returning to menu.\033[0m\n";
            return;
        }

        string query = "SELECT " + groupByClause + " AS TimePeriod, SUM(" + amountColumn + ") FROM " + tableName + " GROUP BY TimePeriod";
        MYSQL_RES* res;
        MYSQL_ROW row;
        vector<string> labels;
        vector<double> values;

        if (mysql_query(conn, query.c_str())) {
            cerr << "Query execution failed: " << mysql_error(conn) << endl;
            return;
        }

        res = mysql_store_result(conn);
        if (!res) {
            cerr << "Failed to fetch query results: " << mysql_error(conn) << endl;
            return;
        }

        while ((row = mysql_fetch_row(res))) {
            labels.push_back(row[0]);
            values.push_back(stod(row[1]));
        }

        mysql_free_result(res);

        GenerateGraphHTML(labels, values, revenueType + " Revenue (" + titleSuffix + ")");
    }
    else {
        cout << "\033[1;91mInvalid input! Please enter a number.\033[0m\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }
}

//searcing data for officer use

// Function to search penalties
void SearchPenalties(MYSQL* conn) {
    system("cls");
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m             <<< SEARCH PENALTIES >>>               \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    cout << "\033[1;34mEnter search criteria:\033[0m\n";
    cout << "1. PenaltyID\n";
    cout << "2. VehicleID\n";
    cout << "3. OfficerID\n";
    cout << "4. Penalty Reason\n";
    cout << "5. Penalty Amount\n";
    cout << "6. Date Issued\n";
    cout << "7. Status\n";
    cout << "Choose an attribute to search by: ";
    int choice;
    cin >> choice;
    cin.ignore(); // Ignore newline

    string searchColumn;
    switch (choice) {
    case 1: searchColumn = "PenaltyID"; break;
    case 2: searchColumn = "VehicleID"; break;
    case 3: searchColumn = "OfficerID"; break;
    case 4: searchColumn = "Penalty_Reason"; break;
    case 5: searchColumn = "Penalty_Amount"; break;
    case 6: searchColumn = "Date_Issued"; break;
    case 7: searchColumn = "Status"; break;
    default:
        cout << "\033[1;91mInvalid choice. Returning to the menu.\033[0m\n";
        system("pause");
        return;
    }

    cout << "Enter the value to search for: ";
    string searchValue;
    getline(cin, searchValue);

    string query = "SELECT PenaltyID, VehicleID, OfficerID, Penalty_Reason, Penalty_Amount, Date_Issued, Status FROM penalty WHERE " + searchColumn + " LIKE '%" + searchValue + "%'";

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo penalty details found.\033[0m\n";
    }
    else {
        vector<string> headers = { "PenaltyID", "VehicleID", "OfficerID", "Penalty_Reason", "Penalty_Amount", "Date_Issued", "Status" };
        vector<size_t> columnWidths(headers.size(), 0);

        // Adjust column widths based on headers
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        // Reset cursor to the first row
        mysql_data_seek(res, 0);

        // Calculate total table width
        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        // Print header and separator
        string separator(totalWidth, '-');
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // Alternate row color
            }
            else {
                cout << "\033[1;97;40m";
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }

        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

// Function to search officers
void SearchOfficers(MYSQL* conn) {
    system("cls");
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m             <<< SEARCH OFFICERS >>>                \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    cout << "\033[1;34mEnter search criteria:\033[0m\n";
    cout << "1. OfficerID\n";
    cout << "2. Name\n";
    cout << "3. Age\n";
    cout << "4. Phone\n";
    cout << "5. Username\n";
    cout << "Choose an attribute to search by: ";
    int choice;
    cin >> choice;
    cin.ignore();

    string searchColumn;
    switch (choice) {
    case 1: searchColumn = "OfficerID"; break;
    case 2: searchColumn = "Name"; break;
    case 3: searchColumn = "Age"; break;
    case 4: searchColumn = "Phone"; break;
    case 5: searchColumn = "Username"; break;
    default:
        cout << "\033[1;91mInvalid choice. Returning to the menu.\033[0m\n";
        system("pause");
        return;
    }

    cout << "Enter the value to search for: ";
    string searchValue;
    getline(cin, searchValue);

    string query = "SELECT OfficerID, Name, Age, Phone, Username FROM officer WHERE " + searchColumn + " LIKE '%" + searchValue + "%'";

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo officer details found.\033[0m\n";
    }
    else {
        vector<string> headers = { "OfficerID", "Name", "Age", "Phone", "Username" };
        vector<size_t> columnWidths(headers.size(), 0);

        // Adjust column widths based on headers
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        // Reset cursor to the first row
        mysql_data_seek(res, 0);

        // Calculate total table width
        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        // Print header and separator
        string separator(totalWidth, '-');
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // Alternate row color
            }
            else {
                cout << "\033[1;97;40m";
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }

        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

// Function to search penalty payments
void SearchPenaltyPayments(MYSQL* conn) {
    system("cls");
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m        <<< SEARCH PENALTY PAYMENTS >>>             \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    cout << "\033[1;34mEnter search criteria:\033[0m\n";
    cout << "1. PaymentID\n";
    cout << "2. PenaltyID\n";
    cout << "3. OwnerID\n";
    cout << "4. Amount\n";
    cout << "5. Date Paid\n";
    cout << "6. Payment Method\n";
    cout << "Choose an attribute to search by: ";
    int choice;
    cin >> choice;
    cin.ignore();

    string searchColumn;
    switch (choice) {
    case 1: searchColumn = "PaymentID"; break;
    case 2: searchColumn = "PenaltyID"; break;
    case 3: searchColumn = "OwnerID"; break;
    case 4: searchColumn = "Amount"; break;
    case 5: searchColumn = "DatePaid"; break;
    case 6: searchColumn = "PaymentMethod"; break;
    default:
        cout << "\033[1;91mInvalid choice. Returning to the menu.\033[0m\n";
        system("pause");
        return;
    }

    cout << "Enter the value to search for: ";
    string searchValue;
    getline(cin, searchValue);

    string query = "SELECT PaymentID, PenaltyID, OwnerID, Amount, DatePaid, PaymentMethod FROM penaltypayment WHERE " + searchColumn + " LIKE '%" + searchValue + "%'";

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo penalty payment details found.\033[0m\n";
    }
    else {
        vector<string> headers = { "PaymentID", "PenaltyID", "OwnerID", "Amount", "DatePaid", "PaymentMethod" };
        vector<size_t> columnWidths(headers.size(), 0);

        // Adjust column widths based on headers
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        // Reset cursor to the first row
        mysql_data_seek(res, 0);

        // Calculate total table width
        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        // Print header and separator
        string separator(totalWidth, '-');
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // Alternate row color
            }
            else {
                cout << "\033[1;97;40m";
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }

        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

// Function to search road tax renewals
void SearchRoadTaxRenewals(MYSQL* conn) {
    system("cls");
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m       <<< SEARCH ROAD TAX RENEWALS >>>             \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    cout << "\033[1;34mEnter search criteria:\033[0m\n";
    cout << "1. ID\n";
    cout << "2. VehicleID\n";
    cout << "3. Amount Paid\n";
    cout << "4. Paid Date\n";
    cout << "5. Payment Method\n";
    cout << "Choose an attribute to search by: ";
    int choice;
    cin >> choice;
    cin.ignore();

    string searchColumn;
    switch (choice) {
    case 1: searchColumn = "ID"; break;
    case 2: searchColumn = "VehicleID"; break;
    case 3: searchColumn = "AmountPaid"; break;
    case 4: searchColumn = "PaidDate"; break;
    case 5: searchColumn = "PaymentMethod"; break;
    default:
        cout << "\033[1;91mInvalid choice. Returning to the menu.\033[0m\n";
        system("pause");
        return;
    }

    cout << "Enter the value to search for: ";
    string searchValue;
    getline(cin, searchValue);

    // Adjust query based on column type
    string condition = (choice == 3 || choice == 4 || choice == 1) // Numeric or exact match fields
        ? " = '" + searchValue + "'"
        : " LIKE '%" + searchValue + "%'";

    string query = "SELECT * FROM roadtaxrenewal WHERE " + searchColumn + condition;

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo road tax renewal records found.\033[0m\n";
    }
    else {
        vector<string> headers = { "ID", "VehicleID", "AmountPaid", "PaidDate", "PaymentMethod" };
        vector<size_t> columnWidths(headers.size(), 0);

        // Adjust column widths based on headers
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        // Reset cursor to the first row
        mysql_data_seek(res, 0);

        // Calculate total table width
        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        // Print header and separator
        string separator(totalWidth, '-');
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // Alternate row color
            }
            else {
                cout << "\033[1;97;40m";
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }

        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}

void SearchDataMenu(MYSQL* conn) {
    while (true) {
        system("cls");
        cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "||                                                    ||\n";
        cout << "\033[1;34m||\033[1;37m              <<< SEARCH DATA MENU >>>              \033[1;34m||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m1. Search Penalties                     \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m2. Search Officers                      \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m3. Search Penalty Payments              \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m4. Search Road Tax Renewals             \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m5. Search Vehicle                       \033[1;34m|    ||\n";
        cout << "\033[1;34m||    |  \033[1;37m6. Exit to Main Menu                    \033[1;34m|    ||\n";
        cout << "\033[1;34m||    +------------------------------------------+    ||\n";
        cout << "\033[1;34m||                                                    ||\n";
        cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
        cout << "\033[1;93mChoose an option (1-5): \033[0m";

        int choice;
        cin >> choice;
        cin.ignore(); // Clear input buffer

        switch (choice) {
        case 1: SearchPenalties(conn); break;
        case 2: SearchOfficers(conn); break;
        case 3: SearchPenaltyPayments(conn); break;
        case 4: SearchRoadTaxRenewals(conn); break;
        case 5: SearchVehicle(conn); break;
        case 6: // Return to main menu
            cout << "\033[1;94mReturning to the main menu\033[0m";
            for (int i = 0; i < 3; ++i) {
                cout << "."; // Print dot
                cout.flush(); // Ensure each dot appears immediately
                this_thread::sleep_for(chrono::milliseconds(1000)); // Delay for 1.5 seconds
            }
            cout << "\033[0m" << endl; // Reset text color
            officeraction(OfficerID);
            break;  // Exit the function to return to the main menu; // Exit the menu
        default:
            cout << "\033[1;91mInvalid choice. Please try again.\033[0m\n";
            system("pause");
        }
    }
}

void SearchVehicle(MYSQL* conn) {
    system("cls");
    cout << "\033[1;34m``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";
    cout << "||                                                    ||\n";
    cout << "\033[1;34m||\033[1;37m             <<< SEARCH VEHICLE >>>               \033[1;34m||\n";
    cout << "||                                                    ||\n";
    cout << "``~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~``\n";

    cout << "\033[1;34mEnter search criteria:\033[0m\n";
    cout << "1. VehicleID\n";
    cout << "2. Registration_Number\n";
    cout << "3. Brand\n";
    cout << "4. Model\n";
    cout << "5. Color\n";
    cout << "6. EngineCapacity\n";
    cout << "7. RoadTax\n";
    cout << "8. Manufacturing_Year\n";
    cout << "9. RoadTax_Expiry_Date\n";
    cout << "Choose an attribute to search by: ";
    int choice;
    cin >> choice;
    cin.ignore();

    string searchColumn;
    switch (choice) {
    case 1: searchColumn = "VehicleID"; break;
    case 2: searchColumn = "Registration_Number"; break;
    case 3: searchColumn = "Brand"; break;
    case 4: searchColumn = "Model"; break;
    case 5: searchColumn = "Color"; break;
    case 6: searchColumn = "EngineCapacity"; break;
    case 7: searchColumn = "RoadTax"; break;
    case 8: searchColumn = "Manufacturing_Year"; break;
    case 9: searchColumn = "RoadTax_Expiry_Date"; break;
    default:
        cout << "\033[1;91mInvalid choice. Returning to the menu.\033[0m\n";
        system("pause");
        return;
    }

    cout << "Enter the value to search for: ";
    string searchValue;
    getline(cin, searchValue);

    // Query to search based on the selected attribute
    string query = "SELECT VehicleID, Registration_Number, Brand, Model, Color, EngineCapacity, RoadTax, OwnerID, VehicleType, OwnershipType, Region, Manufacturing_Year, RoadTax_Expiry_Date FROM vehicle WHERE " + searchColumn + " LIKE '%" + searchValue + "%'";

    if (mysql_query(conn, query.c_str())) {
        cout << "\033[1;91mQuery failed: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (!res) {
        cout << "\033[1;91mFailed to retrieve results: " << mysql_error(conn) << "\033[0m\n";
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\033[1;91mNo vehicle details found.\033[0m\n";
    }
    else {
        vector<string> headers = { "VehicleID", "Registration_Number", "Brand", "Model", "Color", "EngineCapacity", "RoadTax", "OwnerID", "VehicleType", "OwnershipType", "Region", "Manufacturing_Year", "RoadTax_Expiry_Date" };
        vector<size_t> columnWidths(headers.size(), 0);

        // Adjust column widths based on headers
        for (size_t i = 0; i < headers.size(); ++i) {
            columnWidths[i] = headers[i].length();
        }

        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                if (row[i]) {
                    columnWidths[i] = max(columnWidths[i], strlen(row[i]));
                }
            }
        }

        // Reset cursor to the first row
        mysql_data_seek(res, 0);

        // Calculate total table width
        size_t totalWidth = 1;
        for (size_t width : columnWidths) {
            totalWidth += width + 3;
        }

        // Print header and separator
        string separator(totalWidth, '-');
        cout << "\033[1;97;40m" << separator << "\033[0m\n";
        cout << "\033[1;97;40m";
        for (size_t i = 0; i < headers.size(); ++i) {
            cout << "| " << setw(columnWidths[i]) << left << headers[i] << " ";
        }
        cout << "|\033[0m\n";
        cout << "\033[1;97;40m" << separator << "\033[0m\n";

        // Print rows
        int rowCounter = 0;
        while ((row = mysql_fetch_row(res))) {
            if (rowCounter % 2 == 0) {
                cout << "\033[1;97;44m"; // Alternate row color
            }
            else {
                cout << "\033[1;97;40m";
            }
            for (size_t i = 0; i < columnWidths.size(); ++i) {
                cout << "| " << setw(columnWidths[i]) << left << (row[i] ? row[i] : "") << " ";
            }
            cout << "|\033[0m\n";
            rowCounter++;
        }

        cout << "\033[1;97;40m" << separator << "\033[0m\n";
    }

    mysql_free_result(res);
    system("pause");
}
