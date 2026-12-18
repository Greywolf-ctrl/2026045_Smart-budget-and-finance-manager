#pragma once 
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Report {
    double total = 0.0;
    int count = 0;
    int skipped = 0;
};

double recursiveTotal(double amounts[], int n);

double recursiveCategoryTotal(double amounts[],
                              std::string categories[],
                              int n,
                              const std::string& targetCategory);

std::vector<std::string> getUniqueCategories(std::string categories[], int expenseCount);

std::vector<std::pair<std::string, double>> getSortedTypes(double amounts[],
                                                           std::string categories[],
                                                           int expenseCount);

Report makeReport(double amounts[], int expenseCount, int skippedCount);

void printMonthlyAnalytics(std::ostream& out,
                           const std::vector<std::string>& uniqueCategories,
                           double reportTable[][12]);

void printMonthlyReport(std::ostream& out,
                        int targetMonth,
                        int targetYear,
                        const Report& report,
                        const std::vector<std::pair<std::string, double>>& sortedTypes,
                        const std::vector<std::string>& uniqueCategories,
                        double reportTable[][12]);
