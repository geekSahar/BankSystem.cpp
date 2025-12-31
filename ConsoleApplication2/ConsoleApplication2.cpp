#include <iostream> 

#include <fstream>    
#include <string>     
#include <limits>    
#include <vector>
#include <iomanip>

using namespace std;
void showMenu();
void  showTransactionMenu();
void showManageMenu();
void login();


struct stClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool markk = false;
};
struct stUser {
    string Name;
    string Password;
    int  Permission;
    bool markk = false;
    
};
stUser loggedIn;

enum enMainMenu { enlistClient = 1, enaddClient = 2, endeleteClient = 3, enupdateClient = 4, enfindClient = 5, entransaction = 6,enmanage=7, enLogout = 8 };
enum entransactionMenu { enDeposit = 1, enWithrDraw = 2, enTotalBalance = 3, enMain = 4 };
enum enManageMenu { enListUser = 1, enAddUser = 2, enDeleteUser = 3, enUpdateUser = 4,enFindUser=5,enMainMen=6 };
string convertrecordtoline(stClient client, string delim = "##") {
    string cl = "";
    cl += client.AccountNumber + delim;
    cl += client.PinCode + delim;
    cl += client.Name + delim;
    cl += client.Phone + delim;
    cl += to_string(client.AccountBalance);
    return cl;
}
string convertrecordtoData(stUser user, string delim = "##") {
    string us = "";
    us+=user.Name + delim;
    us+= user.Password + delim;
 
    us+= to_string(user.Permission);
    return us;
}

bool markClientForDeletion(string accN, vector <stClient>& v) {
    for (stClient& c : v) {
        if (c.AccountNumber == accN) {
            c.markk = true;
            return true;
        }
    }
    return false;
}
bool markUserForDeletion(string accN, vector <stUser>& v) {
    for (stUser& c : v) {
        if (c.Name == accN) {
            c.markk = true;
            return true;
        }
    }
    return false;
}

void printClient(stClient cl) {
    cout << "AccounNumber: " << cl.AccountNumber << "\n";
    cout << "Pincode: " << cl.PinCode << "\n";
    cout << "Name: " << cl.Name << "\n";
    cout << "Phone: " << cl.Phone << "\n";
    cout << "AccountBalance: " << cl.AccountBalance << "\n";

}
void printUser(stUser cl) {
    cout << "Name User: " << cl.Name << "\n";
    cout << "Password: " << cl.Password << "\n";
    cout << "Permission: " << cl.Permission << "\n";
   

}
void saveintofile(string filename, vector<stClient> v) {
    fstream MyFi;


    MyFi.open(filename, ios::out);
    if (MyFi.is_open()) {
        for (stClient& c : v) {
            if (!c.markk) {
                string line = convertrecordtoline(c);
                MyFi << line << endl;
            }


        }
        MyFi.close();

    }
}
void saveintofileuser(string filename, vector<stUser> v) {
    fstream Users;


    Users.open(filename, ios::out);
    if (Users.is_open()) {
        for (stUser& c : v) {
            if (!c.markk) {
                string line = convertrecordtoData(c);
                Users << line << endl;
            }


        }
        Users.close();

    }
}
void insertIntoFile(stClient& client, string filename) {
    fstream MyFi;


    MyFi.open(filename, ios::out | ios::app);
    if (MyFi.is_open()) {

        string line = convertrecordtoline(client);
        MyFi << line << endl;
        MyFi.close();
    }


}
bool findAccountNumber(vector<stClient> v, string inp) {
    for (stClient& c : v) {
        if (c.AccountNumber == inp) {
            printClient(c);
            return true;
        }
    }
    return false;
}






vector<string> splitString(string s, string delim = "##") {
    int pos = 0;
    string word;
    vector<string> v;
    while ((pos = s.find(delim)) != string::npos) {
        word = s.substr(0, pos);
        if (!word.empty()) {
            v.push_back(word);
        }
        s.erase(0, pos + delim.length());

    }
    if (!s.empty()) {
        v.push_back(s);
    }
    return v;
}

