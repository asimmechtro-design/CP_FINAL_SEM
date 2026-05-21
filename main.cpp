//Micro-Banking System: Manage Account IDs and current balances.

//Each system must allow for storing, recalling, and searching data using a unique key
// provided by the ESP32.
#include <windows.h> // Required for Serial communication interfacing
#include <cstdio>    // Required for system file remove() and rename()
#include <cstdio>
#include<string>
#include<iostream>
#include<fstream>
using namespace std;
// ========================================================
// HARDWARE INTERLOCK GATEKEEPER
// ========================================================
bool verifyHardwareKey() {
    // Establish connection handle to the physical target port
    // Ensure this matches your verified hardware configuration
    HANDLE hSerial = CreateFileA("\\\\.\\COM5", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hSerial == INVALID_HANDLE_VALUE) {
        return false; // Physical hardware dongle unmapped or disconnected
    }

    // Configure standard parameters to match runtime controller parameters
    DCB dcbSerialParams = { 0 };
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    GetCommState(hSerial, &dcbSerialParams);
    dcbSerialParams.BaudRate = CBR_115200;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    SetCommState(hSerial, &dcbSerialParams);

    // Transmit polling challenge byte down the TX line
    DWORD bytesWritten;
    char request = 'R';
    WriteFile(hSerial, &request, 1, &bytesWritten, NULL);

    // Buffer window allowing device execution loops to process and return strings
    Sleep(200);

    // Capture incoming hardware responses from the RX register
    char szBuff[11] = { 0 }; 
    DWORD bytesRead;
    bool isAuthorized = false;

    if (ReadFile(hSerial, szBuff, 10, &bytesRead, NULL)) {
        string receivedKey(szBuff);
        // Verify key integrity against baseline controller string
        if (receivedKey == "ACCESS_123") {
            isAuthorized = true;
        }
    }

    CloseHandle(hSerial); // Terminate interface allocations cleanly
    return isAuthorized;
}



void initializeDatabase(){
    if (ifstream("bank.csv")) {
    cout << "Exists"<<endl;
}
else{
    ofstream file("bank.csv", ios::app);
    
    if(!file.is_open()){
        cout << "The file could not be Created \n Program is Exiting ....";
        exit(-1);
    }
    file << "Account ID , Name , Current Balance\n";
    file.close();
}
}

bool isUnique(string id){
    ifstream file("bank.csv");
    if(!file.is_open()){
        cout << "The file could not be Initialozed \n Program is Exiting ....";
        exit(-1);
    }

    string line;
    while (getline(file, line)){
       string current_id = line.substr(0, line.find(','));
        
        if(current_id == id){
            file.close();
            return false;
        }
        
    }
    file.close();
    return true;
}

void appendRecord(){
    string id, name, balance;
    cout << "Enter new Account ID: ";
    cin >> id;
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter Current Balance: "; cin >> balance;
    string record = id + "," + name + "," + balance;
    
    if(isUnique(id) == false){
        cout << "This ID already exists"<<endl;
    }
    else{
    ofstream file("bank.csv", ios::app);
    
    if(!file.is_open()){
        cout << "The file could not be Created \n Program is Exiting ....";
        exit(-1);
    }
    file << record<<"\n";
    file.close();
    }
}
void searchBy_ID(){
    string search_id;
    cout << "Enter the ID you want to search for ";
    cin >> search_id;
    ifstream file("bank.csv");
    
    if(!file.is_open()){
        cout << "The file could not be Created \n Program is Exiting ....";
        exit(-1);
    }
    string line;
    bool found = false;

    while(getline(file,line)){
        string current_id = line.substr(0,line.find(','));

        if(current_id == search_id){
            cout << "       ID   Name    Balance"<<endl;
            cout << "____________________________"<<endl;
            cout << "Data: " << line << endl;
            cout << "____________________________"<<endl;
            found  = true;
            break;
        }
        
    }
    if(found == false) { 
            cout << "No Account with id : " << search_id << " found in the data base"<< endl;

        }
        file.close();

}

