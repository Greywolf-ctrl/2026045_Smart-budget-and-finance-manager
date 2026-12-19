#include "auth_expenses.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <limits>
#include <vector>


using namespace std;

static const string USERS_FILE = "users.txt";
static const string EXPENSES_FILE = "expenses.txt";

static void clearAuthInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Automatically fetches current YYYY-MM-DD date and month (1-12) via <ctime>

static void getCurrentDateInfo(string &dateStr, int &monthOut) {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    int year = 1900 + ltm->tm_year;
    int month = 1 + ltm->tm_mon;
    int day = ltm->tm_mday;

    string yearStr = to_string(year);

    string monthStr = to_string(month);
    if (month < 10) {
        monthStr = "0" + monthStr;
    }

    string dayStr = to_string(day);
    if (day < 10) {
        dayStr = "0" + dayStr;
    }

    dateStr = yearStr + "-" + monthStr + "-" + dayStr;
    monthOut = month;
}


static bool usernameExists(const string &targetUser) {
    ifstream inFile(USERS_FILE);
    if (!inFile.is_open()) return false;

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        size_t sep = line.find('|');
        if (sep != string::npos) {
            string existingUser = line.substr(0, sep);
            if (existingUser == targetUser) {
                inFile.close();
                return true;
            }
        }
    }
    inFile.close();
    return false;
}

// Rewrites expenses.txt for the logged-in user while preserving other users' records
static void syncUserExpensesToFile(const string &loggedInUser,
                                   const double amounts[],
                                   const string categories[],
                                   const int months[],
                                   const string dates[],
                                   int expenseCount) {
    vector<string> otherUserLines;
    ifstream inFile(EXPENSES_FILE);
    if (inFile.is_open()) {
        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;
            size_t sep = line.find('|');
            if (sep != string::npos) {
                string fileUser = line.substr(0, sep);
                if (fileUser != loggedInUser) {
                    otherUserLines.push_back(line);
                }
            }
        }
        inFile.close();
    }

    ofstream outFile(EXPENSES_FILE);
    if (!outFile.is_open()) {
        cout << "[Error] Unable to write to " << EXPENSES_FILE << ".\n";
        return;
    }

    for (size_t i = 0; i < otherUserLines.size(); i++) {
        outFile << otherUserLines[i] << "\n";
    }

    for (int i = 0; i < expenseCount; i++) {
        outFile << loggedInUser << "|"
                << fixed << setprecision(2) << amounts[i] << "|"
                << categories[i] << "|"
                << months[i] << "|"
                << dates[i] << "\n";
    }

    outFile.close();
}

void registerStudent() {
    string username, password;
    int accountType = 1;
    double budget = 0.0;

    cout << "\n--- Register New Account ---\n";
    cout << "Enter username (no spaces or '|'): ";
    getline(cin >> ws, username);

    if (username.empty() || username.find('|') != string::npos || username.find(' ') != string::npos) {
        cout << "[Invalid] Username cannot be empty or contain spaces or '|'.\n";
        return;
    }

    if (usernameExists(username)) {
        cout << "[Error] Username '" << username << "' already exists. Choose another.\n";
        return;
    }

    cout << "Enter password (no '|'): ";
    getline(cin >> ws, password);
    if (password.empty() || password.find('|') != string::npos) {
        cout << "[Invalid] Password cannot be empty or contain '|'.\n";
        return;
    }

    cout << "Select Account Type (1 = University Student, 2 = Normal User): ";
    while (!(cin >> accountType) || (accountType != 1 && accountType != 2)) {
        cout << "[Invalid] Enter 1 for Student or 2 for Normal User: ";
        clearAuthInputBuffer();
    }

    cout << "Set your Monthly Budget limit (PKR): ";
    while (!(cin >> budget) || budget <= 0.0) {
        cout << "[Invalid] Enter a positive budget amount: ";
        clearAuthInputBuffer();
    }

    int isStudentFlag = (accountType == 1) ? 1 : 0;

    ofstream outFile(USERS_FILE, ios::app);
    if (!outFile.is_open()) {
        cout << "[Error] Could not open " << USERS_FILE << " for saving.\n";
        return;
    }

    outFile << username << "|"
            << password << "|"
            << isStudentFlag << "|"
            << fixed << setprecision(2) << budget << "\n";
    outFile.close();

    cout << "[Success] Account created for '" << username << "' ("
         << (isStudentFlag == 1 ? "Student" : "Normal User") << "). You can now log in.\n";
}