stClient convertlinetorecord(string line) {
    stClient Client;
    vector<string>  v = splitString(line);
    Client.AccountNumber = v[0];
    Client.PinCode = v[1];
    Client.Name = v[2];
    Client.Phone = v[3];
    Client.AccountBalance = stod(v[4]);
    return Client;

}
stUser convertDatatorecord(string line) {
    stUser User;
    vector<string>  v = splitString(line);
    User.Name = v[0];
    User.Password = v[1];
    User.Permission= stoi(v[2]);
   
    return User;

}
vector<stClient> getLinesfromFile(string filename) {
    fstream MyFi;
    string line;
    stClient client;
    vector<stClient> v;
    MyFi.open(filename, ios::in);
    if (MyFi.is_open()) {

        while (getline(MyFi, line)) {
            if (line.empty()) continue;
            client = convertlinetorecord(line);

            v.push_back(client);
        }
        MyFi.close();

    }
    return v;

}
vector<stUser> getUsersfromFile(string filename) {
    fstream Users;
    string line;
    stUser user;
    vector<stUser> v;
    Users.open(filename, ios::in);
    if (Users.is_open()) {

        while (getline(Users, line)) {
            if (line.empty()) continue;
            user = convertDatatorecord(line);

            v.push_back(user);
        }
        Users.close();

    }
    return v;

}
enMainMenu readchoice() {
    short m=0;
    while (m < 1 || m>8) {
        cout << "choose what do you want to do?[1 to 8]";
        cin >> m;
    }
    return (enMainMenu)m;
}
bool CheckAccessPermission(int permission) {
    if ((loggedIn.Permission & permission) == -1) {
        return true;
    }
    if ((loggedIn.Permission & permission) == permission) {
        return true;
    }
    return false;
}
void AccessDeniedMessage() { cout << "\n------------------------------------\n";    
cout << "Access Denied, \nYou dont Have Permission To Do this.";    
cout << "\n------------------------------------\n"; }
void printData() {
    if (!CheckAccessPermission(1)) {
        AccessDeniedMessage();
        return;
    }
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    cout << "\t\t\t\tClient size(" << v.size() << ")\n";
    cout << "______________________________________________________________________________________\n";

    cout << left << setw(15) << "AccountNumber"
        << setw(15) << "PinCode"
        << setw(20) << "Name"
        << setw(15) << "Phone"
        << setw(20) << "AccountBalance\n";
    cout << "______________________________________________________________________________________\n";
    for (stClient& c : v) {

        cout << left << setw(15) << c.AccountNumber
            << setw(15) << c.PinCode
            << setw(20) << c.Name
            << setw(15) << c.Phone
            << setw(20) << c.AccountBalance;
        cout << "\n";
    }

}
void listUserScreen() {
    vector<stUser> v = getUsersfromFile("Users.txt");
    cout << "\t\t\t\tUsers size(" << v.size() << ")\n";
    cout << "______________________________________________________________________________________\n";

    cout << left << setw(15) << "User Name"
        << setw(15) << "Password"
        << setw(20) << "Permissions";
    cout << "\n";
    cout << "______________________________________________________________________________________\n";
    for (stUser& c : v) {

        cout << left << setw(15) << c.Name
            << setw(15) << c.Password
            << setw(20) << c.Permission;
           
        cout << "\n";
    }

}
bool findClient(string ac, string filename) {
    fstream MyFi;
    string line;
    stClient client;
    vector<stClient> v;
    MyFi.open(filename, ios::in);
    if (MyFi.is_open()) {
    while(getline(MyFi,line)){
        client = convertlinetorecord(line);
        if (client.AccountNumber == ac) {
            MyFi.close();
            return true;
        
        }
    
    }
    
    }
    return false;
}
stClient ReadNewClient() {

    stClient Client;

    cout << " \nEnter AccountNumber? ";

    getline(cin >> ws, Client.AccountNumber);
    while (findClient(Client.AccountNumber, "MyFi.txt")) {
        cout << "it s already exist";


        getline(cin >> ws, Client.AccountNumber);
    }
    cout << " \nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;

}
bool findUser(string ac, string filename) {
    fstream User;
    string line;
    stUser user;
    vector<stUser> v;
    User.open(filename, ios::in);
    if (User.is_open()) {
        while (getline(User, line)) {
            user = convertDatatorecord(line);
            if (user.Name == ac) {
                User.close();
                return true;

            }

        }

    }
    return false;
}
stUser ReadNewUser() {

    stUser User;
    char access;
    char acc;
    cout << " \nEnter Name? ";

    getline(cin >> ws, User.Name);
    while (findUser(User.Name, "Users.txt")) {
        cout << "it s already exist";


        getline(cin >> ws, User.Name);
    }
    cout << " \nEnter Password? ";
    getline(cin >> ws, User.Password);
    cout << "do you want to give  full access : ";
    cin >> access;
    if (access== 'y' || access == 'Y') {
        User.Permission = -1;
    }else {
            int l=0;
            cout << "do you want to give  access to: ";
        cout << "Show Client List(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1<<0;
        }
        cout << "Add New Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 1;
        }
        cout << "Delete Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 2;
        }
        cout << "Update Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 3;
        }
        cout << "Find Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 4;
        }

        cout << "Transaction(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 5;
        }
       
        cout << "Manage User(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 6;
        }

        User.Permission = l;
    
}
    
    return User;

}


