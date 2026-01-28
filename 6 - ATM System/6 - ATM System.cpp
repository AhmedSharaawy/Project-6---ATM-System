
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

const string ClientsFileName = "Clients.txt";


enum enMainMenueScreen
{
    eQuickWithDraw = 1,
    eNormalWithDraw = 2,
    eDeposit = 3,
    eCheckBalance = 4,
    eLogout = 5
};

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

sClient CurrentClient;

short ReadChooseNumberATMMainMenue()
{
    short Number;

    cout << "Choose What do you want to do ? [1 To 5] : ";
    cin >> Number;

    return Number;
}

short ReadChooseQuickWithDraw()
{
    short Number;

    cout << "Please What WithDraw Fom [1] To [8] ? ";
    cin >> Number;

    return Number;
}

double ReadDepositAmount()
{
    double DepositAmount;

    cout << "Please enter Deposit Amount : ";
    cin >> DepositAmount;

    return DepositAmount;
}

short ReadWithDrawAmount()
{
    short Amount;
    
    cout << "Enter an Amount Multible of 5's : ";
    cin >> Amount;

    while (Amount % 5 != 0)
    {
        cout << "Enter an Amount Multible of 5's : ";
        cin >> Amount;
    }

    return Amount;
}


vector<string> SplitString(string st, string Delim)
{
    vector<string> vClients;

    string sWord = "";
    size_t Pos;

    while ((Pos = st.find(Delim)) != std::string::npos)
    {
        sWord = st.substr(0, Pos);

        if (sWord != "")
        {
            vClients.push_back(sWord);
        }

        st.erase(0, Pos + Delim.length());

    }

    if (st != "")
    {
        vClients.push_back(st);

    }

    return vClients;
}

string ConvertRecordToLine(sClient Client, string Seperetor = "#//#")
{
    string ClientRecord = "";

    ClientRecord += Client.AccountNumber + Seperetor;
    ClientRecord += Client.PinCode + Seperetor;
    ClientRecord += Client.Name + Seperetor;
    ClientRecord += Client.Phone + Seperetor;
    ClientRecord += to_string(Client.AccountBalance);

    return ClientRecord;
}


sClient ConvertLineToRecord(string line, string Seperator = "#//#")
{
    sClient Client;

    vector <string> vClientData = SplitString(line, Seperator);


    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;

}

vector<sClient> LoadClientsDataFromFile(string FileName)
{
    vector<sClient> vClients;

    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);

            vClients.push_back(Client);

        }
        MyFile.close();
    }

    return vClients;
}

void SaveDataLineToFile(string FileName, vector<sClient> vClients)
{
    fstream MyFile;

    MyFile.open(FileName, ios::out);  // Over Write

    string DataLine;

    if (MyFile.is_open())
    {
        for (sClient C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(C);

                MyFile << DataLine << endl;

            }
        }
        MyFile.close();
    }

}

bool DepositScreen(string AccountNumber,double Amount, vector<sClient>& vClients)
{
    char Answer = 'n';
    sClient Client;

    cout << "\n\nAre you sure you want Perform This Transaction ? y/n ? ";
    cin >> Answer;

    if (Answer == 'y' || Answer == 'Y')
    {
        for (sClient& s : vClients)
        {
            if (s.AccountNumber == AccountNumber)
            {
                s.AccountBalance += Amount;
                Client = s;

                SaveDataLineToFile(ClientsFileName, vClients);
                cout << "\nDone Successfully , New Balanc is " << s.AccountBalance << endl;
                break;
            }
        }

        return true;
    }
    else
        return false;

}

void PerformDeposit()
{
    int DepositAmount = ReadDepositAmount();

    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    DepositScreen(CurrentClient.AccountNumber, DepositAmount, vClient);
    CurrentClient.AccountBalance += DepositAmount;

}

void PrintDepositScreen()
{
    cout << "==============================================\n";
    cout << "\t\tDeposit Screen" << endl;
    cout << "==============================================\n";

    PerformDeposit();
}

void PrintNormalWithDrawScreen();

void PerformNormalWithDrawScreen()
{
    int WithDrawBalance = ReadWithDrawAmount();

    if (WithDrawBalance > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance, make another choice.\n";
        cout << "Press Anykey to continue...";

        system("pause>0");
        system("cls");
        PrintNormalWithDrawScreen();
        return;
    }

    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    DepositScreen(CurrentClient.AccountNumber, WithDrawBalance * -1, vClient);
    CurrentClient.AccountBalance -= WithDrawBalance;
}

void PrintNormalWithDrawScreen()
{
    system("cls");
    cout << "==============================================\n";
    cout << "\t\tNormal WithDraw Screen" << endl;
    cout << "==============================================\n";

    PerformNormalWithDrawScreen();
}