bool loginStudent(string &loggedInUser,
                  double &monthlyBudget,
                  bool &isStudent,
                  double amounts[],
                  string categories[],
                  int months[],
                  string dates[],
                  int &expenseCount,
                  double &runningTotal) {
    ifstream inFile(USERS_FILE);
    if (!inFile.is_open()) {
        cout << "\n[Info] No registered accounts found. Please register first.\n";
        return false;
    }

    string username, password;
    cout << "\n--- User Login ---\n";
    cout << "Username: ";
    getline(cin >> ws, username);
    cout << "Password: ";
    getline(cin >> ws, password);

    string line;
    bool authenticated = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string fileUser, filePass, studentFlagStr, budgetStr;

        if (getline(ss, fileUser, '|') &&
            getline(ss, filePass, '|') &&
            getline(ss, studentFlagStr, '|') &&
            getline(ss, budgetStr)) {
            if (fileUser == username && filePass == password) {
                loggedInUser = fileUser;
                isStudent = (studentFlagStr == "1");
                monthlyBudget = stod(budgetStr);
                authenticated = true;
                break;
            }
        }
    }
    inFile.close();

    if (!authenticated) {
        cout << "[Error] Invalid username or password.\n";
        return false;
    }

    // Load this user's saved expenses into the 1D parallel arrays
    expenseCount = 0;
    runningTotal = 0.0;

    ifstream expFile(EXPENSES_FILE);
    if (expFile.is_open()) {
        while (getline(expFile, line) && expenseCount < MAX_EXPENSES) {
            if (line.empty()) continue;
            stringstream ss(line);
            string expUser, amtStr, catStr, monthStr, dateStr;

            if (getline(ss, expUser, '|') &&
                getline(ss, amtStr, '|') &&
                getline(ss, catStr, '|') &&
                getline(ss, monthStr, '|') &&
                getline(ss, dateStr)) {
                if (expUser == loggedInUser) {
                    try {
                        double amt = stod(amtStr);
                        int mon = stoi(monthStr);
                        amounts[expenseCount] = amt;
                        categories[expenseCount] = catStr;
                        months[expenseCount] = mon;
                        dates[expenseCount] = dateStr;
                        runningTotal += amt;
                        expenseCount++;
                    } catch (...) {
                        continue;
                    }
                }
            }
        }
        expFile.close();
    }

    cout << "\n[Success] Welcome back, " << loggedInUser << "! Loaded "
         << expenseCount << " expense record(s).\n";
    return true;
}

void addExpense(const string &loggedInUser,
                double amounts[],
                string categories[],
                int months[],
                string dates[],
                int &expenseCount,
                double &runningTotal,
                double monthlyBudget) {
    if (expenseCount >= MAX_EXPENSES) {
        cout << "[Error] Expense storage limit (" << MAX_EXPENSES << ") reached.\n";
        return;
    }

    string category;
    double amount = 0.0;

    cout << "\n--- Add New Expense ---\n";
    cout << "Enter category (e.g., Food, Transport, Books, Utilities): ";
    getline(cin >> ws, category);

    if (category.empty() || category.find('|') != string::npos) {
        cout << "[Invalid] Category cannot be empty or contain '|'.\n";
        return;
    }

    cout << "Enter amount (PKR): ";
    while (!(cin >> amount) || amount <= 0.0) {
        cout << "[Invalid] Enter a positive expense amount: ";
        clearAuthInputBuffer();
    }

    string currentDate;
    int currentMonth = 1;
    getCurrentDateInfo(currentDate, currentMonth);

    amounts[expenseCount] = amount;
    categories[expenseCount] = category;
    months[expenseCount] = currentMonth;
    dates[expenseCount] = currentDate;
    expenseCount++;
    runningTotal += amount;

    syncUserExpensesToFile(loggedInUser, amounts, categories, months, dates, expenseCount);

    cout << "[Success] Added PKR " << fixed << setprecision(2) << amount
         << " under '" << category << "' on " << currentDate << ".\n";

    double *budgetPtr = getBudgetPointer(monthlyBudget);
    checkBudgetAlerts(budgetPtr, runningTotal);
}

void viewExpenses(const double amounts[],
                  const string categories[],
                  const int months[],
                  const string dates[],
                  int expenseCount) {
    if (expenseCount == 0) {
        cout << "\n[Info] No expenses recorded yet.\n";
        return;
    }

    double total = 0.0;
    cout << "\n==================================================================\n";
    cout << left << setw(6) << "No."
         << setw(14) << "Date"
         << setw(8) << "Month"
         << setw(22) << "Category"
         << right << setw(14) << "Amount (PKR)" << "\n";
    cout << "------------------------------------------------------------------\n";

    for (int i = 0; i < expenseCount; i++) {
        cout << left << setw(6) << (i + 1)
             << setw(14) << dates[i]
             << setw(8) << months[i]
             << setw(22) << categories[i]
             << right << setw(14) << fixed << setprecision(2) << amounts[i] << "\n";
        total += amounts[i];
    }

    cout << "------------------------------------------------------------------\n";
    cout << left << setw(50) << "TOTAL RECORDED EXPENSES:"
         << right << setw(14) << fixed << setprecision(2) << total << "\n";
    cout << "==================================================================\n";
}

