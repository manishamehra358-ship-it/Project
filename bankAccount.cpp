#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

//Text Color functions
void Red()            { cout<<"\033[1;31m";   }  
void Yellow()         { cout<<"\033[1;33m";   }
void Blue()           { cout<<"\033[1;34m";   }
void Green()          { cout<<"\033[1;32m";   }
void Purple()         { cout<<"\033[1;35m";   }
void White()          { cout<<"\033[1;37m";   }
void Cyan()           { cout<<"\033[1;36m";   }
void ResetTextColor() { cout<<"\033[0m";      }


string generatecardnumber(){
    string cardnumber;
    srand(time(0));
    for (int i=0;i<16;i++){
        cardnumber+= to_string(rand()%10);
    }
    return cardnumber;
}

string generateexpirydate(){
    string expirydate;
    srand(time(0));

    //current month and year
    time_t t= time(0);
    tm* now= localtime(&t);
    int currentmonth= now->tm_mon + 1; // tm_mon is 0-11
    int currentyear= now-> tm_year + 1900; //tm_year is yr since 1900 
    currentyear+=5;

    expirydate+= (currentmonth>9 ? to_string(currentmonth) : "0"+to_string(currentmonth)) + "/" + to_string (currentyear);
    return expirydate;
    
}

string generatecvv(){
    string cvv;
    srand(time(0));
    for (int i=0;i<3;i++){
        cvv+= to_string(rand()%10);
    }
    return cvv;


}

string generatepin(){
    string pin;
    srand(time(0));
    for (int i=0;i<4;i++){
        pin+= to_string(rand()%10);
    }
    return pin;
}


class bankAccount {
    protected:
        string bankname="UCB";// union capital bank (UCB101)
        int bankcode;
        string accountholdername;
        string accountnumber;
        string accountpassword;
        string email;
        string mobilenumber;
        string aadharnumber;
        double balance;
        vector<string> transactionhistory;
        

    public:
        void savetofile();
        void loadfromfile();
        void mainmenu();
        void createaccount();
        void loginaccount();
        void depositmoney();
        void withdrawmoney();
        void checkbalance();
        void accountdetails();
        void alltransactionhistory();
        void applydebitcard();

};

void bankAccount:: savetofile(){
    ofstream file(accountnumber+".txt");
    if (file.is_open()){
        file<< accountholdername <<"\n";
        file<< accountnumber     <<"\n";
        file<< accountpassword   <<"\n";
        file<< email             <<"\n";
        file<< mobilenumber      <<"\n";
        file<< aadharnumber      <<"\n";
        file<< balance           <<"\n"; 
        for (auto transaction: transactionhistory ){
            file<< transaction <<"\n";
        }


        file.close();
    }else{
        cout<<"ERROR opening file!" <<"\n";
    }
}
void bankAccount:: loadfromfile(){
    ifstream file(accountnumber+".txt");
    if (file.is_open()) {
        getline(file, accountholdername);
        getline(file, accountnumber);
        getline(file, accountpassword);
        getline(file, email);
        getline(file, mobilenumber);
        getline(file, aadharnumber);


        string balanceline;
        getline(file,balanceline);
        balance= stod(balanceline);
        transactionhistory.clear();

        string transaction;
        while(getline(file,transaction)){
            transactionhistory.push_back(transaction);
        }

        file.close();
    }else{
        cout<<"ERROR opening file!"<<"\n";
    }
}

void bankAccount:: mainmenu(){
    int choice;

    do{
        Yellow();
        cout<<"------------------------------------"<<"\n";
        cout<<"Welcome to Union Capital Bank"<<"\n";
        cout<< "1-> Deposit Money"<<"\n";
        cout<< "2-> Withdraw Money"<<"\n";
        cout<< "3-> Check Balance"<<"\n";
        cout<< "4-> Account Details"<<"\n";
        cout<< "5-> All Transaction History"<<"\n";
        cout<< "6-> Apply Debit Card "<<"\n";
        cout<< "7-> LogOut"<<"\n";
        cout<<"------------------------------------"<<"\n";
        cout<<"Enter your choice: ";
        ResetTextColor();
        cin>>choice;
        cin.ignore();
    
        switch (choice){
            case 1:
                depositmoney();
                break;
            case 2:
                withdrawmoney();
                break;
            case 3:
                checkbalance();
                break;
            case 4:
                accountdetails();
                break;
            case 5:
                alltransactionhistory();
                break;
            case 6:
                applydebitcard();
                break;
            case 7:
                Cyan();
                cout<<"logging out...!"<<"\n";
                savetofile();
                ResetTextColor();
                return;
            default:
                Red();
                cout<<"Invalid choice!"<<"\n";
                ResetTextColor();
        }
    }while (choice !=7);

    ResetTextColor();
}