void updateRecord(){
    string AccountID;
    cout <<"Enter the Account ID to change or delete: ";
    cin >> AccountID;
    if(isUnique(AccountID)==false){
        ifstream file ("bank.csv");
        ofstream tempfile("temp.csv");

        if(!file.is_open() || !tempfile.is_open()){
            cout << "Error oppening the files";
            exit(-1);
        }
        string line;
        bool found = false;
        cout << "Press 1 to update and 0 to delete";
        int choice;
        cin >> choice;
        cin.ignore();
        
        string newName,  newRecord;
        if(choice == 1){
            cout << "Enter New name";
            getline(cin,newName);
        }
        while(getline(file,line)){
            string current_id = line.substr(0,line.find(','));
            size_t lastComma = line.find_last_of(',');
            string c_balance = line.substr(lastComma + 1);
            newRecord = AccountID + "," + newName + "," + c_balance;
            if(AccountID == current_id){
                if (choice == 1){
                    tempfile<<newRecord<<'\n';
                }
            }
            else{
                tempfile<<line<<"\n";
            }
        }
        file.close();
        tempfile.close();
        remove("bank.csv");
        rename("temp.csv","bank.csv");

        if(choice ==1)
        cout << "The record was sucsessfully Updatetd" << endl;
        else
        cout << "The record has been deleted"<<endl;
    }

}
void DoTransiction(){
    string AccountID;
    cout <<"Enter the Account ID: ";
    cin >> AccountID;
    if(isUnique(AccountID)==false){
        ifstream file ("bank.csv");
        ofstream tempfile("temp.csv");

        if(!file.is_open() || !tempfile.is_open()){
            cout << "Error oppening the files";
            exit(-1);
        }
        string line;
        bool found = false;
        cout << "Press 1 to Retrive and 0 to Add Money";
        int choice;
        cin >> choice;
        cin.ignore();
        
        string newBalance, newRecord;
        double amount;
        if(choice == 1){
            cout << "Enter Amount to Retrive";
            cin >> amount;            
            
        }
        if(choice == 0){
            cout << "Enter Amount to Deposit";
            cin >> amount;            
        }
        int line_counter = 1;
        while(getline(file,line)){
            // string current_id = line.substr(0,line.find(','));   
            if(line.empty()) continue; 
            if (line_counter == 1){
                tempfile << line << "\n";
                line_counter++;
                continue;
            }
            size_t firstComma = line.find(',');
            size_t lastComma = line.find_last_of(',');
            string current_id = line.substr(0, firstComma);
            string name = line.substr(firstComma + 1, lastComma - firstComma - 1);
            
            double balance = stod(line.substr(lastComma + 1));
            if(AccountID == current_id){
                if (choice == 1){
                    newBalance = to_string(balance - amount);
                    newRecord = AccountID + "," + name + "," + newBalance;
                    tempfile<<newRecord<<'\n';
                }
                else if(choice == 0 ){
                    newBalance = to_string(balance + amount);
                    newRecord = AccountID + "," + name + "," + newBalance;
                    tempfile<<newRecord<<"\n";
                }
            }
            else{
                tempfile << line<<"\n";
            }
        }
        file.close();
        tempfile.close();
        remove("bank.csv");
        rename("temp.csv","bank.csv");
        cout << "The record was sucsessfully Updatetd" << endl;
        
    }

} 
int main(){
    cout << "==================================================\n";
    cout << "        MICRO-BANKING SECURE TERMINAL\n";
    cout << "==================================================\n";
    cout << "Interrogating physical COM channels for hardware verification key...\n";

    // Gatekeeper enforcement validation
    if (!verifyHardwareKey()) {
        cout << "\n[ACCESS DENIED]\n";
        cout << "Ledger processing locked.\n";
        cout << "Insert certified ESP32\n";
        return -1; 
    }

    cout << "\n>> INTERLOCK VALIDATED. Ledger operations activated.\n";
initializeDatabase();
while(true){
    
    int choice;
    cout <<"************* Main Menu ******************" << endl;
    cout <<"0. For Exiting"<< endl;
    cout <<"1. For New Accout Creation"<< endl;
    cout <<"2. For Searching Account by ID"<< endl;
    cout <<"3. For Updating Name or Delting an Account" << endl;
    cout <<"4. For Retriving or Depositing Money to a Account"<<endl;
    cout << "______________________________________________"<< endl;
    
    cin >> choice;
    if(choice ==1){
        appendRecord();
    }
    else if(choice == 2){
        searchBy_ID();
    }
    else if(choice == 3){
        updateRecord();
    }
    else if(choice == 4){
        DoTransiction();
    }
    else if(choice == 0){
        break;
    }
}
 
}