void editExpense(const string &loggedInUser,
                 double amounts[],
                 string categories[],
                 int months[],
                 string dates[],
                 int expenseCount,
                 double &runningTotal,
                 double monthlyBudget) {
    if (expenseCount == 0) {
        cout << "\n[Info] No expenses available to edit.\n";
        return;
    }

    viewExpenses(amounts, categories, months, dates, expenseCount);

    int choice = 0;
    cout << "Enter expense number to edit (1 to " << expenseCount << "): ";
    while (!(cin >> choice) || choice < 1 || choice > expenseCount) {
        cout << "[Invalid] Enter a valid number (1 to " << expenseCount << "): ";
        clearAuthInputBuffer();
    }

    int idx = choice - 1;
    string newCategory;
    double newAmount = 0.0;

    cout << "Current Category: " << categories[idx] << "\n";
    cout << "Enter new category: ";
    getline(cin >> ws, newCategory);
    if (newCategory.empty() || newCategory.find('|') != string::npos) {
        cout << "[Invalid] Category cannot be empty or contain '|'. Edit cancelled.\n";
        return;
    }

    cout << "Current Amount: PKR " << fixed << setprecision(2) << amounts[idx] << "\n";
    cout << "Enter new amount (PKR): ";
    while (!(cin >> newAmount) || newAmount <= 0.0) {
        cout << "[Invalid] Enter a positive amount: ";
        clearAuthInputBuffer();
    }

    runningTotal = runningTotal - amounts[idx] + newAmount;
    categories[idx] = newCategory;
    amounts[idx] = newAmount;

    syncUserExpensesToFile(loggedInUser, amounts, categories, months, dates, expenseCount);
    cout << "[Success] Expense #" << choice << " updated.\n";

    double *budgetPtr = getBudgetPointer(monthlyBudget);
    checkBudgetAlerts(budgetPtr, runningTotal);
}

void deleteExpense(const string &loggedInUser,
                   double amounts[],
                   string categories[],
                   int months[],
                   string dates[],
                   int &expenseCount,
                   double &runningTotal,
                   double monthlyBudget) {
    if (expenseCount == 0) {
        cout << "\n[Info] No expenses available to delete.\n";
        return;
    }

    viewExpenses(amounts, categories, months, dates, expenseCount);

    int choice = 0;
    cout << "Enter expense number to delete (1 to " << expenseCount << "): ";
    while (!(cin >> choice) || choice < 1 || choice > expenseCount) {
        cout << "[Invalid] Enter a valid number (1 to " << expenseCount << "): ";
        clearAuthInputBuffer();
    }

    int idx = choice - 1;
    runningTotal -= amounts[idx];
    if (runningTotal < 0.0) runningTotal = 0.0;

    for (int i = idx; i < expenseCount - 1; i++) {
        amounts[i] = amounts[i + 1];
        categories[i] = categories[i + 1];
        months[i] = months[i + 1];
        dates[i] = dates[i + 1];
    }
    expenseCount--;

    syncUserExpensesToFile(loggedInUser, amounts, categories, months, dates, expenseCount);
    cout << "[Success] Expense #" << choice << " deleted.\n";

    double *budgetPtr = getBudgetPointer(monthlyBudget);
    checkBudgetAlerts(budgetPtr, runningTotal);
}

double* getBudgetPointer(double &monthlyBudget) {
    return &monthlyBudget;
}

void checkBudgetAlerts(const double *budgetPtr, double runningTotal) {
    if (budgetPtr == nullptr || *budgetPtr <= 0.0) {
        cout << "[Info] No valid monthly budget set.\n";
        return;
    }

    double limit = *budgetPtr;
    double remaining = limit - runningTotal;
    double percentUsed = (runningTotal / limit) * 100.0;

    cout << "\n--------------------------------------------\n";
    cout << "  BUDGET STATUS\n";
    cout << "--------------------------------------------\n";
    cout << "Monthly Budget Limit : PKR " << fixed << setprecision(2) << limit << "\n";
    cout << "Total Spent So Far   : PKR " << fixed << setprecision(2) << runningTotal << "\n";
    cout << "Budget Utilization   : " << fixed << setprecision(1) << percentUsed << "%\n";

    if (runningTotal > limit) {
        cout << "[ALERT] Budget exceeded by PKR " << fixed << setprecision(2)
             << (runningTotal - limit) << "!\n";
    } else if (percentUsed >= 80.0) {
        cout << "[WARNING] You have used over 80% of your budget. Remaining: PKR "
             << fixed << setprecision(2) << remaining << "\n";
    } else {
        cout << "[OK] Within budget. Remaining balance: PKR "
             << fixed << setprecision(2) << remaining << "\n";
    }
    cout << "--------------------------------------------\n";
}