void PrintCheckBalanceScreen()
{
    cout << "==============================================\n";
    cout << "\t\tCheck Balance Screen" << endl;
    cout << "==============================================\n\n";

    cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;
}


short GetQuiCkWithDrawAmount(short QuickWithDraw)
{
    switch (QuickWithDraw)
    {
    case 1 :
        return 20;
    case 2:
        return 50;
    case 3:
        return 100;
    case 4:
        return 200;
    case 5:
        return 400;
    case 6:
        return 600;
    case 7:
        return 800;
    case 8:
        return 1000;
    }
}

void PrintQuickWithDraw();

void PerformQuickWithDraw(short QuickWithDraw)
{
    if (QuickWithDraw == 9)
        return;

    short WithDrawBalance = GetQuiCkWithDrawAmount(QuickWithDraw);

    if (WithDrawBalance > CurrentClient.AccountBalance)
    {
        cout << "\nThe amount exceeds your balance, make another choice.\n";
        cout << "Press Anykey to continue...";

        system("pause>0");
        PrintQuickWithDraw();
        return;
    }
    
    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    DepositScreen(CurrentClient.AccountNumber, WithDrawBalance * -1, vClient);
    CurrentClient.AccountBalance -= WithDrawBalance;
}

void PrintQuickWithDraw()
{
    cout << "==============================================\n";
    cout << "\t\tQuick WithDraw\n";
    cout << "==============================================\n";

    cout << "\t[1] 20" << "\t\t[2] 50" << endl;
    cout << "\t[3] 100" << "\t\t[4] 200" << endl;
    cout << "\t[5] 400" << "\t\t[6] 600" << endl;
    cout << "\t[7] 800" << "\t\t[8] 1000" << endl;
    cout << "\t[9] Exit" << endl;
    cout << "==============================================\n";
    
    cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;
    PerformQuickWithDraw(ReadChooseQuickWithDraw());
}

void PrintATMMainMinueScreen();

void GoBackToATMMainMenueScreen()
{
    cout << "\nPress any Key Go To Back Transactions Menue ...";
    system("pause>0");

    system("cls");
    PrintATMMainMinueScreen();
}

void PerformATMMainMenueScreen(enMainMenueScreen MainMenue);

void PrintATMMainMinueScreen()
{
    system("cls");

    cout << "==============================================\n";
    cout << "\t\tATM Main Minue Screen\n";
    cout << "==============================================\n";

    cout << "\t[1] Quick WithDraw" << endl;
    cout << "\t[2] Normal WithDraw" << endl;
    cout << "\t[3] Deposit" << endl;
    cout << "\t[4] CheckBalance" << endl;
    cout << "\t[5] Logout" << endl;

    cout << "==============================================\n";

    PerformATMMainMenueScreen((enMainMenueScreen)ReadChooseNumberATMMainMenue());
}

void Login();

void PerformATMMainMenueScreen(enMainMenueScreen MainMenue)
{
    switch (MainMenue)
    {
    case enMainMenueScreen::eQuickWithDraw:
    {
        system("cls");
        PrintQuickWithDraw();
        GoBackToATMMainMenueScreen();
        break;
    }

    case enMainMenueScreen::eNormalWithDraw:
    {
        system("cls");
        PrintNormalWithDrawScreen();
        GoBackToATMMainMenueScreen();
        break;
    }

    case enMainMenueScreen::eDeposit:
    {
        system("cls");
        PrintDepositScreen();
        GoBackToATMMainMenueScreen();
        break;
    }

    case enMainMenueScreen::eCheckBalance:
    {
        system("cls");
        PrintCheckBalanceScreen();
        GoBackToATMMainMenueScreen();
        break;
    }

    case enMainMenueScreen::eLogout:
    {
        system("cls");
        Login();
    }
    }
}

bool FindClientByAccountNumberAndPinCode(string AccountNmber, string PinCode, sClient& Client)
{
    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);

    for (sClient c : vClient)
    {
        if (c.AccountNumber == AccountNmber && c.PinCode == PinCode)
        {
            Client = c;

            return true;
        }
    }

    return false;
}

bool LoadClientInfo(string AccountNumber, string PinCode)
{
    if (FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient))
        return true;
    else
        return false;
}

void Login()
{
    bool LoginFaild = false;
    string AccountNumber, PinCode;

    do
    {
        system("cls");

        cout << "==============================================\n";
        cout << "\t\tLogin Screen" << endl;
        cout << "==============================================\n";

        if (LoginFaild)
        {
            cout << "Invlaid AccountNumber / PinCode ! " << endl;
        }

        cout << "Enter Account Number : ";
        cin >> AccountNumber;

        cout << "Enter PinCode : ";
        cin >> PinCode;

        LoginFaild = !LoadClientInfo(AccountNumber, PinCode);


    } while (LoginFaild);

    PrintATMMainMinueScreen();
}

int main()
{
    Login();

}
