#pragma once

#include <string>

void Textfiles();

void saveBill(const int choice,
              double *dailyBills,
              const int breakfastRate,
              const int lunchRate,
              const int dinnerRate,
              const int day,
              const int month,
              const int year);

void absentReg(const int choice,
               const int day,
               const int month,
               const int year);

void date(int &day, int &month, int &year);

double messCalc(double *dailyBills,
                int const breakfastRate,
                int const lunchRate,
                int const dinnerRate,
                int const day,
                int const month,
                int const year);

int absentCounter(int &absentLunchDinner,
                 
                  int &presentDays,
                  int &absentCount,
                  int &absentbreakfast,
                  int &absentDinner,
                  const int targetMonth,
                  const int targetYear);

bool alreadyEntered(int day, int month, int year);

double messBill(int const day,
                const int targetMonth,
                const int targetYear);