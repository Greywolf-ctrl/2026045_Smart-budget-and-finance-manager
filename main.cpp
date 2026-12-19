#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include "auth_expenses.h"
#include "mess.h"
#include "report.h"
using namespace std;

static void clearMainInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int extractYearFromDate(const string &dateStr, int fallbackYear) {
    if (dateStr.size() >= 4) {
        try {
            return stoi(dateStr.substr(0, 4));
        } catch (...) {
            return fallbackYear;
        }
    }
    return fallbackYear;
}

int main() {
    // Initializing
    Textfiles();

    string loggedInUser = "";
    double monthlyBudget = 0.0;
    double runningTotal = 0.0;
    bool isStudent = true;

    // 1D Parallel Arrays 
    double amounts[MAX_EXPENSES];
    string categories[MAX_EXPENSES];
    int months[MAX_EXPENSES];
    string dates[MAX_EXPENSES];
    int expenseCount = 0;

    bool isLoggedIn = false;
    int authChoice = 0;
    

    // 1: UNAUTHENTICATED MENU
    while (!isLoggedIn) {
        cout << "\n============================================\n";
        cout << "  PERSONAL FINANCE & MESS MANAGEMENT SYSTEM \n";
        cout << "============================================\n";
        cout << "1. Register Account\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> authChoice)) {
            cout << "[Invalid] Enter 1, 2, or 3.\n";
            clearMainInputBuffer();
            continue;
        }

        switch (authChoice) {
            case 1:
                registerStudent();
                break;
            case 2:
                isLoggedIn = loginStudent(loggedInUser, monthlyBudget, isStudent,
                                          amounts, categories, months, dates,
                                          expenseCount, runningTotal);
                break;
            case 3:
                cout << "Exiting program.\n";
                return 0;
            default:
                cout << "[Invalid] Choose 1, 2, or 3.\n";
        }
    }

    // 2: AUTHENTICATED DASHBOARD
    int menuChoice = -1;
    do {
        cout << "\n============================================\n";
        cout << "  DASHBOARD: " << loggedInUser
             << (isStudent ? " [Student]" : " [Normal User]") << "\n";
        cout << "============================================\n";
        cout << "1. Add Expense\n";
        cout << "2. View Expenses\n";
        cout << "3. Edit Expense\n";
        cout << "4. Delete Expense\n";
        cout << "5. Check Current Budget Status\n";
        if (isStudent) {
            cout << "6. Log Daily Mess Attendance & Bill\n";
            cout << "7. View Monthly Mess Bill & Attendance Summary\n";
            cout << "8. Generate Monthly Analytics Report\n";
            cout << "9. Category Spending Total\n";
        } else {
            cout << "6. Generate Monthly Analytics Report\n";
            cout << "7. Category Spending Total\n";
        }

        cout << "0. Logout & Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> menuChoice)) {
            cout << "[Invalid] Enter a valid menu number.\n";
            clearMainInputBuffer();
            menuChoice = -1;
            continue;
        }
        int routedChoice = menuChoice;
        if (!isStudent) {
            if (menuChoice == 6) {
                routedChoice = 8;
            } else if (menuChoice == 7) {
                routedChoice = 9;
            } else if (menuChoice == 8 || menuChoice == 9) {
                routedChoice = -1;
            }
        }

        switch (routedChoice) {
            case 1:
                addExpense(loggedInUser, amounts, categories, months, dates,
                           expenseCount, runningTotal, monthlyBudget);
                break;

            case 2:
                viewExpenses(amounts, categories, months, dates, expenseCount);
                break;

            case 3:
                editExpense(loggedInUser, amounts, categories, months, dates,
                            expenseCount, runningTotal, monthlyBudget);
                break;

            case 4:
                deleteExpense(loggedInUser, amounts, categories, months, dates,
                              expenseCount, runningTotal, monthlyBudget);
                break;

            case 5: {
                double *budgetPtr = getBudgetPointer(monthlyBudget);
                checkBudgetAlerts(budgetPtr, runningTotal);
                break;
            }

            case 6: {
                if (!isStudent) {
                    cout << "[Invalid] Mess features are only available for Student accounts.\n";
                    break;
                }

                double dailyBills[31] = {0.0};
                int day = 1, month = 1, year = 2026;
                date(day, month, year);

                int breakfastRate = 0, lunchRate = 0, dinnerRate = 0;
                cout << "\n--- Daily Mess Entry (" << day << "/" << month << "/" << year << ") ---\n";
                cout << "Enter Breakfast rate (PKR): ";
                while (!(cin >> breakfastRate) || breakfastRate < 0) {
                    cout << "[Invalid] Enter a non-negative rate: ";
                    clearMainInputBuffer();
                }
                cout << "Enter Lunch rate (PKR): ";
                while (!(cin >> lunchRate) || lunchRate < 0) {
                    cout << "[Invalid] Enter a non-negative rate: ";
                    clearMainInputBuffer();
                }
                cout << "Enter Dinner rate (PKR): ";
                while (!(cin >> dinnerRate) || dinnerRate < 0) {
                    cout << "[Invalid] Enter a non-negative rate: ";
                    clearMainInputBuffer();
                }

                double todayCharge = messCalc(dailyBills, breakfastRate, lunchRate, dinnerRate,
                                              day, month, year);
                if (todayCharge >= 0.0) {
                    cout << "[Success] Today's mess charge recorded: PKR "
                         << fixed << setprecision(2) << todayCharge << "\n";
                }
                break;
            }

            case 7: {
                if (!isStudent) {
                    cout << "[Invalid] Mess features are only available for Student accounts.\n";
                    break;
                }

                int curDay = 1, targetMonth = 1, targetYear = 2026;
                date(curDay, targetMonth, targetYear);

                cout << "\n--- Monthly Mess Bill & Attendance Summary ---\n";
                cout << "Enter month (1-12): ";
                while (!(cin >> targetMonth) || targetMonth < 1 || targetMonth > 12) {
                    cout << "[Invalid] Enter month (1 to 12): ";
                    clearMainInputBuffer();
                }
                cout << "Enter year (e.g., 2026): ";
                while (!(cin >> targetYear) || targetYear < 2000 || targetYear > 2100) {
                    cout << "[Invalid] Enter a valid year: ";
                    clearMainInputBuffer();
                }

                int absentLunchDinner = 0, absentbreakfast = 0, presentDays = 0, absentCount = 0,absentDinner=0;
                int status =absentCounter(absentLunchDinner,
                  
                  presentDays,
                  absentCount,
                  absentbreakfast,
                  absentDinner,
                  targetMonth,
                  targetYear);
                double totalMessBill = messBill(curDay, targetMonth, targetYear);

                if (status == -1 || totalMessBill < 0.0) {
                    cout << "[Error] Could not read mess records.\n";
                } else {
                    cout << "\n--------------------------------------------\n";
                    cout << "  MESS SUMMARY FOR " << targetMonth << "/" << targetYear << "\n";
                    cout << "--------------------------------------------\n";
                    cout << "Present (All Meals)     : " << presentDays << " day(s)\n";
                    cout << "Absent (Breakfast Only) : " << absentbreakfast << " day(s)\n";
                    cout << "Absent (Lunch + Dinner) : " << absentLunchDinner << " day(s)\n";
                    cout << "Full Day Absent         : " << absentCount << " day(s)\n";
                    cout << "--------------------------------------------\n";
                    cout << "Total Monthly Mess Bill : PKR " << fixed << setprecision(2)
                         << totalMessBill << "\n";
                    cout << "--------------------------------------------\n";
                }
                break;
            }

            case 8: {
                if (expenseCount == 0) {
                    cout << "\n[Info] No expenses recorded yet to generate a report.\n";
                    break;
                }

                int curDay = 1, targetMonth = 1, targetYear = 2026;
                date(curDay, targetMonth, targetYear);

                cout << "\n--- Generate Monthly Financial Report ---\n";
                cout << "Enter report month (1-12): ";
                while (!(cin >> targetMonth) || targetMonth < 1 || targetMonth > 12) {
                    cout << "[Invalid] Enter month (1 to 12): ";
                    clearMainInputBuffer();
                }
                cout << "Enter report year (e.g., 2026): ";
                while (!(cin >> targetYear) || targetYear < 2000 || targetYear > 2100) {
                    cout << "[Invalid] Enter a valid year: ";
                    clearMainInputBuffer();
                }

                // 1. Build 2D Category x Month table across all recorded expenses
                vector<string> uniqueCategories = getUniqueCategories(categories, expenseCount);
                double reportTable[MAX_EXPENSES][12] = {0.0};

                for (int i = 0; i < expenseCount; i++) {
                    int mIdx = months[i] - 1;
                    if (mIdx < 0 || mIdx >= 12) continue;

                    for (int r = 0; r < (int)uniqueCategories.size(); r++) {
                        if (uniqueCategories[r] == categories[i]) {
                            reportTable[r][mIdx] += amounts[i];
                            break;
                        }
                    }
                }

                // 2. Filter expenses for the selected month & year
                double monthAmounts[MAX_EXPENSES];
                string monthCategories[MAX_EXPENSES];
                int monthCount = 0;
                int skippedCount = 0;

                for (int i = 0; i < expenseCount; i++) {
                    int recYear = extractYearFromDate(dates[i], targetYear);
                    if (months[i] == targetMonth && recYear == targetYear) {
                        monthAmounts[monthCount] = amounts[i];
                        monthCategories[monthCount] = categories[i];
                        monthCount++;
                    } else {
                        skippedCount++;
                    }
                }

                // 3. Generate report & sorted category breakdown 
                Report rep = makeReport(monthAmounts, monthCount, skippedCount);
                vector<pair<string, double> > sortedTypes =
                    getSortedTypes(monthAmounts, monthCategories, monthCount);

                cout << "\n";
                printMonthlyReport(cout, targetMonth, targetYear, rep,
                                   sortedTypes, uniqueCategories, reportTable);

                ofstream reportOut("monthly_report.txt");
                if (reportOut.is_open()) {
                    printMonthlyReport(reportOut, targetMonth, targetYear, rep,
                                       sortedTypes, uniqueCategories, reportTable);
                    reportOut.close();
                    cout << "\n[Saved] Report also exported to monthly_report.txt.\n";
                } else {
                    cout << "\n[Error] Could not write to monthly_report.txt.\n";
                }
                break;
            }

            case 9: {
                if (expenseCount == 0) {
                    cout << "\n[Info] No expenses recorded yet.\n";
                    break;
                }
                clearMainInputBuffer();
                string targetCategory;
                cout << "Enter category name to calculate recursively: ";
                getline(cin, targetCategory);

                double categoryTotal = recursiveCategoryTotal(amounts, categories,
                                                              expenseCount, targetCategory);
                double allTimeTotal = recursiveTotal(amounts, expenseCount);
                cout << "[Success] Total in '" << targetCategory << "': PKR "
                     << fixed << setprecision(2) << categoryTotal
                     << " (All-Time Total: PKR " << allTimeTotal << ")\n";
                break;
            }

            case 0:
                cout << "Logging out " << loggedInUser << ". Goodbye!\n";
                break;

            default:
                cout << "[Invalid] Enter a valid menu option.\n";
        }
    } while (menuChoice != 0);

    return 0;
}
