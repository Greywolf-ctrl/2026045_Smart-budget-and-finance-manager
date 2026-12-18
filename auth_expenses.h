#ifndef AUTH_EXPENSES_H
#define AUTH_EXPENSES_H

#include <string>

const int MAX_EXPENSES = 1000;

// Account registration and login (loads user expenses into 1D parallel arrays)
void registerStudent();

bool loginStudent(std::string &loggedInUser,
                  double &monthlyBudget,
                  bool &isStudent,
                  double amounts[],
                  std::string categories[],
                  int months[],
                  std::string dates[],
                  int &expenseCount,
                  double &runningTotal);

// Expense CRUD operations synced with expenses.txt
void addExpense(const std::string &loggedInUser,
                double amounts[],
                std::string categories[],
                int months[],
                std::string dates[],
                int &expenseCount,
                double &runningTotal,
                double monthlyBudget);

void viewExpenses(const double amounts[],
                  const std::string categories[],
                  const int months[],
                  const std::string dates[],
                  int expenseCount);

void editExpense(const std::string &loggedInUser,
                 double amounts[],
                 std::string categories[],
                 int months[],
                 std::string dates[],
                 int expenseCount,
                 double &runningTotal,
                 double monthlyBudget);

void deleteExpense(const std::string &loggedInUser,
                   double amounts[],
                   std::string categories[],
                   int months[],
                   std::string dates[],
                   int &expenseCount,
                   double &runningTotal,
                   double monthlyBudget);

// Pointer-based monthly budget lookup and alert checks
double* getBudgetPointer(double &monthlyBudget);

void checkBudgetAlerts(const double *budgetPtr, double runningTotal);

#endif