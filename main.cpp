#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct Expense {
    int category;
    double amount;
    int day;
    int month;
    int year;
};

int main() {

    int choice;
    Expense expenses[100];
    int count = 0;
    double total = 0;

    string categories[] = {
        "Food", "Travel", "Shopping",
        "Education", "Other"
    };

    // Load old and new expenses
    ifstream inputFile("expenses.txt");
    string line;

    while (count < 100 && getline(inputFile, line)) {
        stringstream ss(line);

        Expense e;
        e.day = 0;
        e.month = 0;
        e.year = 0;

        if (ss >> e.category >> e.amount) {
            if (e.category >= 1 && e.category <= 5 &&
                e.amount > 0) {

                // Read date if available
                ss >> e.day >> e.month >> e.year;

                expenses[count] = e;
                total += e.amount;
                count++;
            }
        }
    }

    inputFile.close();

    cout << "Previous expenses loaded successfully!\n";

    do {
        cout << "\n===== SMART EXPENSE TRACKER =====\n";
        cout << "1. Add Expense\n";
        cout << "2. View Expenses\n";
        cout << "3. Calculate Total\n";
        cout << "4. Exit\n";
        cout << "5. Delete Expense\n";
        cout << "6. Search Expense\n";
        cout << "7. Monthly Expense Report\n";
        cout << "8. Annual Expense Report\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {

            if (count < 100) {
                Expense e;

                cout << "\nSelect Category:\n";
                for (int i = 0; i < 5; i++)
                    cout << i + 1 << ". "
                         << categories[i] << endl;

                cout << "Enter category: ";
                cin >> e.category;

                if (e.category < 1 || e.category > 5) {
                    cout << "Invalid category!\n";
                    continue;
                }

                cout << "Enter amount: ";
                cin >> e.amount;

                if (e.amount <= 0) {
                    cout << "Invalid amount!\n";
                    continue;
                }

                cout << "Enter day: ";
                cin >> e.day;

                cout << "Enter month: ";
                cin >> e.month;

                cout << "Enter year: ";
                cin >> e.year;

                if (e.day < 1 || e.day > 31 ||
                    e.month < 1 || e.month > 12 ||
                    e.year < 2000) {
                    cout << "Invalid date!\n";
                    continue;
                }

                ofstream file("expenses.txt", ios::app);

                if (file.is_open()) {
                    file << e.category << " "
                         << e.amount << " "
                         << e.day << " "
                         << e.month << " "
                         << e.year << endl;

                    file.close();

                    expenses[count] = e;
                    count++;
                    total += e.amount;

                    cout << "Expense saved successfully!\n";
                }
                else {
                    cout << "Unable to save expense!\n";
                }
            }
            else {
                cout << "Expense limit reached!\n";
            }
        }

        else if (choice == 2) {

            cout << "\n===== YOUR EXPENSES =====\n";

            for (int i = 0; i < count; i++) {
                cout << i + 1 << ". "
                     << categories[expenses[i].category - 1]
                     << " - Rs. " << expenses[i].amount;

                if (expenses[i].day == 0) {
                    cout << " - Date not recorded";
                }
                else {
                    cout << " - "
                         << expenses[i].day << "/"
                         << expenses[i].month << "/"
                         << expenses[i].year;
                }

                cout << endl;
            }
        }

        else if (choice == 3) {
            cout << "Total Expense: Rs. "
                 << total << endl;
        }

        else if (choice == 5) {

            int number;

            cout << "Enter expense number to delete: ";
            cin >> number;

            if (number >= 1 && number <= count) {

                total -= expenses[number - 1].amount;

                for (int i = number - 1; i < count - 1; i++) {
                    expenses[i] = expenses[i + 1];
                }

                count--;

                ofstream file("expenses.txt");

                if (file.is_open()) {
                    for (int i = 0; i < count; i++) {
                        file << expenses[i].category << " "
                             << expenses[i].amount << " "
                             << expenses[i].day << " "
                             << expenses[i].month << " "
                             << expenses[i].year << endl;
                    }

                    file.close();
                    cout << "Expense deleted successfully!\n";
                }
                else {
                    cout << "Unable to update file!\n";
                }
            }
            else {
                cout << "Invalid expense number!\n";
            }
        }

        else if (choice == 6) {

            int searchCategory;
            bool found = false;

            cout << "\nSelect category:\n";

            for (int i = 0; i < 5; i++)
                cout << i + 1 << ". "
                     << categories[i] << endl;

            cout << "Enter category number: ";
            cin >> searchCategory;

            if (searchCategory >= 1 && searchCategory <= 5) {
                cout << "\n===== SEARCH RESULTS =====\n";

                for (int i = 0; i < count; i++) {
                    if (expenses[i].category == searchCategory) {
                        cout << categories[searchCategory - 1]
                             << " - Rs. "
                             << expenses[i].amount << endl;
                        found = true;
                    }
                }

                if (!found)
                    cout << "No expenses found!\n";
            }
            else {
                cout << "Invalid category!\n";
            }
        }

        else if (choice == 7) {

            int month, year;
            double monthlyTotal = 0;
            bool found = false;

            cout << "Enter month (1-12): ";
            cin >> month;

            cout << "Enter year: ";
            cin >> year;

            if (month < 1 || month > 12 || year < 2000) {
                cout << "Invalid month or year!\n";
                continue;
            }

            cout << "\n===== MONTHLY EXPENSE REPORT =====\n";

            for (int i = 0; i < count; i++) {

                if (expenses[i].month == month &&
                    expenses[i].year == year) {

                    cout << categories[expenses[i].category - 1]
                         << " - Rs. "
                         << expenses[i].amount << endl;

                    monthlyTotal += expenses[i].amount;
                    found = true;
                }
            }

            if (found) {
                cout << "Monthly Total: Rs. "
                     << monthlyTotal << endl;
            }
            else {
                cout << "No dated expenses found for this month.\n";
            }
        }

        else if (choice == 4) {
            cout << "Thank you for using Expense Tracker!\n";
        }
        else if (choice == 8) {

    int year;
    double annualTotal = 0;
    double categoryTotal[5] = {0, 0, 0, 0, 0};

    cout << "Enter year: ";
    cin >> year;

    cout << "\n===== ANNUAL EXPENSE REPORT =====\n";

    for (int i = 0; i < count; i++) {

        if (expenses[i].year == year) {

            annualTotal += expenses[i].amount;

            categoryTotal[expenses[i].category - 1]
                += expenses[i].amount;
        }
    }

    for (int i = 0; i < 5; i++) {
        cout << categories[i] << ": Rs. "
             << categoryTotal[i] << endl;
    }

    cout << "Annual Total: Rs. "
         << annualTotal << endl;
}

        else {
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}