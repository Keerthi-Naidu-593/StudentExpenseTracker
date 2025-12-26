// Student Expense Tracker
// Author: Keerthi Naidu
// Description:
// A console-based C++ application to help students
// track expenses, view monthly summaries, and
// visualize category-wise spending.
// Data is stored using file handling.
#include <iostream>
#include <string>
#include <vector>
#include<map>
#include <fstream>   
#include <sstream>
using namespace std;

struct Expense {
    string date;     // e.g., "2025-12-25"
    double amount;   // e.g., 120.50
    string category; // e.g., "Food"
    string note;     // e.g., "Lunch at cafeteria"
};

void saveExpensesToFile(const vector<Expense>& expenses) {
    ofstream file("expenses.txt");

    for (const auto& e : expenses) {
        file << e.date << "|"
             << e.amount << "|"
             << e.category << "|"
             << e.note << "\n";
    }

    file.close();
}

void loadExpensesFromFile(vector<Expense>& expenses) {
    ifstream file("expenses.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Expense e;

        getline(ss, e.date, '|');
        ss >> e.amount;
        ss.ignore();
        getline(ss, e.category, '|');
        getline(ss, e.note);

        expenses.push_back(e);
    }

    file.close();
}


int main() {
    int choice;
    // Store all expenses in memory
     vector<Expense> expenses;  // stores all expenses
     loadExpensesFromFile(expenses);

    do {
        cout << "\n====================================\n";
        cout << "     STUDENT EXPENSE TRACKER\n";
        cout << "====================================\n";
        cout << "1. Add New Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Monthly Expense Summary\n";
        cout << "4. Category-wise Expense Graph\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
            	{
				
                Expense e;
                cout << "Enter date (YYYY-MM-DD): ";
                cin >> e.date;
                cout << "Enter amount: ";
                cin >> e.amount;
                cin.ignore(); // clear input buffer
                cout << "Enter category: ";
                getline(cin, e.category);
                cout << "Enter note: ";
                getline(cin, e.note);

                expenses.push_back(e); // store expense in vector
                saveExpensesToFile(expenses);
                cout << "Expense added successfully!\n";
                break;
                }
            case 2:
               {
                   if (expenses.empty()) {
                     cout << "No expenses recorded yet.\n";
                     } 
			        else {
                     cout << "\n------ All Expenses ------\n";
                     for (size_t i = 0; i < expenses.size(); i++) 
					 {
                     cout << "Expense " << i + 1 << ":\n";
                     cout << "Date: " << expenses[i].date << "\n";
                     cout << "Amount: " << expenses[i].amount << "\n";
                     cout << "Category: " << expenses[i].category << "\n";
                     cout << "Note: " << expenses[i].note << "\n";
                     cout << "-------------------------\n";
                     }
                    }
                    break; 
			    }
            case 3:
			 {
                   if (expenses.empty()) 
				   {
                     cout << "No expenses recorded yet.\n";
                    } 
					else
					 {
						 map<string, double> monthlyTotal;
                         // Calculate totals
                         for (size_t i = 0; i < expenses.size(); i++) {
                         string month = expenses[i].date.substr(0, 7);
                         monthlyTotal[month] += expenses[i].amount;
                         }
                         // Display summary
                         cout << "\n------ Monthly Summary ------\n";
                         for (auto it : monthlyTotal) {
                         cout << it.first << " : " << it.second << endl;
                          }
                     }
                      break;
            }


            case 4:
			 {
               if (expenses.empty()) {
               cout << "No expenses recorded yet.\n";
             } 
			 else 
			 {
              map<string, double> categoryTotal;
              // Calculate total per category
              for (size_t i = 0; i < expenses.size(); i++) {
              categoryTotal[expenses[i].category] += expenses[i].amount;
             }

              cout << "\n------ Expense Graph (Category-wise) ------\n";

              for (auto it : categoryTotal) {
              cout << it.first << " : ";

              int stars = it.second / 100; // 1 star = 100 units
              for (int i = 0; i < stars; i++) {
                cout << "*";
              }

              cout << " (" << it.second << ")\n";
              }
             }
             break;
            }

            case 5:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
    
}