void bankAccount:: createaccount(){
    Yellow();
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"|            CREATE ACCOUNT             |"<<"\n";
    cout<<"|---------------------------------------|"<<"\n";
    
    cout<<"Enter Name          : ";
    getline(cin, accountholdername);
    cout<<"Enter Password      : ";
    getline(cin, accountpassword);
    cout<<"Enter email-Id      : ";
    getline(cin, email);
    cout<<"Enter Mobile number : ";
    getline(cin,mobilenumber);
    cout<<"Enter Aadhar number : ";
    getline(cin, aadharnumber);
    cout<<"-----------------------"<<"\n";
    ResetTextColor();

    balance= 0;
    ifstream file("Union-Capital-Bank.txt");
    if (file.is_open()){
        file>>bankcode;
        file.close();
        ofstream output("Union-Capital-Bank.txt");
        if (output.is_open()){
            output<<bankcode+1;
            output.close();
        }else{
            cout<<"Error opening file!"<<"\n";
        }
    }else{
        cout<<"Error opening file!"<<"\n";
    }
    
    accountnumber= bankname+to_string(bankcode);

    Green();
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"|    Account Created Successfully!      |"<<"\n";
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"Account number     : "<<accountnumber<<"\n";
    cout<<"Account password   : "<<accountpassword<<"\n";
    cout<<"Current Balance    : "<<balance<<"\n";
    
    ResetTextColor();
    savetofile();

}

void bankAccount:: loginaccount(){
    string useraccnum;
    string userpass;
    Blue();
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"|           Login Account               |"<<"\n";
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"Enter Account Number        : ";
    getline(cin, useraccnum);
    accountnumber= useraccnum;
   
    ifstream file(useraccnum + ".txt");
    if (file.is_open()) {
        loadfromfile();
        cout<<"Enter Account Password      : ";
        getline(cin, userpass);
        if (accountpassword==userpass){
            cout<<"Login Successfully!"<<"\n";
            mainmenu();
            ResetTextColor();
        }else{
            Red();
            cout<<"Invalid Password"<<"\n";
            ResetTextColor();
        }
        file.close();
    }else{
        Red();
        cout<<"Account NOT FOUND"<<"\n";
        ResetTextColor();
    }
    


}

void bankAccount:: depositmoney(){
    double amount;
    Green();
    cout<<"Enter amount to Deposit : ";
    ResetTextColor();
    cin>>amount;
    cin.ignore();

    if (amount>0){
        balance=balance+amount;
        transactionhistory.push_back("Credit               : "+to_string(amount));
        ofstream file(accountnumber+".txt",ios::app);
        if (file.is_open()){
            Green();
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"|          Deposit Successfully!        |"<<"\n";
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"New Balance  : "<<balance<<"\n";
            file<<"Credit               : "+to_string(amount)+"\n";
            file.close();
            ResetTextColor();
        }else{
            Red();
            cout<<"Deposit NOT SUCCESSFULL"<<"\n";
            ResetTextColor();
        }
    }else{
        Red();
        cout<<"Invalid Amount!"<<"\n";
        ResetTextColor();
    }
    
}

void bankAccount:: withdrawmoney(){
    double amount;
    Green();
    cout<<"Enter amount to Withdraw: ";
    cin>>amount;
    cin.ignore();
    if (amount>0 && amount<=balance){
        balance= balance-amount;
        transactionhistory.push_back("Debit                : "+to_string(amount));
        ofstream file(accountnumber+".txt",ios::app);
        
        if (file.is_open()){
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"|        Withdraw Successfully          |"<<"\n";
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"New Balance  : "<<balance<<"\n";
            file<<"Debit                : "+to_string(amount)+"\n";
            file.close();
            ResetTextColor();
        }else{
            Red();
            cout<<"Withdraw NOT SUCCESSFULL"<<"\n";
            ResetTextColor();
        }
    }else{
        Red();
        cout<<"Invalid Amount!"<<"\n";
        ResetTextColor();
    }

}

