#include<iostream>
#include<string>
#include<limits>
#include<cstdlib>
#include"RentalSystem.h"
using namespace std;

int readInt(const string &prompt)
{
    int value;
    while(true){
        cout<<prompt;
        if(cin>>value){
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if(cin.eof())exit(0);
        cout<<"[Error] please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

}

double readDouble(const string &prompt){
    double value;
        while(true){
        cout<<prompt;
        if(cin>>value){
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if(cin.eof())exit(0);
        cout<<"[Error] please enter number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string &prompt){
    string text;
    cout<<prompt;
    if(!getline(cin,text))exit(0);
    return text;
}





