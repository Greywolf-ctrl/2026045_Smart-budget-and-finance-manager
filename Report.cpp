#include "report.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

// finds the total of ALL amounts using recursion
double recursiveTotal(double amounts[], int n) {
    if (n <= 0) {
        return 0.0;
    }
    return amounts[n - 1] + recursiveTotal(amounts, n - 1);
}

// finds the total of ONE category using recursion
double recursiveCategoryTotal(double amounts[], string categories[],
                              int n, const string& targetCategory) {
    if (n <= 0) {
        return 0.0;
    }

    double currentAmount = 0.0;
    if (categories[n - 1] == targetCategory) {
        currentAmount = amounts[n - 1];
    }

    return currentAmount + recursiveCategoryTotal(amounts, categories, n - 1, targetCategory);
}

// makes a list of categories without repeating any
vector<string> getUniqueCategories(string categories[], int expenseCount) {
    vector<string> uniqueCategories;

    for (int i = 0; i < expenseCount; i++) {
        bool found = false;
        for (int j = 0; j < (int)uniqueCategories.size(); j++) {
            if (uniqueCategories[j] == categories[i]) {
                found = true;
            }
        }
        if (found == false) {
            uniqueCategories.push_back(categories[i]);
        }
    }
    return uniqueCategories;
}

// makes (category, total) pairs, every total is found with recursion
// then sorts them from biggest to smallest (bubble sort, no algorithm header)
vector<pair<string, double> > getSortedTypes(double amounts[], string categories[],
                                             int expenseCount) {
    vector<string> uniqueCategories = getUniqueCategories(categories, expenseCount);
    vector<pair<string, double> > sortedTypes;

    for (int i = 0; i < (int)uniqueCategories.size(); i++) {
        double categoryTotal = recursiveCategoryTotal(amounts, categories, expenseCount,
                                                      uniqueCategories[i]);
        sortedTypes.push_back(make_pair(uniqueCategories[i], categoryTotal));
    }

    for (int i = 0; i < (int)sortedTypes.size() - 1; i++) {
        for (int j = 0; j < (int)sortedTypes.size() - 1 - i; j++) {
            if (sortedTypes[j].second < sortedTypes[j + 1].second) {
                pair<string, double> temp = sortedTypes[j];
                sortedTypes[j] = sortedTypes[j + 1];
                sortedTypes[j + 1] = temp;
            }
        }
    }
    return sortedTypes;
}

// fills the report, the total comes from recursion
Report makeReport(double amounts[], int expenseCount, int skippedCount) {
    Report report;
    report.count = expenseCount;
    report.skipped = skippedCount;
    report.total = recursiveTotal(amounts, expenseCount);
    return report;
}

// prints the category by month table
void printMonthlyAnalytics(ostream& out,
                           const vector<string>& uniqueCategories,
                           double reportTable[][12]) {
    string monthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                             "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

    out << "\n===== CATEGORY-BY-MONTH ANALYTICS (all recorded years combined) =====\n";

    if (uniqueCategories.empty()) {
        out << "No valid expense records available.\n";
        return;
    }

    out << left << setw(16) << "Category";
    for (int m = 0; m < 12; m++) {
        out << right << setw(10) << monthNames[m];
    }
    out << "\n" << string(136, '-') << "\n";

    for (int r = 0; r < (int)uniqueCategories.size(); r++) {
        out << left << setw(16) << uniqueCategories[r];
        for (int m = 0; m < 12; m++) {
            out << right << setw(10) << reportTable[r][m];
        }
        out << "\n";
    }
}

// prints the report for one month
void printMonthlyReport(ostream& out,
                        int targetMonth,
                        int targetYear,
                        const Report& report,
                        const vector<pair<string, double> >& sortedTypes,
                        const vector<string>& uniqueCategories,
                        double reportTable[][12]) {
    out << fixed << setprecision(2);
    out << "===== EXPENSE REPORT FOR " << targetMonth << "/" << targetYear << " =====\n";

    if (report.count == 0) {
        out << "No expenses found for this month.\n";
    } else {
        out << left << setw(18) << "Category"
            << right << setw(14) << "Total"
            << setw(12) << "Share" << "\n";
        out << string(44, '-') << "\n";

        for (int i = 0; i < (int)sortedTypes.size(); i++) {
            double sharePercent = 0.0;
            if (report.total > 0.0) {
                sharePercent = sortedTypes[i].second * 100.0 / report.total;
            }
            out << left << setw(18) << sortedTypes[i].first
                << right << setw(14) << sortedTypes[i].second
                << setw(11) << sharePercent << "%\n";
        }

        out << string(44, '-') << "\n";
        out << left << setw(18) << "TOTAL"
            << right << setw(14) << report.total << "\n";
        out << "Number of expenses: " << report.count << "\n";
    }

    if (report.skipped > 0) {
        out << "Skipped records: " << report.skipped << "\n";
    }

    printMonthlyAnalytics(out, uniqueCategories, reportTable);
}
