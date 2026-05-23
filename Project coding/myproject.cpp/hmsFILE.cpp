#include <iostream>
#include <fstream>
#include <conio.h>
using namespace std;

const int MAX_STUDENTS = 100;
const int TOTAL_MEALS = 14;

// FUNCTION DECLARATIONS
int searchStudent(int[], int, int);
void adminMenu(string[], int[], int[], int &, int[][TOTAL_MEALS],
               string[], int[], int &, int &, int &, string[], int[]);
void studentMenu(string[], int[], int[], int, int[][TOTAL_MEALS],
                 string[], int[], int &, int &, int &, string[], int[]);
void addStudent(string[], int[], int[], int &);
void viewAllStudents(string[], int[], int[], int);
void deleteStudent(string[], int[], int[], int &, int[][TOTAL_MEALS], int);
void updateStudent(string[], int[], int);
void viewMessHistory(string[], int[], int, int[][TOTAL_MEALS], string[], int[]);
void calculateBill(string[], int[], int, int[][TOTAL_MEALS], string[], int[]);
void viewComplaints(string[], string[], int[], int);
void showWeeklyMenu(string[], int[]);
void registerMeal(int, int[][TOTAL_MEALS], int &, string[], int[], bool);
void studentBill(int, int[][TOTAL_MEALS], string[], int[]);
void writeComplaint(int, string[], int[], int &);
void saveStudentsToFile(string[], int[], int[], int);
void loadStudentsFromFile(string[], int[], int[], int &);
void saveMealsToFile(int[][TOTAL_MEALS], int);
void loadMealsFromFile(int[][TOTAL_MEALS], int);
void saveComplaintsToFile(string[], int[], int);
void loadComplaintsFromFile(string[], int[], int &);

// Main programm
int main()
{
    string studentName[MAX_STUDENTS];
    int studentId[MAX_STUDENTS];
    int studentRoom[MAX_STUDENTS];
    int totalStudents = 0;
    // Meal Menue
    string meals[TOTAL_MEALS] = {"Aloo Paratha", "Biryani", "Toast with Butter", "Pulao", "Sandwich", "Spaghetti",
                                 "Egg Paratha", "Nihari", "Omelette with Naan", "Fried Rice",
                                 "Cornflakes", "Karahi Chicken", "Pancakes", "Haleem"};

    int price[TOTAL_MEALS] = {150, 180, 120, 170, 140, 160, 160, 190,
                              150, 175, 130, 200, 145, 185};

    int studentMealReg[MAX_STUDENTS][TOTAL_MEALS] = {0};
    // complaints
    string complaints[MAX_STUDENTS];
    int complaintBy[MAX_STUDENTS];
    int totalComplaints = 0;

    int todayBreakfast = 0, todayDinner = 0;

    int loginType;

    loadStudentsFromFile(studentName, studentId, studentRoom, totalStudents);
    loadMealsFromFile(studentMealReg, totalStudents);
    loadComplaintsFromFile(complaints, complaintBy, totalComplaints);

    while (1)
    {
        // 1st veiew
        system("cls");
        cout << "=====================================================\n";
        cout << "        WELCOME TO ZOHARA HALL UET LAHORE           \n";
        cout << "=====================================================\n\n";
        cout << "1. Admin Login\n";
        cout << "2. Student Login\n";
        cout << "3. Exit\n";
        cout << "\nChoose Option: ";
        cin >> loginType;

        if (loginType == 3)
            break;
        // ADMIN
        if (loginType == 1)
            adminMenu(studentName, studentId, studentRoom, totalStudents,
                      studentMealReg, meals, price,
                      todayBreakfast, todayDinner,
                      totalComplaints, complaints, complaintBy);
        // STUDENT
        else if (loginType == 2)
            studentMenu(studentName, studentId, studentRoom, totalStudents,
                        studentMealReg, meals, price,
                        todayBreakfast, todayDinner,
                        totalComplaints, complaints, complaintBy);
    }
    // MEAL
    saveStudentsToFile(studentName, studentId, studentRoom, totalStudents);
    saveMealsToFile(studentMealReg, totalStudents);
    saveComplaintsToFile(complaints, complaintBy, totalComplaints);

    cout << "\nThank you for using Zohara Hall Management System!\n";
    getch();
    return 0;
}
// ADMIN LOGIN
int searchStudent(int ids[], int total, int id)
{
    for (int i = 0; i < total; i++)
        if (ids[i] == id)
            return i;
    return -1;
}

void addStudent(string name[], int id[], int room[], int &total)
{
    // VEIW STUDENT
    cout << "\nEnter Student Name: ";
    cin >> name[total];
    cout << "Enter Student ID: ";
    cin >> id[total];
    cout << "Enter Room Number: ";
    cin >> room[total];
    total++;
    cout << "\nStudent Added Successfully!";
    saveStudentsToFile(name, id, room, total);
}

void viewAllStudents(string name[], int id[], int room[], int total)
{
    cout << "\nID\tName\tRoom\n";
    for (int i = 0; i < total; i++)
        cout << id[i] << "\t" << name[i] << "\t" << room[i] << endl;
}

