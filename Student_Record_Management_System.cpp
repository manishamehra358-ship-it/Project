#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<limits>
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



struct studentData {
    string name;
    string enroll;
    string branch;
    string course;
    string emailId;
    void printStudentData(){
        Purple();
        cout<<"----------------------"<<"\n";
        cout<<"NAME          : "<<name<<"\n";
        cout<<"ENROLLMENT NO.: "<<enroll<<"\n";
        cout<<"BRANCH        : "<<branch<<"\n";
        cout<<"COURSE        : "<<course<<"\n";
        cout<<"Email-ID      : "<<emailId<<"\n";
        cout<<"----------------------"<<"\n";
        ResetTextColor() ;
    }
};



class studentManagementSystem{
    private:
        vector<studentData> listOfStudents;
    protected:
        void storesStudentRecordInFile();
        void readStudentRecordFromFile();
    public:
        void mainMenu();
        void addStudentData();
        void displayStudentRecords();
        void searchStudent();
        void editStudentRecord();
        void deleteStudentRecord();
};

void studentManagementSystem:: readStudentRecordFromFile(){
    ifstream fin("Student.txt");
    studentData record;

    if (fin.is_open()) {

        while( getline(fin, record.name) && getline(fin, record.enroll)  &&  getline(fin, record.branch)  &&  getline(fin, record.course) && getline(fin, record.emailId)){
            listOfStudents.push_back(record);
        }
        fin.close();
    }else{
        ofstream createFile("student.txt");
        createFile.close();
    }
}


void studentManagementSystem:: storesStudentRecordInFile() {
    ofstream fout("Student.txt");

    if (fout.is_open()){

        for (auto record: listOfStudents ){
            fout<<record.name<<"\n";
            fout<<record.enroll<<"\n";
            fout<<record.branch<<"\n";
            fout<<record.course<<"\n";
            fout<<record.emailId<<"\n";
        }
        fout.close();
    }else{
        Red();
        cout<<"      ERROR         "<<"\n";
        cout<<" Unable to open file"<<"\n";
        ResetTextColor() ;
    }
}


void studentManagementSystem:: mainMenu() {
    int choice;
    readStudentRecordFromFile();
    while(true) {
        Yellow();
        cout<<"1-> Add Student "<<"\n";
        cout<<"2-> Print all students record"<<"\n";
        cout<<"3-> search student "<<"\n";
        cout<<"4-> Edit student record "<<"\n";
        cout<<"5-> Delete student record"<<"\n";
        cout<<"6-> Exit"<<"\n";
        cout<<"Enter Your Choice: ";
        cin >> choice;
        cin.ignore();

        ResetTextColor() ;
        

        switch(choice){
        case 1:
            addStudentData();
            break;
        case 2:
            displayStudentRecords();
            break;
        case 3:
            searchStudent();
            break;
        case 4:
            editStudentRecord();
            break;
        case 5:
            deleteStudentRecord();
            break;
        case 6:
            storesStudentRecordInFile();
            exit(0);
        default:
            Red();
            cout<<"Please Enter Valid Choice!"<<"\n";
            ResetTextColor();
            break;
        }
    }
}

void studentManagementSystem:: addStudentData() {
    studentData inputData;

    cout<<"------------------------"<<"\n";

    cout<<"Enter Name           : ";
    getline(cin, inputData.name);
    cout<<"Enter Enrollment No. : ";
    getline(cin, inputData.enroll);

    // Check if enrollment number already exists
    for (auto &record : listOfStudents) {
        if (record.enroll == inputData.enroll) {
            cout << "Enrollment No. " << inputData.enroll << " already exist\n";
            return; // stop adding
        }
    }

    cout<<"Enter Branch         : ";
    getline(cin, inputData.branch);
    cout<<"Enter Course         : ";
    getline(cin, inputData.course);
    cout<<"Enter Email-Id       : ";
    getline(cin, inputData.emailId);

    cout<<"\n"<<"------------------------"<<"\n";

    listOfStudents.push_back(inputData);
}