stClient ReadClient(string an) {

    stClient Client;

   

    Client.AccountNumber=an;
   
    cout << " \nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;

}
stUser ReadUser(string an) {

    stUser User;
    char access, acc;


    User.Name = an;

    cout << " \nEnter Password? ";
    getline(cin >> ws, User.Password);
    cout << "do you want to give  full access : ";
    cin >> access;
    if (access == 'y' || access == 'Y') {
        User.Permission = -1;
    }
    else {
        int l = 0;
        cout << "do you want to give  access to: ";
        cout << "Show Client List(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 0;
        }
        cout << "Add New Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 1;
        }
        cout << "Delete Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 2;
        }
        cout << "Update Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 3;
        }
        cout << "Find Client(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 4;
        }

        cout << "Transaction(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 5;
        }

        cout << "Manage User(y/n)\n";
        cin >> acc;
        if (acc == 'y' || acc == 'Y') {
            l |= 1 << 6;
        }

        User.Permission = l;

    }

    return User;

}
string Readaccountnumber() {
    cout << "please enter accountnumber";
    string m;
    cin >> m;
    return m;

}
string Readnameuser() {
    cout << "please enter UserName ";
    string m;
    cin >> m;
    return m;

}
bool findc(string an,vector<stClient> v,stClient &cl) {
    for (stClient &l : v) {
        if (l.AccountNumber == an) {
            cl = l;
            return true;
        }
    
    }
    return false;
}
bool findUs(string an, vector<stUser> v, stUser& cl) {
    for (stUser& l : v) {
        if (l.Name == an) {
            cl = l;
            return true;
        }

    }
    return false;
}
void deleteclient(string an,vector<stClient> v) {
    stClient client;
    char ag;
    if (findc(an, v, client)) {
        printClient(client);
        cout << "do you awant to delete(y\n): ";
        cin >> ag;
        if(ag == 'y') {
            markClientForDeletion(an,v);
            saveintofile("MyFi.txt", v);
            v = getLinesfromFile("MyFi.txt");
            cout << "succes";
        }
       
    }

}
void deleteuser(string an, vector<stUser> v) {
    stUser user;
    char ag;
    if (findUs(an, v, user)) {
        printUser(user);
        cout << "do you awant to delete(y\n): ";
        cin >> ag;
        if (ag == 'y') {
            markUserForDeletion(an, v);
            saveintofileuser("Users.txt", v);
            v = getUsersfromFile("Users.txt");
            cout << "succes";
        }

    }

}
void deleteUsers() {
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Delete User\n";
    cout << "--------------------------------------------------\n";
    vector<stUser> v = getUsersfromFile("Users.txt");
    string an = Readnameuser();
    if (an == "Admin") {
        cout << "You can't delete Admin";
        return ;
    }
    
    deleteuser(an, v);

}
void deleteClients() {
    if (!CheckAccessPermission(3)) {
        AccessDeniedMessage();
        return;
    }
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Delete Client\n";
    cout << "--------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    string an = Readaccountnumber();
    deleteclient(an,v);

}
void findonly() {
    if (!CheckAccessPermission(5)) {
        AccessDeniedMessage();
        return;
    }
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Client\n";
    cout << "--------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    string an = Readaccountnumber();
    stClient client;
    if (findc(an, v, client)) {
        printClient(client);
    }
    else {
        cout << "not found";
    }


}
void finduser() {
    cout << "\n--------------------------------------------------\n";
    cout << left << setw(15) << "User\n";
    cout << "--------------------------------------------------\n";
    vector<stUser> v = getUsersfromFile("Users.txt");
    string an = Readnameuser();
    stUser user;
   
    if (findUs(an, v, user)) {
        printUser(user);
    }
    else {
        cout << "not found";
    }


}

