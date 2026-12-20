#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "mess.h"
using namespace std;

// Creates Bill.txt and absent.txt if they don't exist yet
void Textfiles()
{
    fstream billFile("Bill.txt", ios::app);
    billFile.close();
    fstream absentFile("absent.txt", ios::app);
    absentFile.close();
}
// Gets today's day, month, and year from the system clock
void date(int &day, int &month, int &year)

{
time_t now = time(0);
tm *ltm = localtime(&now);
day = ltm->tm_mday;
month = ltm->tm_mon + 1;
year = ltm->tm_year + 1900;
}
// Stores the selected meal's charge and saves it with the date in Bill.txt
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
// Writes the selected meal (or Absent) and date into absent.txt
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
// Checks if any entry is already saved for the given date
bool alreadyEntered(int day, int month, int year)

{

    ifstream in("absent.txt");

    string status;

    int d, m, y;

    while (in >> status >> d >> m >> y)

        if (d == day && m == month && y == year) return true;

    return false;

}
// Checks if the same meal (or Absent) is already saved for that date
bool alreadyEnteredMeal(int day, int month, int year, const string &meal)
{
    ifstream in("absent.txt");
    string status;
    int d, m, y;
    while (in >> status >> d >> m >> y)
    {
        if (d == day && m == month && y == year)
        {
            if (status == meal || status == "Absent" || meal == "Absent")
                return true;
        }
    }
    return false;
}

// Displays the meal options, prevents duplicate entries, and records bill and attendance
double messCalc(double *dailyBills, int const breakfastRate, int const lunchRate, int const dinnerRate, int const day, int const month, int const year)
{
    int choice;
    cout << "1)Breakfast\n" << "2)Lunch\n" << "3)Dinner\n" << "4)None\n";
    cout << "Enter  your expense Type: ";

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a valid no!\n";
        return -1;
    }

    string mealName;
    if (choice == 1) mealName = "Breakfast";
    else if (choice == 2) mealName = "Lunch";
    else if (choice == 3) mealName = "Dinner";
    else if (choice == 4) mealName = "Absent";
    else
    {
        cout << "Enter a valid no!\n";
        return -1;
    }

    if (alreadyEnteredMeal(day, month, year, mealName))
    {
        cout << "Already entered this meal (or Absent) for today!\n";
        return 0.0;
    }

    saveBill(choice, dailyBills, breakfastRate, lunchRate, dinnerRate, day, month, year);
    absentReg(choice, day, month, year);
    return dailyBills[day - 1];
}
// Reads Bill.txt and totals the mess bill for the given month and year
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
// Reads absent.txt and counts present days, absent days, and missed meals for the month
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
    bool ateB[32] = {false}, ateL[32] = {false}, ateD[32] = {false};
    bool markedAbsent[32] = {false};

    ifstream inFile("absent.txt");
    if (!inFile.is_open())
    {
        cout << "File cannot be opened!\n";
        return -1;
    }

    while (inFile >> status >> fileDay >> fileMonth >> fileYear)
    {
        if (fileMonth != targetMonth || fileYear != targetYear)
            continue;
        if (fileDay < 1 || fileDay > 31)
            continue;

        if (status == "Absent")
            markedAbsent[fileDay] = true;
        else if (status == "Breakfast")
            ateB[fileDay] = true;
        else if (status == "Lunch")
            ateL[fileDay] = true;
        else if (status == "Dinner")
            ateD[fileDay] = true;
        else if (status == "Present")
        {
            ateB[fileDay] = true;
            ateL[fileDay] = true;
            ateD[fileDay] = true;
        }
        else if (status == "Absent(L+B)")
            ateD[fileDay] = true;
        else if (status == "Absent(L+D)")
            ateB[fileDay] = true;
        else if (status == "Absent(B+D)")
            ateL[fileDay] = true;
        else
        {
            inFile.close();
            return -1;
        }
    }

    inFile.close();

    for (int d = 1; d <= 31; d++)
    {
        if (markedAbsent[d])
            absentCount++;
        else if (ateB[d] && ateL[d] && ateD[d])
            presentDays++;
        else if (ateB[d] || ateL[d] || ateD[d])
        {
            if (!ateB[d]) absentbreakfast++;
            if (!ateL[d] && !ateD[d]) absentLunchDinner++;
            else if (!ateD[d]) absentDinner++;
        }
    }

    return 0;
}