void studentManagementSystem:: displayStudentRecords(){
    if (listOfStudents.empty()){
        Red();
        cout<<"|---------------------------------------|"<<"\n";
        cout<<"|    Student Database Record is Empty   |"<<"\n";
        cout<<"|---------------------------------------|"<<"\n";
        ResetTextColor() ;
    }else{
        int count=1;
        for (auto data: listOfStudents){
            cout<<"Record No.: "<<count++<<"\n";
            data.printStudentData();
        }
    }
}

void studentManagementSystem:: searchStudent() {
    string userroll;
    bool flag= false;
    
    cout<<"Enter Student enrollment no.:";
    getline(cin, userroll);

    if (listOfStudents.empty()){
        Red();
        cout<<"|---------------------------------------|"<<"\n";
        cout<<"|    Student Database Record is Empty   |"<<"\n";
        cout<<"|---------------------------------------|"<<"\n";
        ResetTextColor() ;
    }else{
        for (auto data: listOfStudents ){
            if (data.enroll== userroll){
                data.printStudentData();
                flag= true;//found
                break;
            }
        }

        if (flag==false){
            Red();
            cout<<"|---------------------------------------|"<<"\n";
            cout<<"|    Student Record  NOT FOUND          |"<<"\n";
            cout<<"|---------------------------------------|"<<"\n";
            ResetTextColor();
        }

    }
}

void studentManagementSystem:: editStudentRecord(){
    string userroll;
    bool flag= false;
    cout<<"Enter Enrollment No. to edit: ";
    getline(cin,userroll);
    if (listOfStudents.empty()){
        Red();
        cout<<"|---------------------------------------|"<<"\n";
        cout<<"|    Student Database Record is Empty   |"<<"\n";
        cout<<"|---------------------------------------|"<<"\n";
        ResetTextColor() ;
    }else{
        for (int i=0;i<listOfStudents.size();i++){
            if (listOfStudents[i].enroll==userroll){
                cin.ignore();
                cout<<"---------------------------"<<"\n";
                cout<<"Enter Student Name:  ";
                getline(cin, listOfStudents[i].name);
                cout<<"Enter Student enroll:  ";
                getline(cin, listOfStudents[i].enroll);
                cout<<"Enter Student branch:  ";
                getline(cin, listOfStudents[i].branch);
                cout<<"Enter Student course:  ";
                getline(cin, listOfStudents[i].course);
                cout<<"Enter Student Email-Id:  ";
                getline(cin, listOfStudents[i].emailId);
                cout<<"---------------------------"<<"\n";
                flag= true;
                break;
            }
            
        }
        if (flag==false){
                Red();
                cout<<"|---------------------------------------|"<<"\n";
                cout<<"|    Student Record  NOT FOUND          |"<<"\n";
                cout<<"|---------------------------------------|"<<"\n";
                ResetTextColor();
        }
    }
}

void studentManagementSystem:: deleteStudentRecord() {
    string userroll;
    bool flag= false;
   
    
    cout<<"Enter Enrollment No. to delete: ";
    getline(cin,userroll);

    if (listOfStudents.empty()){
        Red();
        cout<<"|---------------------------------------|"<<"\n";
        cout<<"|    Student Database Record is Empty   |"<<"\n";
        cout<<"|---------------------------------------|"<<"\n";
        ResetTextColor() ;
    }else{
        vector<studentData>:: iterator it= listOfStudents.begin();
        for (; it!= listOfStudents.end(); it++){
            if (it-> enroll== userroll){
                Red();
                it-> printStudentData();
                listOfStudents.erase(it);
                cout<<"DELETION SUCCESSFUL"<<"\n";
                ResetTextColor();
                flag=true;
                break;
            }
            
        }
        if (flag==false){
                Red();
                cout<<"|---------------------------------------|"<<"\n";
                cout<<"|    Student Record  NOT FOUND          |"<<"\n";
                cout<<"|---------------------------------------|"<<"\n";
                ResetTextColor();
        }
    }
}

int main(){
    studentManagementSystem s1;
    s1.mainMenu();
    cout<<"\n";
    return 0;
}