void updateclient(string accN, vector<stClient>& v) {
    char accept;
    stClient c;
    if (findc(accN, v, c)) {
        printClient(c);

        cout << "Do you want to update this client? (y/n): ";
        cin >> accept;
        if (accept == 'y' || accept == 'Y') {
            stClient client = ReadClient(accN);
            for (stClient& c : v) {
                if (c.AccountNumber == accN) {
                    c = client;
                    break;
                }

            }


            saveintofile("MyFi.txt", v);
            cout << "good";

        }

    }
    else {
        cout << "not found";
        
    }
}

void updateuser(string accN, vector<stUser>& v) {
    char accept;
    stUser c;
    if (findUs(accN, v, c)) {
        printUser(c);

        cout << "Do you want to update this User? (y/n): ";
        cin >> accept;
        if (accept == 'y' || accept == 'Y') {
            stUser user = ReadUser(accN);
            for (stUser& c : v) {
                if (c.Name == accN) {
                    c = user;
                    break;
                }

            }


            saveintofileuser("Users.txt", v);
            

        }

    }
    else {
        cout << "not found";

    }
}
void endssecreen() {
    cout << "------------";
    cout << "ends";
    cout << "---------------";
}
void updateUsers() {
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Update New User\n";
    cout << "--------------------------------------------------\n";
    vector<stUser> v = getUsersfromFile("Users.txt");
    string an = Readnameuser();
    updateuser(an, v);

}
void updateClients() {
    if (!CheckAccessPermission(4)) {
        AccessDeniedMessage();
        return;
    }
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Update New Client\n";
    cout << "--------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    string an = Readaccountnumber();
    updateclient(an, v);

}
void adddata(string filename, string data) {
    fstream MyFi;
   
    stClient client;
    vector<stClient> v;
    MyFi.open(filename, ios::out | ios::app);
    if (MyFi.is_open()) {
    
        MyFi<< data;
   
    }

    MyFi.close();
}
void addClient() {
    stClient client = ReadNewClient();
    adddata("MyFi.txt", convertrecordtoline(client));
}
void addClients() {
    char l;
    do {
        cout << "Adding";
        addClient();
        cout << "Client added successfuly,please do you want to add ne client enter yes or no (y\n)";
        cin >> l;

    } while (l == 'Y' || l == 'y');

}
    void addUs(string filename, string data) {
        fstream User;

        stUser user;
        vector<stUser> v;
        User.open(filename, ios::out | ios::app);
        if (User.is_open()) {
            User << "\n";

            User << data;

        }

        User.close();
    }
