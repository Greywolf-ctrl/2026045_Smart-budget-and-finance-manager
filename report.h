#ifndef REPORT_H
#define REPORT_H

#include <iostream>
#include <string>
#include <vector>

// holds the numbers of one monthly report
struct Report {
    double total = 0.0;
    int count = 0;
    int skipped = 0;
};

// finds the total of ALL amounts using recursion
double recursiveTotal(double amounts[], int n);

// finds the total of ONE category using recursion
double recursiveCategoryTotal(double amounts[], std::string categories[],
                              int n, const std::string& targetCategory);

// makes a list of categories without repeating any
std::vector<std::string> getUniqueCategories(std::string categories[], int expenseCount);

// makes (category, total) pairs and sorts them from biggest to smallest
std::vector<std::pair<std::string, double> > getSortedTypes(double amounts[],
                                                            std::string categories[],
                                                            int expenseCount);

// fills the report, the total comes from recursion
Report makeReport(double amounts[], int expenseCount, int skippedCount);

// prints the category by month table
void printMonthlyAnalytics(std::ostream& out,
                           const std::vector<std::string>& uniqueCategories,
                           double reportTable[][12]);

// prints the report for one month
void printMonthlyReport(std::ostream& out,
                        int targetMonth,
                        int targetYear,
                        const Report& report,
                        const std::vector<std::pair<std::string, double> >& sortedTypes,
                        const std::vector<std::string>& uniqueCategories,
                        double reportTable[][12]);

#endif