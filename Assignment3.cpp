#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cstdlib>
#include <limits>

using namespace std;

// ---------- Base & Derived (Inheritance + Polymorphism) ----------
class Account {
protected:
    string holderName;
    long long accountNumber;
    double balance;

public:
    Account(string name, long long accNo, double initial)
        : holderName(std::move(name)), accountNumber(accNo), balance(initial) {}

    virtual ~Account() = default;

    long long getAccountNumber() const { return accountNumber; }
    string getHolderName() const { return holderName; }

    virtual void deposit(double amount) {
        balance += amount;
    }

    virtual bool withdraw(double amount) {
        if (amount > balance) return false;  // simple no-overdraft rule
        balance -= amount;
        return true;
    }

    virtual double getBalance() const { return balance; }

    // Polymorphic display (not strictly needed, but illustrative)
    virtual void printSummary() const {
        cout << "Account #" << accountNumber
            << " | Name: " << holderName
            << " | Balance: $" << fixed << setprecision(2) << balance << "\n";
    }
};

// A simple concrete account type
class CheckingAccount : public Account {
public:
    using Account::Account; // inherit constructor
    // Could override behavior here if needed
};

// ---------- Simple Bank holding an ARRAY of accounts ----------
struct Bank {
    static const int MAX_ACCOUNTS = 100;  // array size per spec spirit
    Account* accounts[MAX_ACCOUNTS] = { nullptr };
    int count = 0;

    ~Bank() {
        for (int i = 0; i < count; ++i) delete accounts[i];
    }

    // Generate a pseudo-unique 8-digit account number
    long long generateAccountNumber() const {
        // Ensure first digit isn't 0
        long long num = 10000000 + (rand() % 90000000);
        // Try to avoid collisions
        for (int tries = 0; tries < 5; ++tries) {
            if (findByNumber(num) == -1) return num;
            num = 10000000 + (rand() % 90000000);
        }
        // Fallback linear search for a free number (rarely used)
        long long base = 10000000;
        while (findByNumber(base) != -1) ++base;
        return base;
    }

    int findByNumber(long long accNo) const {
        for (int i = 0; i < count; ++i) {
            if (accounts[i] && accounts[i]->getAccountNumber() == accNo) return i;
        }
        return -1;
    }

    bool addAccount(Account* acc) {
        if (count >= MAX_ACCOUNTS) return false;
        accounts[count++] = acc;
        return true;
    }
};

// ---------- Helpers ----------
void pauseForMenu() {
    cout << "\nPress any key to return to Main Menu!";
    // Clear leftover newline then wait for one char
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

double readPositiveAmount(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x && x > 0.0) return x;
        cout << "Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

long long readAccountNumber() {
    long long n;
    cout << "Enter the account number: ________________\n";
    while (!(cin >> n)) {
        cout << "Please enter digits only.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter the account number: ________________\n";
    }
    return n;
}

// ---------- App ----------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    srand(static_cast<unsigned>(time(nullptr))); // required: use srand()

    Bank bank;

    while (true) {
        cout << "***************Welcome to Chase***************\n";
        cout << "Please choose one of the following operations\n\n";
        cout << "1- Create a new bank account with an initial balance\n";
        cout << "2- Deposit Money to an Account\n";
        cout << "3- Withdraw Money from an Account\n";
        cout << "4- Display Current Balance of an Account\n";
        cout << "5- Exit\n\n";
        cout << "Type a number that you would like to perform: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // eat newline for pause()

        if (choice == 5) break;

        switch (choice) {
        case 1: {
            string name;
            cout << "Enter your name: _____________________\n";
            getline(cin, name);

            double initial = readPositiveAmount("Enter your initial balance: _______________\n");

            long long accNo = bank.generateAccountNumber();
            auto* acc = new CheckingAccount(name, accNo, initial);
            if (!bank.addAccount(acc)) {
                cout << "Bank is full; cannot create more accounts.\n";
                delete acc;
            }
            else {
                cout << "Congratulations " << name
                    << "! You have successfully opened your new bank account\n"
                    "with an initial balance of $"
                    << fixed << setprecision(2) << initial
                    << "). Your account number is " << accNo << ".\n";
            }
            pauseForMenu();
            break;
        }
        case 2: {
            long long accNo = readAccountNumber();
            int idx = bank.findByNumber(accNo);
            if (idx == -1) {
                cout << "No account number exists!\n";
                pauseForMenu();
                break;
            }
            double amount = readPositiveAmount("Enter the amount that you would like to deposit: ________________\n");
            bank.accounts[idx]->deposit(amount);
            cout << "Congratulations " << bank.accounts[idx]->getHolderName()
                << "! You have successfully deposited the amount of $"
                << fixed << setprecision(2) << amount
                << " in your account #(" << accNo << "). Your current balance is $"
                << bank.accounts[idx]->getBalance() << ".\n";
            pauseForMenu();
            break;
        }
        case 3: {
            long long accNo = readAccountNumber();
            int idx = bank.findByNumber(accNo);
            if (idx == -1) {
                cout << "No account number exists!\n";
                pauseForMenu();
                break;
            }
            double amount = readPositiveAmount("Enter the amount that you would like to withdraw: ________________\n");
            if (!bank.accounts[idx]->withdraw(amount)) {
                cout << "Insufficient funds. Withdrawal canceled.\n";
            }
            else {
                cout << "Congratulations " << bank.accounts[idx]->getHolderName()
                    << "! You have successfully withdrawn the amount of $"
                    << fixed << setprecision(2) << amount
                    << " in your account #(" << accNo << "). Your current balance is $"
                    << bank.accounts[idx]->getBalance() << ".\n";
            }
            pauseForMenu();
            break;
        }
        case 4: {
            long long accNo = readAccountNumber();
            int idx = bank.findByNumber(accNo);
            if (idx == -1) {
                cout << "No account number exists!\n";
            }
            else {
                cout << "Your current balance is $"
                    << fixed << setprecision(2)
                    << bank.accounts[idx]->getBalance() << ".\n";
            }
            pauseForMenu();
            break;
        }
        default:
            cout << "Invalid choice.\n";
        }
        cout << "\n";
    }

    return 0;
}