void bankAccount:: checkbalance(){
    Green();
    cout<<"CURRENT BALANCE : "<<balance<<"\n";
    ResetTextColor();
    
}

void bankAccount:: accountdetails(){
    Purple();
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"|           UNION CAPITAL BANK          |"<<"\n";
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"Account holder name : "<<accountholdername<<"\n";
    cout<<"Account number      : "<<accountnumber<<"\n";
    cout<<"Aadhar number       : "<<aadharnumber<<"\n";
    cout<<"E-mail Id           : "<<email<<"\n";
    cout<<"Mobile number       : "<<mobilenumber<<"\n";
    cout<<"Current Balance     : "<<balance<<"\n";
    
    ResetTextColor();
}

void bankAccount:: alltransactionhistory(){
    Green();
    cout<<"|---------------------------------------|"<<"\n";
    cout<<"|          TRANSACTION HISTORY          |"<<"\n";
    cout<<"|---------------------------------------|"<<"\n";
    Purple();
    cout<<"Account holder name  : "<<accountholdername<<"\n";
    cout<<"Account number       : "<<accountnumber<<"\n";
    ResetTextColor();
    
    for (const auto& transaction : transactionhistory){
        if (transaction[0]=='C'){
            Green();
            cout<<transaction<<"\n";
            ResetTextColor();

        }else{
            Red();
            cout<<transaction<<"\n";
            ResetTextColor();

        }
        
    }
    ResetTextColor();
}


void bankAccount:: applydebitcard(){

    string cardnumber;
    string expirydate;
    string cvv;
    string pin;
    string useraadharnum;
    string useraccnum;

    Green();
    cout<<"|--------------------------------------|"<<"\n";
    cout<<"|        Apply for Debit Card          |"<<"\n";
    cout<<"|--------------------------------------|"<<"\n";
    cout<<"Enter Account Number       : ";
    getline(cin,useraccnum);
    cout<<"Enter Aadhar Number        : ";
    getline(cin,useraadharnum);


    if (accountnumber==useraccnum && useraadharnum==aadharnumber){

       cardnumber= generatecardnumber();
       expirydate= generateexpirydate();
       cvv= generatecvv();
       pin= generatepin();

        ofstream file(cardnumber+".txt");
        if (file.is_open()){
            file<<cardnumber<<"\n";
            file<<accountnumber<<"\n";
            file<<expirydate<<"\n";
            file<<cvv<<"\n";
            file<<pin<<"\n";
            file.close();

            Purple();
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"|     Debit Card apply SUCCESSFULLY     |"<<"\n";
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"DEBIT CARD HOLDER NAME  : "<<accountholdername<<"\n";
            cout<<"DEBIT CARD NUMBER       : "<<cardnumber<<"\n";
            cout<<"EXPIRY DATE             : "<<expirydate<<"\n";
            cout<<"CVV                     : "<<cvv<<"\n";
            cout<<"PIN                     : "<<pin<<"\n";
            ResetTextColor();

        }else{
            Red();
            cout<<"Debit Card NOT APPLY!"<<"\n";
            ResetTextColor();
        }

    }else{
        Red();
        cout<<"INVALID account number/aadhar number"<<"\n";
        ResetTextColor();
    }
}




    /* int main(){
    bankAccount account;
    int choice;
    do{
        cout<<"|---------------------------------------|"<<"\n";
        cout<<"|     Welcome to UNION CAPITAL BANK     |"<<"\n";
        cout<<"|---------------------------------------|"<<"\n";
        cout<<"1-> Create Account"<<"\n";
        cout<<"2-> Login"<<"\n";
        cout<<"3-> Exit"<<"\n";
        cout<<"Enter your choice: ";
        cin>>choice;
        cin.ignore();

        switch (choice){
            case 1:
               account.createaccount();
               break;
            case 2:
               account.loginaccount();
               break;
            case 3:
               Purple();
               cout<<"Exiting..."<<"\n";
               ResetTextColor();
               return 0;
            default:
               cout<<"Invalid choice! Please Try again"<<"\n";
        }
    }while (choice!=3);
    return 0;

}      
 */



 