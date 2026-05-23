#include <iostream>
#include <conio.h>
using namespace std;

int main() {
    string studentNames[100], studentIDs[100], studentRooms[100];
    int studentCount = 0;
    
    string breakfastMenu[7] = {"Paratha+Tea", "Poha+Tea", "Idli+Sambhar", "Bread+Omelette", "Upma+Tea", "Dosa+Chutney", "Aloo Puri+Tea"};
    int breakfastPrice[7] = {120, 130, 140, 125, 135, 150, 145};
    string dinnerMenu[7] = {"Dal+Rice+Roti", "Rajma+Rice", "Paneer+Roti+Rice", "Chole+Rice", "Veg Biryani", "Dal Makhani+Roti", "Mix Veg+Rice+Roti"};
    int dinnerPrice[7] = {160, 170, 200, 175, 190, 185, 180};
    string days[7] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    
    bool breakfastReg[100][31], dinnerReg[100][31];
    for(int i = 0; i < 100; i++) {
        for(int j = 0; j < 31; j++) {
            breakfastReg[i][j] = false;
            dinnerReg[i][j] = false;
        }
    }
    
    string complaintStudentID[100], complaintText[100];
    int complaintCount = 0, currentDay = 1;
    
    while(true) {
        system("cls");
        cout << "\n===== HOSTEL MESS MANAGEMENT =====\n1. Admin\n2. Student\n3. Exit\nChoice: ";
        int mainChoice;
        cin >> mainChoice;
        
        if(mainChoice == 1) {
            system("cls");
            string adminPass;
            cout << "\nAdmin Password: ";
            cin >> adminPass;
            if(adminPass != "admin123") {
                cout << "\nWrong Password!";
                getch();
                continue;
            }
            
            while(true) {
                system("cls");
                cout << "\n=== ADMIN MENU ===\n1. Add Student\n2. View All Students\n3. Search Student\n4. Delete Student\n5. Update Student\n6. Student Mess History\n7. Student Bill\n8. All Complaints\n9. Today's Breakfast Count\n10. Today's Dinner Count\n11. Exit\nChoice: ";
                int adminChoice;
                cin >> adminChoice;
                
                if(adminChoice == 1) {
                    if(studentCount >= 100) { cout << "\nLimit reached!"; getch(); continue; }
                    cout << "\nName: "; cin.ignore(); getline(cin, studentNames[studentCount]);
                    cout << "ID: "; getline(cin, studentIDs[studentCount]);
                    cout << "Room: "; getline(cin, studentRooms[studentCount]);
                    studentCount++;
                    cout << "\nAdded!"; getch();
                }
                else if(adminChoice == 2) {
                    cout << "\n--- All Students ---\n";
                    for(int i = 0; i < studentCount; i++)
                        cout << i+1 << ". " << studentNames[i] << " | " << studentIDs[i] << " | Room:" << studentRooms[i] << "\n";
                    getch();
                }
                else if(adminChoice == 3) {
                    cout << "\nEnter ID: "; string searchID; cin.ignore(); getline(cin, searchID);
                    bool found = false;
                    for(int i = 0; i < studentCount; i++) {
                        if(studentIDs[i] == searchID) {
                            cout << "\nName: " << studentNames[i] << "\nID: " << studentIDs[i] << "\nRoom: " << studentRooms[i];
                            found = true; break;
                        }
                    }
                    if(!found) cout << "\nNot found!";
                    getch();
                }
                else if(adminChoice == 4) {
                    cout << "\nEnter ID: "; string delID; cin.ignore(); getline(cin, delID);
                    bool found = false;
                    for(int i = 0; i < studentCount; i++) {
                        if(studentIDs[i] == delID) {
                            for(int j = i; j < studentCount-1; j++) {
                                studentNames[j] = studentNames[j+1];
                                studentIDs[j] = studentIDs[j+1];
                                studentRooms[j] = studentRooms[j+1];
                            }
                            studentCount--; cout << "\nDeleted!"; found = true; break;
                        }
                    }
                    if(!found) cout << "\nNot found!";
                    getch();
                }
                else if(adminChoice == 5) {
                    cout << "\nEnter ID: "; string updateID; cin.ignore(); getline(cin, updateID);
                    bool found = false;
                    for(int i = 0; i < studentCount; i++) {
                        if(studentIDs[i] == updateID) {
                            cout << "New Name: "; getline(cin, studentNames[i]);
                            cout << "New Room: "; getline(cin, studentRooms[i]);
                            cout << "\nUpdated!"; found = true; break;
                        }
                    }
                    if(!found) cout << "\nNot found!";
                    getch();
                }
                else if(adminChoice == 6 || adminChoice == 7) {
                    cout << "\nEnter ID: "; string histID; cin.ignore(); getline(cin, histID);
                    bool found = false;
                    for(int i = 0; i < studentCount; i++) {
                        if(studentIDs[i] == histID) {
                            cout << "\n--- " << studentNames[i] << " ---\n";
                            int totalBill = 0;
                            for(int d = 0; d < 31; d++) {
                                int dayIndex = d % 7;
                                if(breakfastReg[i][d]) {
                                    cout << "Day " << d+1 << " - Breakfast (" << breakfastMenu[dayIndex] << "): Rs." << breakfastPrice[dayIndex] << "\n";
                                    totalBill += breakfastPrice[dayIndex];
                                }
                                if(dinnerReg[i][d]) {
                                    cout << "Day " << d+1 << " - Dinner (" << dinnerMenu[dayIndex] << "): Rs." << dinnerPrice[dayIndex] << "\n";
                                    totalBill += dinnerPrice[dayIndex];
                                }
                            }
                            if(adminChoice == 7) cout << "\n*** TOTAL: Rs." << totalBill << " ***\n";
                            found = true; break;
                        }
                    }
                    if(!found) cout << "\nNot found!";
                    getch();
                }
                else if(adminChoice == 8) {
                    cout << "\n--- Complaints ---\n";
                    for(int i = 0; i < complaintCount; i++)
                        cout << i+1 << ". ID:" << complaintStudentID[i] << " | " << complaintText[i] << "\n";
                    getch();
                }
                else if(adminChoice == 9 || adminChoice == 10) {
                    cout << "\n--- Today's " << (adminChoice==9?"Breakfast":"Dinner") << " ---\n";
                    int count = 0;
                    for(int i = 0; i < studentCount; i++) {
                        bool reg = (adminChoice==9) ? breakfastReg[i][currentDay-1] : dinnerReg[i][currentDay-1];
                        if(reg) { cout << studentNames[i] << " (" << studentIDs[i] << ")\n"; count++; }
                    }
                    cout << "\nTotal: " << count; getch();
                }
                else if(adminChoice == 11) break;
            }
        }
        else if(mainChoice == 2) {
            system("cls");
            cout << "\nStudent ID: "; string loginID; cin.ignore(); getline(cin, loginID);
            bool found = false; int studentIndex = -1;
            for(int i = 0; i < studentCount; i++) {
                if(studentIDs[i] == loginID) { found = true; studentIndex = i; break; }
            }
            if(!found) { cout << "\nNot found!"; getch(); continue; }
            
            while(true) {
                system("cls");
                cout << "\n=== STUDENT MENU ===\nWelcome " << studentNames[studentIndex] << " | ID:" << studentIDs[studentIndex] << " | Room:" << studentRooms[studentIndex];
                cout << "\n1. View Menu\n2. Register Breakfast\n3. Register Dinner\n4. View Bill\n5. Write Complaint\n6. Exit\nChoice: ";
                int studentChoice;
                cin >> studentChoice;
                
                if(studentChoice == 1) {
                    cout << "\n--- 7-Day Menu ---\n";
                    for(int i = 0; i < 7; i++)
                        cout << days[i] << ":\n  B: " << breakfastMenu[i] << " Rs." << breakfastPrice[i] << "\n  D: " << dinnerMenu[i] << " Rs." << dinnerPrice[i] << "\n";
                    getch();
                }
                else if(studentChoice == 2 || studentChoice == 3) {
                    bool isBreakfast = (studentChoice == 2);
                    bool *reg = isBreakfast ? breakfastReg[studentIndex] : dinnerReg[studentIndex];
                    if(reg[currentDay-1]) { cout << "\nAlready registered!"; }
                    else {
                        reg[currentDay-1] = true;
                        int dayIndex = (currentDay-1) % 7;
                        string meal = isBreakfast ? breakfastMenu[dayIndex] : dinnerMenu[dayIndex];
                        int price = isBreakfast ? breakfastPrice[dayIndex] : dinnerPrice[dayIndex];
                        cout << "\nRegistered! " << meal << " Rs." << price;
                    }
                    getch();
                }
                else if(studentChoice == 4) {
                    cout << "\n--- Monthly Bill ---\n";
                    int totalBill = 0;
                    for(int d = 0; d < 31; d++) {
                        int dayIndex = d % 7;
                        if(breakfastReg[studentIndex][d]) {
                            cout << "Day " << d+1 << " - B (" << breakfastMenu[dayIndex] << "): Rs." << breakfastPrice[dayIndex] << "\n";
                            totalBill += breakfastPrice[dayIndex];
                        }
                        if(dinnerReg[studentIndex][d]) {
                            cout << "Day " << d+1 << " - D (" << dinnerMenu[dayIndex] << "): Rs." << dinnerPrice[dayIndex] << "\n";
                            totalBill += dinnerPrice[dayIndex];
                        }
                    }
                    cout << "\n*** TOTAL: Rs." << totalBill << " ***\n"; getch();
                }
                else if(studentChoice == 5) {
                    if(complaintCount >= 100) { cout << "\nLimit!"; getch(); continue; }
                    cout << "\nComplaint: "; cin.ignore(); getline(cin, complaintText[complaintCount]);
                    complaintStudentID[complaintCount] = studentIDs[studentIndex];
                    complaintCount++; cout << "\nSubmitted!"; getch();
                }
                else if(studentChoice == 6) break;
            }
        }
        else if(mainChoice == 3) { cout << "\nThank you!"; break; }
    }
    return 0;
}