void deleteStudent(string name[], int id[], int room[],
                   int &total, int mealReg[][TOTAL_MEALS], int index)
{
    for (int i = index; i < total - 1; i++)
    {
        name[i] = name[i + 1];
        id[i] = id[i + 1];
        room[i] = room[i + 1];
        for (int j = 0; j < TOTAL_MEALS; j++)
            mealReg[i][j] = mealReg[i + 1][j];
    }
    total--;
    cout << "\nStudent Deleted Successfully!";
    saveStudentsToFile(name, id, room, total);
    saveMealsToFile(mealReg, total);
}

void updateStudent(string name[], int room[], int index)
{
    cout << "\nEnter New Name: ";
    cin >> name[index];
    cout << "Enter New Room: ";
    cin >> room[index];
    cout << "Student Updated Successfully!";
}

void viewMessHistory(string name[], int id[], int total,
                     int mealReg[][TOTAL_MEALS], string meals[], int price[])
{
    int sid;
    cout << "\nEnter Student ID: ";
    cin >> sid;

    int index = searchStudent(id, total, sid);

    if (index == -1)
    {
        cout << "Student Not Found!";
        return;
    }

    cout << "\nRegistered Meals for " << name[index] << ":\n";
    for (int i = 0; i < TOTAL_MEALS; i++)
        if (mealReg[index][i] == 1)
            cout << meals[i] << " - Rs." << price[i] << endl;
}

void calculateBill(string name[], int id[], int total,
                   int mealReg[][TOTAL_MEALS], string meals[], int price[])
{
    int sid;
    cout << "\nEnter Student ID: ";
    cin >> sid;

    int index = searchStudent(id, total, sid);

    if (index == -1)
    {
        cout << "Student Not Found!";
        return;
    }

    int totalBill = 0;
    for (int i = 0; i < TOTAL_MEALS; i++)
        if (mealReg[index][i] == 1)
            totalBill += price[i];

    cout << "\nTotal Bill for " << name[index] << ": Rs. " << totalBill;
}

void viewComplaints(string names[], string complaints[],
                    int complaintBy[], int total)
{
    cout << "\n=== ALL COMPLAINTS ===\n";
    for (int i = 0; i < total; i++)
        cout << names[complaintBy[i]] << ": " << complaints[i] << endl;
}

void showWeeklyMenu(string meals[], int price[])
{
    cout << "\n=== WEEKLY MEAL MENU ===\n\n";
    for (int i = 0; i < 7; i++)
    {
        cout << "Day " << i + 1 << endl;
        cout << "  Breakfast: " << meals[i * 2] << " Rs." << price[i * 2] << endl;
        cout << "  Dinner   : " << meals[i * 2 + 1] << " Rs." << price[i * 2 + 1] << "\n\n";
    }
}

void registerMeal(int index, int mealReg[][TOTAL_MEALS],
                  int &todayCount, string meals[], int price[], bool isBreakfast)
{
    int day;
    cout << "\nSelect Day (1-7): ";
    cin >> day;

    if (day < 1 || day > 7)
    {
        cout << "Invalid Day!";
        return;
    }

    int mealIndex = (day - 1) * 2 + (isBreakfast ? 0 : 1);

    if (mealReg[index][mealIndex] == 0)
    {
        mealReg[index][mealIndex] = 1;
        todayCount++;
        cout << meals[mealIndex] << " Registered! Rs." << price[mealIndex];
        saveMealsToFile(mealReg, MAX_STUDENTS);
    }
    else
        cout << "Already Registered!";
}

void studentBill(int index, int mealReg[][TOTAL_MEALS],
                 string meals[], int price[])
{
    int total = 0;
    cout << "\nYour Bill Details:\n";
    for (int i = 0; i < TOTAL_MEALS; i++)
        if (mealReg[index][i] == 1)
        {
            cout << meals[i] << " - Rs." << price[i] << endl;
            total += price[i];
        }
    cout << "\nTotal Current Bill: Rs. " << total;
}

void writeComplaint(int index, string complaints[],
                    int complaintBy[], int &total)
{
    cout << "\nWrite your complaint: ";
    cin.ignore();
    getline(cin, complaints[total]);
    complaintBy[total] = index;
    total++;
    cout << "Complaint Submitted!";
    saveComplaintsToFile(complaints, complaintBy, total);
}

