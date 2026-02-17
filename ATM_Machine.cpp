#include<iostream>
#include<string>
#include<fstream>
#include "bankAccount.cpp"

class ATM : public bankAccount {
    private:
        string atmcardnumber;
        string AccountNumber;
        string atmexpirydate;
        string atmcvv;
        string atmpin;
        
        
    public:
        void mainmenuatm();
        void checkatmcard();
            

};

void ATM:: mainmenuatm(){
    int choice;
    loadfromfile();
    do{
        
        cout<<"---------WELCOME-----------"<<"\n";
        cout<<"1-> Check Balance "<<"\n";
        cout<<"2-> Withdrawal"<<"\n";
        cout<<"3-> Deposit Money"<<"\n";
        cout<<"4-> Mini Statement"<<"\n";
        cout<<"5-> LogOut"<<"\n";
        cout<<"Enter your Choice : ";
        cin>>choice;
        cin.ignore();

        switch(choice){
            case 1:
               checkbalance();
               break;
            case 2:
               withdrawmoney();
               break;
            case 3:
               depositmoney();
               break;
            case 4:
               alltransactionhistory();
               break;
            case 5:
               Purple();
               cout<<"Logging Out...!"<<"\n";
               savetofile();
               ResetTextColor();
               break;
               
            default :
               Red();
               cout<<"Invalid Choice! Try Again"<<"\n";     
               ResetTextColor();
        }   
    }while (choice !=5);
    return;
    
}

void ATM:: checkatmcard(){
    string useratmcardnumber;
    string useratmpin;
    
    cout<<"Enter ATM card number  : ";
    getline(cin,useratmcardnumber);
    cout<<"Enter ATM Pin          : ";
    getline(cin, useratmpin);

    ifstream file(useratmcardnumber+".txt");
    if (file.is_open()){
        getline(file,atmcardnumber);
        getline(file,AccountNumber);
        getline(file,atmexpirydate);
        getline(file,atmcvv);
        getline(file,atmpin);
        
        file.close();

        if (useratmcardnumber==atmcardnumber && useratmpin==atmpin){
            accountnumber = AccountNumber;
            mainmenuatm();
        }else{
            Red();
            cout<<"Invalid ATM card number/Pin"<<"\n";
            ResetTextColor();
        }
    }else{
        Red();
        cout<<"ATM Card not valid"<<"\n";
        ResetTextColor();
    }
}

int main(){
    ATM atm;
    atm.checkatmcard();
    return 0;

}