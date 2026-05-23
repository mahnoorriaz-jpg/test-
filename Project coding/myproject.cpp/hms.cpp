#include <iostream>
#include <conio.h>
using namespace std;

int main()
{
     int MAX_STUDENTS = 100;
    // Student Data
    string studentName[MAX_STUDENTS];
    int studentId[MAX_STUDENTS];
    int studentRoom[MAX_STUDENTS];
    int totalStudents = 0;
    // Meal Menu and Prices
    string meals[14] = {"Aloo Paratha", "Biryani", "Toast with Butter", "Pulao", "Sandwich", "Spaghetti",
                        "Egg Paratha", "Nihari", "Omelette with Naan", "Fried Rice", "Cornflakes", "Karahi Chicken",
                        "Pancakes", "Haleem"};
    int price[14] = {150, 180, 120, 170, 140, 160, 160, 190, 150, 175, 130, 200, 145, 185};

    // Registrations for all 14 meals
    int studentMealReg[MAX_STUDENTS][14];
    for (int i = 0; i < MAX_STUDENTS; i++)
    {
        for (int j = 0; j < 14; j++)
        {
            studentMealReg[i][j] = 0;
        }
    }
    int todayBreakfast = 0, todayDinner = 0;

    // Complaints
    string complaints[MAX_STUDENTS];
    int complaintBy[MAX_STUDENTS];
    int totalComplaints = 0;

    int choice, loginType, adminPass, studentLoginId;
    int i, j, found;

    // Main programm

    while (1)
    {
        system("cls");
        cout << "=====================================================" << endl;
        cout << "        WELCOME TO ZOHARA HALL UET LAHORE            " << endl;
        cout << "=====================================================" << endl;
        cout << endl;
        cout << "1. Admin Login" << endl;
        cout << "2. Student Login" << endl;
        cout << "3. Exit" << endl;
        cout << endl
             << "Choose Option: ";
        cin >> loginType;

        if (loginType == 3)
            break;

        // Admin login

        if (loginType == 1)
        {
            cout << endl
                 << "Enter Admin Password : ";
            cin >> adminPass;
            if (adminPass != 1234)
            {
                cout << "Wrong Password!";
                getch();
                continue;
            }

            while (1)
            {
                system("cls");
                cout << "================ ADMIN MENU ================" << endl;
                cout << "1. Add New Student" << endl;
                cout << "2. View All Students" << endl;
                cout << "3. Search Student" << endl;
                cout << "4. Delete Student" << endl;
                cout << "5. Update Student Info" << endl;
                cout << "6. View Student Mess History" << endl;
                cout << "7. View Student Monthly Bill" << endl;
                cout << "8. View All Complaints" << endl;
                cout << "9. Today Breakfast Registrations: " << todayBreakfast << endl;
                cout << "10. Today Dinner Registrations: " << todayDinner << endl;
                cout << "11. Logout" << endl;
                cout << endl
                     << "Enter Choice: ";
                cin >> choice;

                if (choice == 11)
                    break;

                if (choice == 1)
                {
                    cout << endl
                         << "Enter Student Name: ";
                    cin >> studentName[totalStudents];
                    cout << "Enter Student ID: ";
                    cin >> studentId[totalStudents];
                    cout << "Enter Room Number: ";
                    cin >> studentRoom[totalStudents];
                    totalStudents++;
                    cout << endl
                         << "Student Added Successfully!";
                }
                else if (choice == 2)
                {
                    cout << endl
                         << "ID\tName\t\tRoom" << endl;
                    for (i = 0; i < totalStudents; i++)
                    {
                        cout << studentId[i] << "\t" << studentName[i] << "\t\t" << studentRoom[i] << endl;
                    }
                }
                else if (choice == 3)
                {
                    cout << endl
                         << "Enter Student ID: ";
                    cin >> studentLoginId;
                    found = -1;
                    for (i = 0; i < totalStudents; i++)
                        if (studentId[i] == studentLoginId)
                            found = i;

                    if (found == -1)
                        cout << "Student Not Found";
                    else
                        cout << "Name: " << studentName[found] << " | Room: " << studentRoom[found];
                }
                else if (choice == 4)
                {
                    cout << endl
                         << "Enter Student ID to Delete: ";
                    cin >> studentLoginId;
                    found = -1;
                    for (i = 0; i < totalStudents; i++)
                        if (studentId[i] == studentLoginId)
                            found = i;

                    if (found == -1)
                        cout << "Student Not Found";
                    else
                    {
                        for (i = found; i < totalStudents - 1; i++)
                        {
                            studentName[i] = studentName[i + 1];
                            studentId[i] = studentId[i + 1];
                            studentRoom[i] = studentRoom[i + 1];
                            for (j = 0; j < 14; j++)
                                studentMealReg[i][j] = studentMealReg[i + 1][j];
                        }
                        totalStudents--;
                        cout << "Student Deleted Successfully!";
                    }
                }
                else if (choice == 5)
                {
                    cout << endl
                         << "Enter Student ID to Update: ";
                    cin >> studentLoginId;
                    found = -1;
                    for (i = 0; i < totalStudents; i++)
                        if (studentId[i] == studentLoginId)
                            found = i;

                    if (found == -1)
                        cout << "Student Not Found";
                    else
                    {
                        cout << "Enter New Name: ";
                        cin >> studentName[found];
                        cout << "Enter New Room: ";
                        cin >> studentRoom[found];
                        cout << "Student Updated Successfully!";
                    }
                }
                else if (choice == 6)
                {
                    cout << endl
                         << "Enter Student ID: ";
                    cin >> studentLoginId;
                    found = -1;
                    for (i = 0; i < totalStudents; i++)
                        if (studentId[i] == studentLoginId)
                            found = i;

                    if (found == -1)
                        cout << "Student Not Found";
                    else
                    {
                        cout << "\nRegistered Meals for " << studentName[found] << ":\n";
                        for (i = 0; i < 14; i++)
                            if (studentMealReg[found][i] == 1)
                                cout << meals[i] << " - Rs." << price[i] << endl;
                    }
                }
                else if (choice == 7)
                {
                    cout << endl
                         << "Enter Student ID: ";
                    cin >> studentLoginId;
                    found = -1;
                    for (i = 0; i < totalStudents; i++)
                        if (studentId[i] == studentLoginId)
                            found = i;

                    if (found == -1)
                        cout << "Student Not Found";
                    else
                    {
                        int total = 0;
                        for (i = 0; i < 14; i++)
                            if (studentMealReg[found][i] == 1)
                                total += price[i];
                        cout << "\nTotal Bill for " << studentName[found] << ": Rs." << total;
                    }
                }
                else if (choice == 8)
                {
                    cout << endl
                         << "=== ALL COMPLAINTS ===" << endl;
                    for (i = 0; i < totalComplaints; i++)
                    {
                        cout << studentName[complaintBy[i]] << ": " << complaints[i] << endl;
                    }
                }

                cout << endl
                     << endl
                     << "Press any key to go back...";
                getch();
            }
        }

        // Student login

        else if (loginType == 2)
        {
            cout << endl
                 << "Enter Your Student ID: ";
            cin >> studentLoginId;

            found = -1;
            for (i = 0; i < totalStudents; i++)
            {
                if (studentId[i] == studentLoginId)
                    found = i;
            }

            if (found == -1)
            {
                cout << "Invalid Student ID!";
                getch();
                continue;
            }

            while (1)
            {
                system("cls");
                cout << "Welcome " << studentName[found] << " | ID: " << studentId[found] << " | Room: " << studentRoom[found] << endl;
                cout << "============================================" << endl;
                cout << "1. View Weekly Meal Menu" << endl;
                cout << "2. Register for Breakfast" << endl;
                cout << "3. Register for Dinner" << endl;
                cout << "4. View My Monthly Bill" << endl;
                cout << "5. Write Complaint" << endl;
                cout << "6. Logout" << endl;
                cout << endl
                     << "Enter Choice: ";
                cin >> choice;

                if (choice == 6)
                    break;

                // UPDATED MEAL MENU VIEW (DAY 1 TO 7)

                if (choice == 1)
                {
                    cout << "\n=== WEEKLY MEAL MENU ===\n\n";
                    cout << "Day 1 - MONDAY\n  Breakfast: " << meals[0] << " Rs." << price[0] << "\n  Dinner: " << meals[1] << " Rs." << price[1] << "\n\n";
                    cout << "Day 2 - TUESDAY\n  Breakfast: " << meals[2] << " Rs." << price[2] << "\n  Dinner: " << meals[3] << " Rs." << price[3] << "\n\n";
                    cout << "Day 3 - WEDNESDAY\n  Breakfast: " << meals[4] << " Rs." << price[4] << "\n  Dinner: " << meals[5] << " Rs." << price[5] << "\n\n";
                    cout << "Day 4 - THURSDAY\n  Breakfast: " << meals[6] << " Rs." << price[6] << "\n  Dinner: " << meals[7] << " Rs." << price[7] << "\n\n";
                    cout << "Day 5 - FRIDAY\n  Breakfast: " << meals[8] << " Rs." << price[8] << "\n  Dinner: " << meals[9] << " Rs." << price[9] << "\n\n";
                    cout << "Day 6 - SATURDAY\n  Breakfast: " << meals[10] << " Rs." << price[10] << "\n  Dinner: " << meals[11] << " Rs." << price[11] << "\n\n";
                    cout << "Day 7 - SUNDAY\n  Breakfast: " << meals[12] << " Rs." << price[12] << "\n  Dinner: " << meals[13] << " Rs." << price[13] << "\n";
                }

                // UPDATED BREAKFAST REGISTRATION TO USE DAY 1-7
                else if (choice == 2)
                {
                    cout << "\nSelect Day (1-7) for Breakfast: ";
                    int day;
                    cin >> day;
                    if (day >= 1 && day <= 7)
                    {
                        int idx = (day - 1) * 2;
                        if (studentMealReg[found][idx] == 0)
                        {
                            studentMealReg[found][idx] = 1;
                            todayBreakfast++;
                            cout << endl
                                 << meals[idx] << " Registered! Rs." << price[idx];
                        }
                        else
                            cout << "Already registered for this meal!";
                    }
                    else
                        cout << "Invalid Day!";
                }

                // UPDATED DINNER REGISTRATION TO USE DAY 1-7
                else if (choice == 3)
                {
                    cout << "\nSelect Day (1-7) for Dinner: ";
                    int day;
                    cin >> day;
                    if (day >= 1 && day <= 7)
                    {
                        int idx = (day - 1) * 2 + 1;
                        if (studentMealReg[found][idx] == 0)
                        {
                            studentMealReg[found][idx] = 1;
                            todayDinner++;
                            cout << endl
                                 << meals[idx] << " Registered! Rs." << price[idx];
                        }
                        else
                            cout << "Already registered for this meal!";
                    }
                    else
                        cout << "Invalid Day!";
                }

                else if (choice == 4)
                {
                    int total = 0;
                    cout << endl
                         << "Your Bill Details: " << endl;
                    for (i = 0; i < 14; i++)
                    {
                        if (studentMealReg[found][i] == 1)
                        {
                            cout << meals[i] << " - Rs." << price[i] << endl;
                            total += price[i];
                        }
                    }
                    cout << endl
                         << "Total Current Bill: Rs. " << total;
                }

                else if (choice == 5)
                {
                    cout << endl
                         << "Write your complaint: ";
                    cin.ignore();
                    getline(cin, complaints[totalComplaints]);
                    complaintBy[totalComplaints] = found;
                    totalComplaints++;
                    cout << "Complaint Submitted!";
                }

                cout << endl
                     << endl
                     << "Press any key to go back...";
                getch();
            }
        }
    }

    system("cls");
    cout << endl
         << "Thank you for using Zohara Hall Management System!" << endl;
    getch();
    return 0;
}