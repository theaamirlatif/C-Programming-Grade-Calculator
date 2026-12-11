// iomanip library decimal numbers ki formatting ke liye include hoti hai.
#include <iomanip>
// iostream library cout aur cin input/output ke liye include hoti hai.
#include <iostream>
// limits library input buffer clear karne ki stream limit ke liye include hoti hai.
#include <limits>
// string library text strings ke liye include hoti hai.
#include <string>
// Har student ke liye subjects ki fixed tadaad ko 5 rakhta hai.
const int SUBJECT_COUNT = 5;

// Login account ki username, password, name aur roll number ko store karta hai.
struct StudentAccount
{
    // Account ka username store karta hai.
    const char *username;
    // Account ka password store karta hai.
    const char *password;
    // Account ka display name store karta hai.
    const char *name;
    // Account ka roll number store karta hai.
    const char *rollNumber;
};

// Main file mein five student accounts ki list rakhta hai.
const StudentAccount STUDENT_ACCOUNTS[] =
{
    // Pehla student account.
    {"student011", "1234", "Ali", "101"},
    // Doosra student account.
    {"student012", "1234", "Ayesha", "102"},
    // Teesra student account.
    {"student013", "1234", "Usman", "103"},
    // Chautha student account.
    {"student014", "1234", "Sara", "104"},
    // Panchwa student account.
    {"student015", "1234", "Hamza", "105"}
};

// Account list mein total accounts ki tadaad ko rakhta hai.
const int STUDENT_ACCOUNT_COUNT =
    sizeof(STUDENT_ACCOUNTS) / sizeof(STUDENT_ACCOUNTS[0]);

// Five subjects ke names ko list mein store karta hai.
const char *SUBJECT_NAMES[SUBJECT_COUNT] =
{
    "English",
    "Mathematics",
    "Physics",
    "Chemistry",
    "Computer"
};

// Student ka tamam data ek saath rakhne ke liye structure banata hai.
struct Student
{
    // Student ka naam store karne ke liye string variable hai.
    std::string name;
    // Student ka roll number store karne ke liye string variable hai.
    std::string rollNumber;
    // Five subjects ke marks store karne ke liye one-dimensional array hai.
    int marks[SUBJECT_COUNT];
    // Five subjects ke marks ka total store karta hai.
    int total;
    // Percentage ko decimal form mein store karta hai.
    double percentage;
    // Final grade jaise A, B, C, D ya F store karta hai.
    char grade;
    // Student details enter hui hain ya nahi batata hai.
    bool detailsEntered;
    // Result calculate hua hai ya nahi batata hai.
    bool resultCalculated;
};

