//Connor Forystek
//October 5, 2025.
// Purpose: Create a Bank Account system to simulate basic banking operations and further enhance the management system
//Assignment: Lab Activities: Objects and Classes 2

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
using namespace std;

//This section holds everything that is associated with the BankAccount class
class BankAccount {
    private:
        string accountNumber;
        string accountHolderName;
        double balance;
        int* _data;
        int _size;

    public:
    BankAccount(string accountNumber, string accountHolderName, double balance) {}
    BankAccount();

    // Destructor
    ~BankAccount()
    {
        delete[] _data;
    }
    // Copy Constructor
    BankAccount(const BankAccount& other)
    {
        //_data = new int[_size];
        //for (int i = 0; i < _size; i++) {
        //    _data[i] = other._data[i];
        //}
        accountNumber = other.accountNumber;
        accountHolderName = other.accountHolderName;
        balance = other.balance;

    }
    //Copy Assignment Operator
    BankAccount& operator=(const BankAccount& other)
    {
        if (this == &other) {
            return *this;
        }

        delete[] _data;

        accountNumber = other.accountNumber;
        accountHolderName = other.accountHolderName;
        balance = other.balance;

        _data = new int[_size];
        for (int i = 0; i < _size; i++) {
            _data[i] = other._data[i];
        }
        return *this;
    }

    BankAccount& operator+=(double amount)
    {
        if (balance > 0) {
            balance += amount;
        }
        else {
            cout << "Your account's balance does not have enough money" << endl;
        }
        balance += amount;
        return *this;
    }
    BankAccount& operator-=(double amount)
    {
        if (balance > 0) {
            balance -= amount;
        }
        else {
            cout << "Your account's balance does not have enough money" << endl;
        }
        return *this;
    }
    bool operator==(const BankAccount& other) const {
        return accountNumber == other.accountNumber;
    }
    bool operator<(const BankAccount& other) const {
        return balance < other.balance;
    }
    bool operator>(const BankAccount& other) const {
        return balance > other.balance;
    }

    static void printAccount(const BankAccount& account) {
        cout << "AccountNumber: " << account.accountNumber << endl;
        cout << "AccountHolderName: " << account.accountHolderName << endl;
        cout << "Balance: " << account.balance << endl;
    }

    static BankAccount createAccountFromInput() {
        string tempNum;
        string tempHolderName;
        double tempBalance;

        cout << "Enter an account number" << endl;
        cin >> tempNum;
        cout << "Enter an account holder name" << endl;
        cin >> tempHolderName;
        cout << "Enter an balance" << endl;
        cin >> tempBalance;
        return BankAccount(tempNum, tempHolderName, tempBalance);

    }

    string name;
    string number;

    //This section allows the user to get the account number
    string getAccountNumber() const {
        return number;
    }
    //This section allows the user to get the account holder name
    string getAccountHolderName() const {
        return name;
    }
    //This section allows the user to get the balance
    double getBalance() const {
        return balance;
    }
    //This section allows the user to change the current holder name for the account
    void setAccountHolderName(string accountHolderName) {
        name = accountHolderName;
    }
    //This section allows the user to change the current account number
    void setAccountNumber(string accountNumber) {
        number = accountNumber;
    }
    //This section allows the user to deposit a certain amount into the account
    void deposit(double amount) {
        balance += amount;
    }
    //This section allows the user to withdraw a certain amount into the account
    void withdraw(double amount) {
        balance -= amount;
    }



};
//This section is the default constructor for the BankAccount class and holds the default value for the private variables
BankAccount::BankAccount() {
    balance = 0;
    number = "Unknown";
    name = "Unknown";
}

//This section displays the menu and makes sure that only digits are inputted
int displayMenu() {
    cout << "Option 1: Change Account Holder Name" << endl;
    cout << "Option 2: Deposit Amount" << endl;
    cout << "Option 3: Withdraw Amount" << endl;
    cout << "Option 4: Display Account Number, Account Holder Name, and Balance" << endl;
    cout << "Option 5: Create a new Account" << endl;
    cout << "Option 6: Change Account Number" << endl;
    cout << "Option 7: Quit" << endl;

    int choice;
    cin >> choice;
    while (choice == 0) {
        cout << "That is an invalid input. Clearing your input" << endl;
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout <<"Invalid choice" << endl;
        cout <<"Enter another choice between 1 and 6" << endl;
        cout << "Option 1: Change Account Holder Name" << endl;
        cout << "Option 2: Deposit Amount" << endl;
        cout << "Option 3: Withdraw Amount" << endl;
        cout << "Option 4: Display Account Number, Account Holder Name, and Balance" << endl;
        cout << "Option 5: Create a new Account" << endl;
        cout << "Option 6: Change Account Number" << endl;
        cout << "Option 7: Quit" << endl;
        cin >> choice;
    }
    return choice;
}
int main() {
    //This section is where the vector account is initialized
    vector<BankAccount> account;
    BankAccount currentAccount;
    int input;
    string currentAccountNumber;
    double balanceChange = 0;
    string currentAccountHolderName;
    bool hasData = false;
    //This section is the loop that activates and runs the menu
    do {
        input = displayMenu();
        switch (input) {
            //This case calls the section in the BankAccount class to change the account holder name
            case 1:
                cout << "Please enter new Account Holder Name" << endl;
                cin >> currentAccountHolderName;
                currentAccount.setAccountHolderName(currentAccountHolderName);
                account.push_back(currentAccount);
                cout << "Account Holder Name Changed" << endl;
                break;
            //This case calls the section in the BankAccount class to deposit an amount of money into the bank account and states that there is a balance
            case 2:
                cout << "How much money are you depositing today?" << endl;
                cin >> balanceChange;
                currentAccount.deposit(balanceChange);
                cout << "You have deposited $" << balanceChange << endl;
                hasData = true;
                break;
            //This section makes asks to make sure that there is a balance first then allows the user to withdraw if it is less than or equal to the current balance
            case 3:
                if (hasData == false) {
                    std::cout << "Please Enter A Balance First" << std::endl;
                    break;
                }
                cout << "How much money are you withdrawing today?" << endl;
                cin >> balanceChange;
                if (balanceChange > currentAccount.getBalance()) {
                    cout << "You are trying to withdraw an amount of money that you do not own. Please try again." << endl;
                    break;
                }
                currentAccount.withdraw(balanceChange);
                cout << "You have withdrawn $" << balanceChange << endl;
                break;
            //This section allows the user to check what the account's details are
            case 4:
                void printAccount();
                break;
            case 5:
                BankAccount createAccountFromInput();
                break;
            //This section allows the user to input a new account number and change it
            case 6:
                cout << "Please enter new Account Number" << endl;
                cin >> currentAccountNumber;
                currentAccount.setAccountNumber(currentAccountNumber);
                account.push_back(currentAccount);
                cout << "Account Number Changed" << endl;
                break;
            case 7:
                //This section exits the code when 7 is received
                cout << "Exiting The Banking Program." << endl;
                cout << "Goodbye!" << endl;
                break;
            default:
                //This section makes sure that the input is between 1-7
                cout << "That is an invalid choice. Please choose 1-7" << endl;
                break;
        }

    }while (input != 7); //This section ends the do / while loop when 7 is inputted

    return 0;
}