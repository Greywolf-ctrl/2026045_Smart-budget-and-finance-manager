#ifndef AUTH_EXPENSES_H
#define AUTH_EXPENSES_H

#include <string>

const int MAX_EXPENSES = 1000;

// Account registration and login (loads user expenses into 1D parallel arrays)
void registerStudent();

bool loginStudent(string &loggedInUser,
                  double &monthlyBudget,
                  bool &isStudent,
                  double amounts[],
                  string categories[],
                  int months[],
                  string dates[],
                  int &expenseCount,
                  double &runningTotal);

// Expense CRUD operations synced with expenses.txt
void addExpense(const string &loggedInUser,
                double amounts[],
                string categories[],
                int months[],
                string dates[],
                int &expenseCount,
                double &runningTotal,
                double monthlyBudget);

void viewExpenses(const double amounts[],
                  const string categories[],
                  const int months[],
                  const string dates[],
                  int expenseCount);

void editExpense(const string &loggedInUser,
                 double amounts[],
                 string categories[],
                 int months[],
                 string dates[],
                 int expenseCount,
                 double &runningTotal,
                 double monthlyBudget);

void deleteExpense(const string &loggedInUser,
                   double amounts[],
                   string categories[],
                   int months[],
                   string dates[],
                   int &expenseCount,
                   double &runningTotal,
                   double monthlyBudget);

// Pointer-based monthly budget lookup and alert checks
double* getBudgetPointer(double &monthlyBudget);

void checkBudgetAlerts(const double *budgetPtr, double runningTotal);

#endif