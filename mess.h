#pragma once

void Textfiles();

void saveBill(const int choice, double *bill, const int breakfast, const int lunch,
              const int Dinner, const int day, const int month, const int year);

void absentReg(const int choice, const int day, const int month, const int year);

void date(int &day, int &month, int &year);

double messCalc(double *bill, const int breakfast, const int lunch, const int Dinner,
                const int day, const int month, const int year);

int absentCounter(int &absentLDinner, int &absentBfast, int &present, int &absentcount,
                  const int month, const int year);

double messBill(const int day, const int month, const int year);