// Cin mein bacha hua galat ya extra input saaf karne wala function hai.
void clearInput()
{
    // Cin ki error state ko reset karta hai.
    std::cin.clear();
    // Cin buffer mein newline tak ka sara bacha hua input hata deta hai.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Username aur password check karke account index return karta hai.
int login()
{
    // User dwara enter kiya gaya username store karta hai.
    std::string username;
    // User dwara enter kiya gaya password store karta hai.
    std::string password;
    // Galat attempts ki ginti ko shuru mein zero rakhta hai.
    int attempts = 0;

    // Login ko maximum teen attempts tak repeat karta hai.
    while (attempts < 3)
    {
        // Username ke liye prompt dikhata hai.
        std::cout << "Username: ";
        // Username ko input se read karta hai.
        std::cin >> username;

        // Password ke liye prompt dikhata hai.
        std::cout << "Password: ";
        // Password ko input se read karta hai.
        std::cin >> password;

        // Student account list ke har account ko check karta hai.
        for (int index = 0; index < STUDENT_ACCOUNT_COUNT; index++)
        {
            // Username aur password list ke current account se match karta hai.
            if (username == STUDENT_ACCOUNTS[index].username &&
                password == STUDENT_ACCOUNTS[index].password)
            {
                // Successful login ka message student name ke saath dikhata hai.
                std::cout << "\nLogin successful. Welcome, "
                          << STUDENT_ACCOUNTS[index].name << "!\n";
                // Input buffer ko saaf karta hai.
                clearInput();
                // Login successful hone par account index return karta hai.
                return index;
            }
        }

        // Galat login par attempt counter ko ek se badhata hai.
        attempts++;
        // Galat login ka message aur baqi attempts dikhata hai.
        std::cout << "Wrong username or password. Attempts left: "
                  << (3 - attempts) << "\n";
    }

    // Teen galat attempts ke baad application band hone ka message dikhata hai.
    std::cout << "\nToo many wrong attempts. Application closed.\n";
    // Login fail hone par negative index return karta hai.
    return -1;
}

// Valid integer input lene aur range check karne wala function hai.
int readInteger(const std::string &prompt, int minimum, int maximum)
{
    // Input value ko shuru mein zero rakhta hai.
    int value = 0;

    // Sahi input milne tak loop repeat hota hai.
    while (true)
    {
        // Caller se mile prompt ko screen par dikhata hai.
        std::cout << prompt;

        // Integer input lene aur usay minimum-maximum range mein check karta hai.
        if (std::cin >> value && value >= minimum && value <= maximum)
        {
            // Sahi input ke baad buffer saaf karta hai.
            clearInput();
            // Valid integer value return karta hai.
            return value;
        }

        // Invalid input par range batane wala error message dikhata hai.
        std::cout << "Invalid input. Enter a number from " << minimum
                  << " to " << maximum << ".\n";
        // Invalid input ke baad buffer saaf karta hai.
        clearInput();
    }
}

// Logged-in account ki identity aur marks enter karne wala function hai.
void enterStudentDetails(Student &student, const StudentAccount &account)
{
    // Logged-in account ka naam structure mein set karta hai.
    student.name = account.name;
    // Logged-in account ka roll number structure mein set karta hai.
    student.rollNumber = account.rollNumber;
    // Student identity ko screen par dikhata hai.
    std::cout << "\nStudent: " << student.name << "\n";
    // Student roll number ko screen par dikhata hai.
    std::cout << "Roll number: " << student.rollNumber << "\n";

    // Five subjects ke marks ke liye loop chalata hai.
    for (int subject = 0; subject < SUBJECT_COUNT; subject++)
    {
        // Subject name ke saath marks prompt string banata hai.
        std::string prompt = SUBJECT_NAMES[subject];
        prompt += " marks (0-100): ";
        // Valid marks read karke marks array mein store karta hai.
        student.marks[subject] = readInteger(prompt, 0, 100);
    }

    // Details successfully enter hui hain, is liye true set karta hai.
    student.detailsEntered = true;
    // New details ke baad purana calculated result reset karta hai.
    student.resultCalculated = false;
    // Details save hone ka confirmation message dikhata hai.
    std::cout << "Student details saved.\n";
}

// Ek student ka total, percentage aur grade calculate karta hai.
void calculateResult(Student &student)
{
    // Total ko shuru mein zero set karta hai.
    student.total = 0;

    // Five subjects ke marks par loop chalata hai.
    for (int subject = 0; subject < SUBJECT_COUNT; subject++)
    {
        // Har subject ke marks ko total mein add karta hai.
        student.total += student.marks[subject];
    }

    // Total ko subjects ki tadaad se divide karke percentage nikalta hai.
    student.percentage = static_cast<double>(student.total) / SUBJECT_COUNT;

    // Percentage 90 ya us se zyada ho to grade A deta hai.
    if (student.percentage >= 90)
    {
        // Grade A set karta hai.
        student.grade = 'A';
    }
    // Percentage 80 se 89 ke darmiyan ho to grade B deta hai.
    else if (student.percentage >= 80)
    {
        // Grade B set karta hai.
        student.grade = 'B';
    }
    // Percentage 70 se 79 ke darmiyan ho to grade C deta hai.
    else if (student.percentage >= 70)
    {
        // Grade C set karta hai.
        student.grade = 'C';
    }
    // Percentage 60 se 69 ke darmiyan ho to grade D deta hai.
    else if (student.percentage >= 60)
    {
        // Grade D set karta hai.
        student.grade = 'D';
    }
    // Percentage 60 se kam ho to grade F deta hai.
    else
    {
        // Grade F set karta hai.
        student.grade = 'F';
    }

    // Result calculate ho gaya hai, is liye true set karta hai.
    student.resultCalculated = true;
}

// Ek student ka final result screen par display karta hai.
void displayResult(const Student &student)
{
    // Student result heading dikhata hai.
    std::cout << "\nSTUDENT RESULT\n";
    // Student ka naam dikhata hai.
    std::cout << "Name       : " << student.name << "\n";
    // Student ka roll number dikhata hai.
    std::cout << "Roll number: " << student.rollNumber << "\n";
    // Marks heading dikhata hai.
    std::cout << "Marks      :\n";

    // Five subjects ke marks par loop chalata hai.
    for (int subject = 0; subject < SUBJECT_COUNT; subject++)
    {
        // Subject name aur uska mark dikhata hai.
        std::cout << "  " << SUBJECT_NAMES[subject] << ": "
                  << student.marks[subject] << "\n";
    }

    // Total marks aur maximum possible marks dikhata hai.
    std::cout << "Total      : " << student.total << " / "
              << (SUBJECT_COUNT * 100) << "\n";
    // Percentage ko do decimal places tak format karta hai.
    std::cout << "Percentage : " << std::fixed << std::setprecision(2)
              << student.percentage << "%\n";
    // Final grade dikhata hai.
    std::cout << "Grade      : " << student.grade << "\n";
}

// Main menu ke options screen par dikhata hai.
void displayMenu()
{
    // Menu heading dikhata hai.
    std::cout << "\nMAIN MENU\n";
    // Student details enter karne ka option dikhata hai.
    std::cout << "> 1. Enter student details\n";
    // Result calculate karne ka option dikhata hai.
    std::cout << "> 2. Calculate result\n";
    // Result display karne ka option dikhata hai.
    std::cout << "> 3. Display result\n";
    // Program exit karne ka option dikhata hai.
    std::cout << "> 4. Exit\n";
}

// Program ka starting point aur main control flow hai.
int main()
{
    // Login account ka index nikalta hai.
    int accountIndex = login();

    // Login fail ho to program foran exit karta hai.
    if (accountIndex < 0)
    {
        // Main function se zero return karke program band karta hai.
        return 0;
    }

    // Logged-in student ka data initialize karta hai.
    Student student = {};
    // Logged-in account ki identity student mein set karta hai.
    student.name = STUDENT_ACCOUNTS[accountIndex].name;
    student.rollNumber = STUDENT_ACCOUNTS[accountIndex].rollNumber;

    // Project ka title screen par dikhata hai.
    std::cout << "\nStudents Marks & Grade Calculator\n";

    // User Exit na chune tak menu loop repeat karta hai.
    while (true)
    {
        // Menu screen par dikhata hai.
        displayMenu();
        // User se 1 se 4 tak valid menu choice leta hai.
        int choice = readInteger("Choose an option: ", 1, 4);

        // Choice 1 par student details entry process chalata hai.
        if (choice == 1)
        {
            // Logged-in student ke marks enter karta hai.
            enterStudentDetails(student, STUDENT_ACCOUNTS[accountIndex]);
        }
        // Choice 2 par available students ke results calculate karta hai.
        else if (choice == 2)
        {
            // Agar logged-in student ke marks enter hain to result calculate karta hai.
            if (student.detailsEntered)
            {
                // Logged-in student ka result calculate karta hai.
                calculateResult(student);
                // Result calculate hone ka message dikhata hai.
                std::cout << "\nResult calculated successfully.\n";
            }
            // Agar koi details enter nahi hui to warning dikhata hai.
            else
            {
                // No details ka message dikhata hai.
                std::cout << "\nNo student details have been entered.\n";
            }
        }
        // Choice 3 par calculated results display karta hai.
        else if (choice == 3)
        {
            // Agar result calculate ho chuka hai to display karta hai.
            if (student.resultCalculated)
            {
                // Logged-in student ka result display karta hai.
                displayResult(student);
            }
            // Agar result calculate nahi hua to message dikhata hai.
            else
            {
                // No results ka message dikhata hai.
                std::cout << "\nNo calculated results to display.\n";
            }
        }
        // Choice 4 par program exit karta hai.
        else
        {
            // Exit hone ka thank-you message dikhata hai.
            std::cout << "\nThank you! Application exited.\n";
            // Infinite menu loop ko break karta hai.
            break;
        }
    }

    // Successful program completion ki zero value return karta hai.
    return 0;
}
