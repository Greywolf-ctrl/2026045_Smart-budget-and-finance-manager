#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "mes.h"
using namespace std;

void Textfiles()
{
    fstream billFile("Bill.txt", ios::app);
    billFile.close();
    fstream absentFile("absent.txt", ios::app);
    absentFile.close();
}

void saveBill(const int choice, double *dailyBills, const int breakfastRate, const int lunchRate, const int dinnerRate, const int day, const int month, const int year)
{
    if (choice == 1) dailyBills[day - 1] = (double)breakfastRate;
    if (choice == 2) dailyBills[day - 1] = lunchRate + dinnerRate;
    if (choice == 3) dailyBills[day - 1] = breakfastRate + lunchRate + dinnerRate;
    if (choice == 4) dailyBills[day - 1] = 0;

    ofstream billFile("Bill.txt", ios::app);
    if (!billFile.is_open())
    {
        cout << "File cannot be opened!\n";
        return;
    }
    billFile << dailyBills[day - 1] << " " << day << " " << month << " " << year << "\n";
    billFile.close();
}

void absentReg(const int choice, const int day, const int month, const int year)
{
    ofstream absentFile("absent.txt", ios::app);
    if (!absentFile.is_open())
    {
        cout << "File cannot be opened!\n";
        return;
    }

    if (choice == 1)
    {
        absentFile << "Absent(L+D)" << " " << day << " " << month << " " << year << "\n";
        absentFile.close();
    }
    if (choice == 2)
    {
        absentFile << "Absent(B)" << " " << day << " " << month << " " << year << "\n";
        absentFile.close();
    }
    if (choice == 3)
    {
        absentFile << "Present" << " " << day << " " << month << " " << year << "\n";
        absentFile.close();
    }
    if (choice == 4)
    {
        absentFile << "Absent" << " " << day << " " << month << " " << year << "\n";
        cout << "Absent registered!\n";
        absentFile.close();
    }
}

void date(int &day, int &month, int &year)
{
    time_t now = time(0);
    tm *ltm = localtime(&now);

    day   = ltm->tm_mday;
    month = ltm->tm_mon + 1;
    year  = ltm->tm_year + 1900;
}

double messCalc(double *dailyBills, int const breakfastRate, int const lunchRate, int const dinnerRate, int const day, int const month, int const year)
{
    int choice;
    const int MAX_DAYS = 31;

    cout << "1)Breakfast\n" << "2)Lunch+Dinner\n" << "3)Both\n" << "4)None\n";
    cout << "Enter  your expense Type: ";
    cin >> choice;
    if (!(cin >> choice))
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Enter a valid no!\n";
    return -1;
}
    switch (choice)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    {
        saveBill(choice, dailyBills, breakfastRate, lunchRate, dinnerRate, day, month, year);
        absentReg(choice, day, month, year);
        break;
    }

    default:
    {
        cout << "Enter a valid no!\n";
        break;
    }
    }
    if (choice >= 1 && choice <= 4) return dailyBills[day - 1];
    else return -1;
}

int absentCounter(int &absentLunchDinner, int &absentBreakfast, int &presentDays, int &absentCount, const int targetMonth, const int targetYear)
{
    string status;
    int fileDay, fileMonth, fileYear;
    ifstream inFile("absent.txt");
    if (!inFile.is_open())
    {
        cout << "File cannot be opened!\n";
        return -1;
    }
    while (inFile >> status >> fileDay >> fileMonth >> fileYear)
    {
        if (fileMonth != targetMonth || fileYear != targetYear)
        {
            continue;
        }
        else if (status == "Absent")
        {
            absentCount++;
        }
        else if (status == "Absent(B)")
        {
            absentBreakfast++;
        }
        else if (status == "Absent(L+D)")
        {
            absentLunchDinner++;
        }
        else if (status == "Present")
        {
            presentDays++;
        }
        else
            return -1;
    }
    return 0;
}
bool alreadyEntered(int day, int month, int year)
{
    ifstream in("absent.txt");
    string status;
    int d, m, y;
    while (in >> status >> d >> m >> y)
        if (d == day && m == month && y == year) return true;
    return false;
}

double messBill(int const day, int const targetMonth, int const targetYear)
{
    int fileDay, fileMonth, fileYear;
    double dailyAmount, totalBill = 0;
    ifstream inFile("Bill.txt");
    if (!inFile.is_open())
    {
        cout << "File cannot be opened!\n";
        return -1;
    }
    while (inFile >> dailyAmount >> fileDay >> fileMonth >> fileYear)
    {
        if (fileMonth == targetMonth && fileYear == targetYear)
        {
            totalBill = totalBill + dailyAmount;
        }
    }
    return totalBill;
}
