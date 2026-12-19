#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "mess.h"
using namespace std;

void Textfiles()
{
    fstream billFile("Bill.txt", ios::app);
    billFile.close();
    fstream absentFile("absent.txt", ios::app);
    absentFile.close();
}
void date(int &day, int &month, int &year)

{
time_t now = time(0);
tm *ltm = localtime(&now);
day = ltm->tm_mday;
month = ltm->tm_mon + 1;
year = ltm->tm_year + 1900;
}
void saveBill(const int choice, double *dailyBills, const int breakfastRate, const int lunchRate, const int dinnerRate, const int day, const int month, const int year)
{
    if (choice == 1) dailyBills[day - 1] = (double)breakfastRate;
    if (choice == 2) dailyBills[day - 1] = lunchRate;
    if (choice == 3) dailyBills[day - 1] = dinnerRate;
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
        absentFile << "Breakfast" << " " << day << " " << month << " " << year << "\n";
    }
    if (choice == 2)
    {
        absentFile << "Lunch" << " " << day << " " << month << " " << year << "\n";
    }
    if (choice == 3)
    {
        absentFile << "Dinner" << " " << day << " " << month << " " << year << "\n";
    }
    if (choice == 4)
    {
        absentFile << "Absent" << " " << day << " " << month << " " << year << "\n";
        cout << "Absent registered!\n";
    }

    absentFile.close();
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

double messCalc(double *dailyBills, int const breakfastRate, int const lunchRate, int const dinnerRate, int const day, int const month, int const year)
{
    int choice;
    if (alreadyEntered(day, month, year)) 
    {
        cout<<"Already entered the mess for  today!\n";
        return 0.0;

    }
    else {
    cout << "1)Breakfast\n" << "2)Lunch\n" << "3)Dinner\n" << "4)None\n";
    cout << "Enter  your expense Type: ";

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
}
double messBill(int const day, const int targetMonth, const int targetYear)
{
    (void)day;
    int fileDay, fileMonth, fileYear;
    double dailyAmount, totalBill = 0.0;
    ifstream inFile("Bill.txt");
    if (!inFile.is_open())
    {
        cout << "File cannot be opened!\n";
        return -1.0;
    }

    while (inFile >> dailyAmount >> fileDay >> fileMonth >> fileYear)
    {
        if (fileMonth == targetMonth && fileYear == targetYear)
        {
            totalBill += dailyAmount;
        }
    }

    inFile.close();
    return totalBill;
}
int absentCounter(int &absentLunchDinner,
                 
                  int &presentDays,
                  int &absentCount,
                  int &absentbreakfast,
                  int &absentDinner,
                  const int targetMonth,
                  const int targetYear)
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
        else if (status == "Breakfast")
        {
            absentbreakfast++;
        }
        else if (status == "Lunch")
        {
            presentDays++;
        }
        else if (status == "Dinner")
        {
            absentDinner++;
        }
        else if (status == "Present")
        {
            presentDays++;
        }
        else if (status == "Absent(L+B)")
        {
            absentbreakfast++;
        }
        else if (status == "Absent(L+D)")
        {
            absentLunchDinner++;
        }
        else if (status == "Absent(B+D)")
        {
            absentbreakfast++;
            absentDinner++;
        }
        else
        {
            inFile.close();
            return -1;
        }
    }

    inFile.close();
    return 0;
}