void addUser() {
    stUser user = ReadNewUser();
    addUs("Users.txt", convertrecordtoData(user));
}
void addUsers() {
    char l;
    do {
        cout << "Adding";
        addUser();
        cout << "User added successfuly, do you want to add new user enter yes or no (y\n)";
        cin >> l;

    } while (l == 'Y' || l == 'y');
    
}
void NewClient() {
    if (!CheckAccessPermission(2)) {
        AccessDeniedMessage();
        return;
    }
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Add New Client\n";
    cout << "--------------------------------------------------\n";
    addClients();
}
void NewUser() {
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "Add New User\n";
    cout << "--------------------------------------------------\n";
    addUsers();
}
void gobacktoMenu() {
    cout << "\t\tpress\n";
    system("pause>0");
    system("cls");
    showMenu();
}
void gotoBacktransactionMainMenu() {

    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    showTransactionMenu();
}
void gotoBackmanageMainMenu() {

    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    showManageMenu();
}
void  totalbalanceScreen() {
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    double s= 0;
    cout << "\t\t\t\tClient size(" << v.size() << ")\n";
    cout << "______________________________________________________________________________________\n";

    cout << left << setw(15) << "AccountNumber"
      
        << setw(20) << "Name"
      
        << setw(20) << "AccountBalance\n";
    cout << "______________________________________________________________________________________\n";
    if (v.size() == 0) {
        cout << "\t\tNo clients availble";
    }
    else {
        for (stClient& c : v) {

            cout << left << setw(15) << c.AccountNumber

                << setw(20) << c.Name

                << setw(20) << c.AccountBalance;
            s += c.AccountBalance;
            cout << "\n";
        }
        cout << "--------------------------------------------------------------------------\n";
        cout << "total= " << s;
    }

}
void deposittransaction(string accN,vector<stClient> v,int amount) {
    char again;
    cout << "do you want (y/n)";
    cin >> again;
    if (again == 'y' || again == 'Y') {
        for (stClient& c : v) {
            if (c.AccountNumber == accN) {
                c.AccountBalance += amount;
                saveintofile("MyFi.txt", v);
                cout << "your balance is " << c.AccountBalance;
                break;
            }
        }
    }
}
void depositScreen() {
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "deposit Client\n";
    cout << "--------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    stClient cl;
    string accN;
    cout << "please enter AcounNumber? ";
    cin >> accN;

    while (!findc(accN, v, cl)) {
        cout << "not exist";
        cin >> accN;
    }

    printClient(cl);
    int  amount;
    cout << "enter Amount? ";
    cin >> amount;
    deposittransaction(accN, v, amount);

}

