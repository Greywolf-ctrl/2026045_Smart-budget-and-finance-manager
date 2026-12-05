#include<iostream>
#include<fstream>
#include<string>
#include<ctime>
using namespace std;
void Textfiles()
{
    fstream bill_file("Bill.txt",ios::app);
    bill_file.close();
    fstream absent_file("absent.txt",ios::app);
    absent_file.close();
}
void saveBill(const int choice,double *bill,const int breakfast,const int lunch,const int Dinner,const int day,const int month,const int year)
{
    if  (choice==1)  bill[day-1]=(double)breakfast;
    if  (choice==2)  bill[day-1]=lunch+Dinner;
    if  (choice==3)  bill[day-1]=breakfast+lunch+Dinner;
    if  (choice==4)  bill[day-1]=0;
     ofstream bill_file("Bill.txt",ios::app);
    if (!bill_file.is_open())
    {
        cout<<"File cannot be opened!\n";
        return;

    }
    bill_file<<bill[day-1]<<" "<<day<<" "<<month<<" "<<year<<"\n";
    bill_file.close();
}
void absentReg(const int choice,const int day,const int month,const int year)
{
    ofstream absent_file("absent.txt",ios::app);
         if (!absent_file.is_open())
         {
            cout<<"File cannot be opened!\n";
            return ;
         }

     if  (choice==1) 
     {  absent_file<<"Absent(L+D)"<<" "<<day<<" "<<month<<" "<<year<<"\n";
         absent_file.close();
    }
     if  (choice==2)  
    {
        absent_file<<"Absent(B)"<<" "<<day<<" "<<month<<" "<<year<<"\n";
         absent_file.close();
    }
     if  (choice==3)  
   {
     absent_file<<"Present"<<" "<<day<<" "<<month<<" "<<year<<"\n";
    absent_file.close();
   }
   if (choice==4)
   {
       absent_file<<"Absent"<<" "<<day<<" "<<month<<" "<<year<<"\n";
            cout<<"Absent registered!\n";
        absent_file.close();
   }

}
void date(int &day,int &month,int &year)
{

    time_t now = time(0);           
    tm *t = localtime(&now);        

     day   = t->tm_mday;         
     month = t->tm_mon + 1;       
     year  = t->tm_year + 1900;   

}
double  messCalc(double *bill,int const breakfast,int const lunch,int const Dinner,int const day,int const month,int const year)
{
    int choice; 
    const int MAX_DAYS=31;
    
    cout<<"1)Breakfast\n"<<"2)Lunch+Dinner\n"<<"3)Both\n"<<"4)None\n";
    cout<<"Enter  your expense Type: ";
    cin>>choice;
    switch (choice)
   {
    case 1:
    case 2:
    case 3:
    case 4:
    {
     saveBill(choice,bill,breakfast,lunch,Dinner,day,month,year);
    absentReg(choice,day,month,year);
            break;
    }
    
    default :
    {
        cout<<"Enter a valid no!\n";
        break;
    }
   }
   if (choice>=1 && choice<=4)   return bill[day-1];
   else return -1;
}
int absentCounter(int  &absentLDinner,int &absentBfast,int &present,int &absentcount,const int month,const int year)
{
    string  S;
    int d,m,y;
    ifstream file("absent.txt");
    if (!file.is_open())
    {
        cout<<"File cannot be opened!\n";
        return -1;
    }
    while (file>>S>>d>>m>>y)
    {
        if (m!=month ||  y!=year)
        {
            continue;
        }
      else   if (S=="Absent")
        {
            absentcount++;
        }
      else  if(S=="Absent(B)")
        {
            absentBfast++;
        }
       else  if(S=="Absent(L+D)")
        {
            absentLDinner++;
        }
        else if (S=="Present")
        {
            present++;
        }
      else 
      return -1;
    }
    return 0;
}
double messBill(int const day,int const month,int const year)
{
    int d,m,y;
    double b,sum=0;
    ifstream file("Bill.txt");
    if(!file.is_open())
    {
        cout<<"File cannot be opened!\n";
        return -1;
    }
    while (file>>b>>d>>m>>y)
    {
        if (m==month && y==year)
        {
            sum=sum+b;
        }
    }
     return sum;       
}
int main()
{
    Textfiles();
    int day,year,month;
    int absent=0;
    int absentBfast=0;
    int absentLDinner=0;
    int present=0;
    int const MAX_EXP=500;
    double bill[MAX_EXP];
    date(day,month,year);
    int lunch=267,breakfast=230,Dinner=265;
    double mess=messCalc(bill,breakfast,lunch,Dinner,day,month,year);
    absentCounter(absentLDinner,absentBfast,present,absent,month,year);
    cout<<"MESS BILL: "<<messBill(day,month,year)<<endl;
    cout<<"========Attendence Report========\n";
    cout<<"Presents: "<<present<<"\nAbsents: "<<absent<<"\nBreakfast Absents: "<<absentBfast<<"\nAbsents(Lunch+Dinner): "<<absentLDinner<<endl;

}