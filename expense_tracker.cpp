#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Expense {
    string name, category;
    double amount;
};

vector<Expense> expenses;

double getAmount() {
    double amount;
    while (true) {
        cout << "Enter amount: Rs. ";
        if (cin >> amount && amount > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            return amount;
        }
        cout << "Invalid amount! Enter a positive number.\\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
    }
}

void addExpense() {
    Expense e;
    cout << "Enter expense name: ";
    getline(cin, e.name);
    cout << "Enter category: ";
    getline(cin, e.category);
    e.amount = getAmount();
    expenses.push_back(e);
    cout << "Expense added successfully!\\n";
}

void listExpenses() {
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\\n";
        return;
    }
    cout << "\\n--- Expense List ---\\n";
    cout << left << setw(20) << "Name" << setw(15)
         << "Category" << "Amount\\n";
    cout << "--------------------------------------\\n";
    for (const Expense &e : expenses) {
        cout << left << setw(20) << e.name << setw(15)
             << e.category << "Rs. " << fixed << setprecision(2)
             << e.amount << '\\n';
    }
}

void categoryTotal() {
    if (expenses.empty()) {
        cout << "No expenses recorded yet.\\n";
        return;
    }
    string category;
    double total = 0;
    cout << "Enter category to search: ";
    getline(cin, category);
    for (const Expense &e : expenses)
        if (e.category == category) total += e.amount;
    cout << "Total for " << category << ": Rs. "
         << fixed << setprecision(2) << total << '\\n';
}

void overallTotal() {
    double total = 0;
    for (const Expense &e : expenses) total += e.amount;
    cout << "Overall expense: Rs. " << fixed
         << setprecision(2) << total << '\\n';
}

int main() {
    int choice;
    while (true) {
        cout << "\\n===== EXPENSE TRACKER =====\\n"
             << "1. Add Expense\\n2. List Expenses\\n"
             << "3. Category Total\\n4. Overall Total\\n"
             << "5. Exit\\nEnter choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a menu number.\\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\\n');
        switch (choice) {
            case 1: addExpense(); break;
            case 2: listExpenses(); break;
            case 3: categoryTotal(); break;
            case 4: overallTotal(); break;
            case 5:
                cout << "Thank you for using Expense Tracker!\\n";
                return 0;
            default: cout << "Invalid choice! Select 1-5.\\n";
        }
    }
}