void adminMenu(string name[], int id[], int room[], int &totalStudents,
               int mealReg[][TOTAL_MEALS], string meals[], int price[],
               int &todayBreakfast, int &todayDinner,
               int &totalComplaints, string complaints[], int complaintBy[])
{
    int pass;
    cout << "\nEnter Admin Password: ";
    cin >> pass;

    if (pass != 1234)
    {
        cout << "Wrong Password!";
        getch();
        return;
    }

    int choice;

    while (1)
    {
        system("cls");
        cout << "================ ADMIN MENU ================\n";
        cout << "1. Add New Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Update Student Info\n";
        cout << "6. View Student Mess History\n";
        cout << "7. View Student Monthly Bill\n";
        cout << "8. View All Complaints\n";
        cout << "9. Today Breakfast Registrations: " << todayBreakfast << endl;
        cout << "10. Today Dinner Registrations: " << todayDinner << endl;
        cout << "11. Logout\n";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 11)
            break;

        int sid, index;

        switch (choice)
        {
        case 1:
            addStudent(name, id, room, totalStudents);
            break;
        case 2:
            viewAllStudents(name, id, room, totalStudents);
            break;
        case 3:
            cout << "Enter Student ID: ";
            cin >> sid;
            index = searchStudent(id, totalStudents, sid);
            if (index != -1)
                cout << "Name: " << name[index] << " | Room: " << room[index];
            else
                cout << "Student Not Found!";
            break;
        case 4:
            cout << "Enter Student ID: ";
            cin >> sid;
            index = searchStudent(id, totalStudents, sid);
            if (index != -1)
                deleteStudent(name, id, room, totalStudents, mealReg, index);
            else
                cout << "Student Not Found!";
            break;
        case 5:
            cout << "Enter Student ID: ";
            cin >> sid;
            index = searchStudent(id, totalStudents, sid);
            if (index != -1)
            {
                updateStudent(name, room, index);
                saveStudentsToFile(name, id, room, totalStudents);
            }
            else
                cout << "Student Not Found!";
            break;
        case 6:
            viewMessHistory(name, id, totalStudents, mealReg, meals, price);
            break;
        case 7:
            calculateBill(name, id, totalStudents, mealReg, meals, price);
            break;
        case 8:
            viewComplaints(name, complaints, complaintBy, totalComplaints);
            break;
        }

        cout << "\nPress any key to continue...";
        getch();
    }
}
// STUDENT LOGIN
void studentMenu(string name[], int id[], int room[], int totalStudents,
                 int mealReg[][TOTAL_MEALS], string meals[], int price[],
                 int &todayBreakfast, int &todayDinner,
                 int &totalComplaints, string complaints[], int complaintBy[])
{
    int sid;
    cout << "\nEnter Your Student ID: ";
    cin >> sid;

    int index = searchStudent(id, totalStudents, sid);

    if (index == -1)
    {
        cout << "Invalid Student ID!";
        getch();
        return;
    }

    int choice;

    while (1)
    {
        system("cls");
        cout << "================ STUDENT MENU ================\n";
        cout << "Welcome " << name[index] << " | Room: " << room[index] << "\n\n";
        cout << "1. View Weekly Meal Menu\n";
        cout << "2. Register for Breakfast\n";
        cout << "3. Register for Dinner\n";
        cout << "4. View My Monthly Bill\n";
        cout << "5. Write Complaint\n";
        cout << "6. Logout\n";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 6)
            break;

        switch (choice)
        {
        case 1:
            showWeeklyMenu(meals, price);
            break;
        case 2:
            registerMeal(index, mealReg, todayBreakfast, meals, price, true);
            break;
        case 3:
            registerMeal(index, mealReg, todayDinner, meals, price, false);
            break;
        case 4:
            studentBill(index, mealReg, meals, price);
            break;
        case 5:
            writeComplaint(index, complaints, complaintBy, totalComplaints);
            break;
        }

        cout << "\nPress any key to continue...";
        getch();
    }
}

void saveStudentsToFile(string name[], int id[], int room[], int total)
{
    ofstream file("students.txt");
    file << total << endl;
    for (int i = 0; i < total; i++)
        file << name[i] << " " << id[i] << " " << room[i] << endl;
    file.close();
}

void loadStudentsFromFile(string name[], int id[], int room[], int &total)
{
    ifstream file("students.txt");
    if (!file)
        return;
    file >> total;
    for (int i = 0; i < total; i++)
        file >> name[i] >> id[i] >> room[i];
    file.close();
}

void saveMealsToFile(int mealReg[][TOTAL_MEALS], int total)
{
    ofstream file("meals.txt");
    for (int i = 0; i < total; i++)
        for (int j = 0; j < TOTAL_MEALS; j++)
            file << mealReg[i][j] << " ";
    file.close();
}

void loadMealsFromFile(int mealReg[][TOTAL_MEALS], int total)
{
    ifstream file("meals.txt");
    if (!file)
        return;
    for (int i = 0; i < total; i++)
        for (int j = 0; j < TOTAL_MEALS; j++)
            file >> mealReg[i][j];
    file.close();
}

void saveComplaintsToFile(string complaints[], int complaintBy[], int total)
{
    ofstream file("complaints.txt");
    file << total << endl;
    for (int i = 0; i < total; i++)
        file << complaintBy[i] << endl
             << complaints[i] << endl;
    file.close();
}

void loadComplaintsFromFile(string complaints[], int complaintBy[], int &total)
{
    ifstream file("complaints.txt");
    if (!file)
        return;
    file >> total;
    file.ignore();
    for (int i = 0; i < total; i++)
    {
        file >> complaintBy[i];
        file.ignore();
        getline(file, complaints[i]);
    }
    file.close();
}