#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int ROWS = 5;
const int COLS = 4;
const int TOTAL = 20;
const int ROUTE_COUNT = 3;

struct Route
{
    string name;
    double price;
};

Route routes[ROUTE_COUNT] =
{
    {"Lahore-Islamabad",1500},
    {"Lahore-Karachi",2500},
    {"Lahore-Peshawar",1800}
};

int seats[ROWS][COLS]={0};

string names[TOTAL];
int seatNo[TOTAL];
int routeNo[TOTAL];

int booked=0;
int *ptr=&booked;

void saveData()
{
    ofstream file("busdata.txt");

    file<<booked<<endl;

    for(int i=0;i<booked;i++)
    {
        file<<names[i]<<endl;
        file<<seatNo[i]<<endl;
        file<<routeNo[i]<<endl;
    }

    for(int i=0;i<ROWS;i++)
    {
        for(int j=0;j<COLS;j++)
        {
            file<<seats[i][j]<<" ";
        }
    }

    file.close();
}

void loadData()
{
    ifstream file("busdata.txt");

    if(!file)
        return;

    file>>booked;

    for(int i=0;i<booked;i++)
    {
        file.ignore();
        getline(file,names[i]);
        file>>seatNo[i];
        file>>routeNo[i];
    }

    for(int i=0;i<ROWS;i++)
    {
        for(int j=0;j<COLS;j++)
        {
            file>>seats[i][j];
        }
    }

    file.close();
}

int getNumber(string msg)
{
    int x;
    cout<<msg;
    cin>>x;
    return x;
}

void showRoutes()
{
    cout<<"\nRoutes\n";

    for(int i=0;i<ROUTE_COUNT;i++)
    {
        cout<<i+1<<". "<<routes[i].name;
        cout<<"  Rs."<<routes[i].price<<endl;
    }
}

void showSeats()
{
    int num=1;

    cout<<"\nSeats\n";

    for(int i=0;i<ROWS;i++)
    {
        for(int j=0;j<COLS;j++)
        {
            if(seats[i][j]==0)
                cout<<num<<"(A) ";
            else
                cout<<num<<"(B) ";

            num++;
        }

        cout<<endl;
    }
}
void bookSeat()
{
    if(*ptr==TOTAL)
    {
        cout<<"Bus is Full\n";
        return;
    }

    int seat=getNumber("Enter Seat Number (1-20): ");

    if(seat<1 || seat>20)
    {
        cout<<"Invalid Seat\n";
        return;
    }

    int r=(seat-1)/COLS;
    int c=(seat-1)%COLS;

    if(seats[r][c]==1)
    {
        cout<<"Seat Already Booked\n";
        return;
    }

    showRoutes();

    int choice=getNumber("Select Route: ");

    if(choice<1 || choice>3)
    {
        cout<<"Invalid Route\n";
        return;
    }

    cout<<"Enter Passenger Name: ";
    cin.ignore();
    getline(cin,names[*ptr]);

    seatNo[*ptr]=seat;
    routeNo[*ptr]=choice-1;

    seats[r][c]=1;

    (*ptr)++;

    cout<<"Ticket Booked Successfully\n";

    saveData();
}

void cancelSeat()
{
    if(*ptr==0)
    {
        cout<<"No Booking Found\n";
        return;
    }

    int seat=getNumber("Enter Seat Number: ");

    int index=-1;

    for(int i=0;i<*ptr;i++)
    {
        if(seatNo[i]==seat)
        {
            index=i;
            break;
        }
    }

    if(index==-1)
    {
        cout<<"Seat Not Found\n";
        return;
    }

    int r=(seat-1)/COLS;
    int c=(seat-1)%COLS;

    seats[r][c]=0;

    for(int i=index;i<*ptr-1;i++)
    {
        names[i]=names[i+1];
        seatNo[i]=seatNo[i+1];
        routeNo[i]=routeNo[i+1];
    }

    (*ptr)--;

    cout<<"Booking Cancelled\n";

    saveData();
}

void listPassengers()
{
    if(*ptr==0)
    {
        cout<<"No Passengers\n";
        return;
    }

    for(int i=0;i<*ptr;i++)
    {
        cout<<"\nPassenger "<<i+1<<endl;
        cout<<"Name : "<<names[i]<<endl;
        cout<<"Seat : "<<seatNo[i]<<endl;
        cout<<"Route: "<<routes[routeNo[i]].name<<endl;
        cout<<"Price: Rs."<<routes[routeNo[i]].price<<endl;
    }
}

void searchPassenger()
{
    if(*ptr==0)
    {
        cout<<"No Passengers\n";
        return;
    }

    string name;

    cout<<"Enter Name: ";
    cin.ignore();
    getline(cin,name);

    for(int i=0;i<*ptr;i++)
    {
        if(names[i]==name)
        {
            cout<<"Passenger Found\n";
            cout<<"Seat : "<<seatNo[i]<<endl;
            cout<<"Route: "<<routes[routeNo[i]].name<<endl;
            return;
        }
    }

    cout<<"Passenger Not Found\n";
}

void revenueSummary()
{
    double total=0;

    for(int i=0;i<ROUTE_COUNT;i++)
    {
        int count=0;

        for(int j=0;j<*ptr;j++)
        {
            if(routeNo[j]==i)
                count++;
        }

        double revenue=count*routes[i].price;

        cout<<routes[i].name<<" : ";
        cout<<count<<" Tickets  Rs."<<revenue<<endl;

        total=total+revenue;
    }

    cout<<"Total Revenue = Rs."<<total<<endl;
}

void summary()
{
    cout<<"\nTotal Seats : "<<TOTAL<<endl;
    cout<<"Booked Seats: "<<*ptr<<endl;
    cout<<"Free Seats  : "<<TOTAL-*ptr<<endl;
}

int main()
{
    loadData();

    int choice;

    do
    {
        cout<<"\n===== BUS TICKET SYSTEM =====\n";
        cout<<"1. Show Seats\n";
        cout<<"2. Book Ticket\n";
        cout<<"3. Cancel Ticket\n";
        cout<<"4. Passenger List\n";
        cout<<"5. Search Passenger\n";
        cout<<"6. Revenue Summary\n";
        cout<<"7. Seat Summary\n";
        cout<<"8. Exit\n";

        choice=getNumber("Enter Choice: ");

        if(choice==1)
            showSeats();
        else if(choice==2)
            bookSeat();
        else if(choice==3)
            cancelSeat();
        else if(choice==4)
            listPassengers();
        else if(choice==5)
            searchPassenger();
        else if(choice==6)
            revenueSummary();
        else if(choice==7)
            summary();
        else if(choice==8)
            cout<<"Thank You\n";
        else
            cout<<"Invalid Choice\n";

    }while(choice!=8);

    return 0;
}
