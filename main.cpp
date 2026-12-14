#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
const int SUBJECT_COUNT = 5;

struct StudentAccount
{
    const char *username;
    const char *password;
    const char *name;
    const char *rollNumber;
};

const StudentAccount STUDENT_ACCOUNTS[] =
{
    {"student011", "1234", "Ali", "101"},
    {"student012", "1234", "Ayesha", "102"},
    {"student013", "1234", "Usman", "103"},
    {"student014", "1234", "Sara", "104"},
    {"student015", "1234", "Hamza", "105"}
};

const int STUDENT_ACCOUNT_COUNT =
    sizeof(STUDENT_ACCOUNTS) / sizeof(STUDENT_ACCOUNTS[0]);

const char *SUBJECT_NAMES[SUBJECT_COUNT] =
{
    "English",
    "Mathematics",
    "Physics",
    "Chemistry",
    "Computer"
};

struct Student
{
    std::string name;
    std::string rollNumber;
    int marks[SUBJECT_COUNT];
    int total;
    double percentage;
    char grade;
    bool detailsEntered;
    bool resultCalculated;
};

void clearInput()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int login()
{
    std::string username;
    std::string password;
    int attempts = 0;

    while (attempts < 3)
    {
        std::cout << "Username: ";
        std::cin >> username;

        std::cout << "Password: ";
        std::cin >> password;

        for (int index = 0; index < STUDENT_ACCOUNT_COUNT; index++)
        {
            if (username == STUDENT_ACCOUNTS[index].username &&
                password == STUDENT_ACCOUNTS[index].password)
            {
                std::cout << "\nLogin successful. Welcome, "
                          << STUDENT_ACCOUNTS[index].name << "!\n";
                clearInput();
                return index;
            }
        }

        attempts++;
        std::cout << "Wrong username or password. Attempts left: "
                  << (3 - attempts) << "\n";
    }

    std::cout << "\nToo many wrong attempts. Application closed.\n";
    return -1;
}

int readInteger(const std::string &prompt, int minimum, int maximum)
{
    int value = 0;

    while (true)
    {
        std::cout << prompt;

        if (std::cin >> value && value >= minimum && value <= maximum)
        {
            clearInput();
            return value;
        }

        std::cout << "Invalid input. Enter a number from " << minimum
                  << " to " << maximum << ".\n";
        clearInput();
    }
}

void enterStudentDetails(Student &student, const StudentAccount &account)
{
    student.name = account.name;
    student.rollNumber = account.rollNumber;
    std::cout << "\nStudent: " << student.name << "\n";
    std::cout << "Roll number: " << student.rollNumber << "\n";

    for (int subject = 0; subject < SUBJECT_COUNT; subject++)
    {
        std::string prompt = SUBJECT_NAMES[subject];
        prompt += " marks (0-100): ";
        student.marks[subject] = readInteger(prompt, 0, 100);
    }

    student.detailsEntered = true;
    student.resultCalculated = false;
    std::cout << "Student details saved.\n";
}

void calculateResult(Student &student)
{
    student.total = 0;

    for (int subject = 0; subject < SUBJECT_COUNT; subject++)
    {
        student.total += student.marks[subject];
    }

    student.percentage = static_cast<double>(student.total) / SUBJECT_COUNT;

    if (student.percentage >= 90)
    {
        student.grade = 'A';
    }
    else if (student.percentage >= 80)
    {
        student.grade = 'B';
    }
    else if (student.percentage >= 70)
    {
        student.grade = 'C';
    }
    else if (student.percentage >= 60)
    {
        student.grade = 'D';
    }
    else
    {
        student.grade = 'F';
    }

    student.resultCalculated = true;
}

void displayResult(const Student &student)
{
    std::cout << "\nSTUDENT RESULT\n";
    std::cout << "Name       : " << student.name << "\n";
    std::cout << "Roll number: " << student.rollNumber << "\n";
    std::cout << "Marks      :\n";

    for (int subject = 0; subject < SUBJECT_COUNT; subject++)
    {
        std::cout << "  " << SUBJECT_NAMES[subject] << ": "
                  << student.marks[subject] << "\n";
    }

    std::cout << "Total      : " << student.total << " / "
              << (SUBJECT_COUNT * 100) << "\n";
    std::cout << "Percentage : " << std::fixed << std::setprecision(2)
              << student.percentage << "%\n";
    std::cout << "Grade      : " << student.grade << "\n";
}

void displayMenu()
{
    std::cout << "\nMAIN MENU\n";
    std::cout << "> 1. Enter student details\n";
    std::cout << "> 2. Calculate result\n";
    std::cout << "> 3. Display result\n";
    std::cout << "> 4. Exit\n";
}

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