void withrdrawScreen() {
    cout << "--------------------------------------------------\n";
    cout << left << setw(15) << "withrdraw Client\n";
    cout << "--------------------------------------------------\n";
    vector<stClient> v = getLinesfromFile("MyFi.txt");
    stClient cl;
    string accN;
    cout << "please enter AcounNumber? ";
    cin >> accN;

    while (!findc(accN, v, cl)) {
        cout << "not exist";
        cin >> accN;
    }

    printClient(cl);
    int  amount;
    cout << "enter Amount? ";
    cin >> amount;
    deposittransaction(accN, v, amount*(-1));

}
void performanceTransactionMenu(entransactionMenu option) {
  
    switch (option) {
    case entransactionMenu::enDeposit:
    {
        system("cls");
        depositScreen();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enWithrDraw:
    {
        system("cls");
        withrdrawScreen();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enTotalBalance:
    {
        system("cls");
        totalbalanceScreen();
        gotoBacktransactionMainMenu();
        break;
    }
    case entransactionMenu::enMain:
    {
        system("cls");
        showMenu();
        break;
    }



    }
}
void performanceManageMenu(enManageMenu option) {

    switch (option) {
    case enManageMenu::enListUser:
    {
        system("cls");
       listUserScreen();
        gotoBackmanageMainMenu();
        break;
    }
    case enManageMenu::enAddUser:
    {
        system("cls");
        NewUser();
        gotoBackmanageMainMenu();
        break;
    }
    case enManageMenu::enDeleteUser:
    {
        system("cls");
        deleteUsers();
        gotoBackmanageMainMenu();
        break;
    }
    case enManageMenu::enUpdateUser:
    {
        system("cls");
        updateUsers();
        gotoBackmanageMainMenu();
        
        break;
    }
    case enManageMenu::enFindUser:
    {
        system("cls");
        finduser();
        gotoBackmanageMainMenu();
        
        break;
    }
    case enManageMenu::enMainMen:
    {
        system("cls");
        showMenu();
        break;
    }

    }
}

short readchoicetransaction() {
    short m=0;
    while (m < 1 || m>4) {
        cout << "choose what do you want to do?[1 to 4]";
        cin >> m;
    }
    return m;
}
short readchoicemanageusers() {
    short m=0;
    while (m < 1 || m>6) {
        cout << "choose what do you want to do?[1 to 6]";
        cin >> m;
    }
    return m;
}
void showTransactionMenu() {
    if (!CheckAccessPermission(6)) {
        AccessDeniedMessage();
        return;
    }
    system("cls");
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t Transaction Menu Screen\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t [1] Deposit.\n";
    cout << "\t\t [2] withrdraw.\n";
    cout << "\t\t [3] Total Balances.\n";
    cout << "\t\t [4] Main Menu.\n";

    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    performanceTransactionMenu((entransactionMenu)readchoicetransaction());
}
void showManageMenu() {
    if (!CheckAccessPermission(7)) {
        AccessDeniedMessage();
        return;
    }
    system("cls");
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t Manage Menu Screen\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t [1] List Users.\n";
    cout << "\t\t [2] Add New User.\n";
    cout << "\t\t [3] Delete User.\n";
    cout << "\t\t [4] Update User.\n";
    cout << "\t\t [5] Find User.\n";
    cout << "\t\t [6] Main Menu.\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    performanceManageMenu((enManageMenu)readchoicemanageusers());
}

void performanceMenu(enMainMenu option) {
 

   
    switch (option) {
    case enMainMenu::enlistClient:
    {
        
            system("cls");
            printData();
            gobacktoMenu();
        
       
        break;


    }
    case enMainMenu::enaddClient:
    {
    
        system("cls");
        NewClient();
       
       
        gobacktoMenu();
        break;
    }
    case enMainMenu::endeleteClient:
    {
            system("cls");
            deleteClients();
            gobacktoMenu();
        
        break;
    }
    case enMainMenu::enupdateClient:
    {
      
            system("cls");
            updateClients();
            gobacktoMenu();
       
        break;
    }
    case enMainMenu::enfindClient:
    {
          system("cls");
            findonly();
            gobacktoMenu();
       
        break;
    } 
    case enMainMenu::entransaction:
    {
       
     
            system("cls");
            showTransactionMenu();
        
      
        gobacktoMenu();
        break;
    }
    case enMainMenu::enmanage:
    {
        system("cls");
        showManageMenu();
        gobacktoMenu();

        break;
    }
    case enMainMenu::enLogout:
    {
        system("cls");
        login();
       
        break;
    }
    }
}
void showMenu() {
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t\t Main Menue Screen\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    cout << "\t\t [1] Show Client List.\n";
    cout << "\t\t [2] Add New Client.\n";
    cout << "\t\t [3] Delete Client.\n";
    cout << "\t\t [4] Update Client Info.\n";
    cout << "\t\t [5] Find Client.\n";
    cout << "\t\t [6] Transaction.\n";
    cout << "\t\t [7] Manage Users.\n";
    cout << "\t\t [8] Logout.\n";
    cout << "----------------------------------------------------------\n";
    cout << "----------------------------------------------------------\n";
    performanceMenu((enMainMenu)readchoice());

}
bool findbyuserinfo(string username, string  password,string filename,stUser &loggedIn){
fstream User;
string line;
stUser user;
vector<stUser> v;
User.open(filename, ios::in);
if (User.is_open()) {
    while (getline(User, line)) {
        user = convertDatatorecord(line);
        if (user.Name == username && user.Password == password) {
            loggedIn = user;
            User.close();
            return true;

        }

    }

}
return false;
}

bool existence(string username,string password) {

    if (findbyuserinfo(username, password, "Users.txt", loggedIn)) {
        return true;
    }
    else {
        return false;
    }
}
void log() {
    cout << "\n--------------------------------------------------";
    cout << "\n--------------------------------------------------\n";
    cout << left << setw(12) << "\nLogin\n";
    cout << "\n--------------------------------------------------";
    cout << "\n--------------------------------------------------\n";
}
void login() {
   bool  loginpass = true;
    while (true) {
        system("cls");
        log();
        if (!loginpass) {
            cout << "Invalid Username/Password\n";
        }
        cout << "\nplease enter username: ";
        string username;
        getline(cin >> ws, username);

        cout << "\nplease enter password: ";
        string password;
        getline(cin, password);

        if (existence(username, password)) {
            system("cls");
            showMenu();
            return;
        }
        loginpass = false;
            
       
            

            
        
       
    }
  
}










int main() {
    login();
    system("pause>0");
 

}
