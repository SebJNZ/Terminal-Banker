#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <iterator>

class Account {
private:
    std::string holderName;
    double balance;
    std::vector<std::string> history;

public:
    static int accounts;

    Account(std::string name) : holderName(name), balance(0.0) {
        history.push_back("Created " + name + "'s account");
    }

    double deposit(double amount) {
        if (amount < 0) { return -1; }
        balance += amount;
        history.push_back("Deposited: $" + std::to_string(amount) + " balance is now: $" + std::to_string(balance));
        return balance;
    }

    double withdraw(double amount) {
        if (amount < 0) return -1; 
        if (amount > balance) return -1;
        balance -= amount;
        history.push_back("Withdrew: $" + std::to_string(amount) + " balance is now: $" + std::to_string(balance));
        return balance;
    }

    double get_balance() const {
        return balance;
    }

    void print_history() const {
        for (std::vector<std::string>::const_iterator it = history.begin(); it != history.end(); it++) {
            std::cout << '\n' << *it;
        }
    }

    void print_account(int id) const{
        std::cout  << '\n' << "Account " << std::to_string(id) << ": Owned by " + holderName;
    }
};

int Account::accounts = 0;

void list_accounts(const std::map<int, Account> *accountMap) {
    if (accountMap == nullptr) return;

    if (accountMap->empty()) {
        std::cout << '\n' << "There are no accounts" << '\n';
        return;
    }

    for (std::map<int, Account>::const_iterator it = (*accountMap).begin(); it != (*accountMap).end(); it++) {
        it->second.print_account(it->first);
    }

    std::cout << '\n';
}

void add_account(std::map<int, Account> *accountMap) {
    if (accountMap == nullptr) return;

    std::string holderName = "";

    while (true) {
        std::cout << "Enter account holder's name: ";
        getline(std::cin, holderName);
        if (holderName == "") {
            std::cout << "Enter a valid name, or 'cancel'" << '\n';
        } else if (holderName == "cancel") {
            return;
        } else {
            break;
        }
    }

    const int accountId = Account::accounts;
    accountMap->emplace(accountId, Account(holderName));
    Account::accounts++;
}

void interact(std::map<int, Account> *accountMap) {
    if (accountMap == nullptr) return;

    int accountID = -1;

    while (true) {
        std::cout << "Enter account ID: ";
        std::cin >> accountID;

        if (std::cin.fail()) {
            std::cin.clear(); // clear error flag
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number.\n\n";
            continue;
        }

        std::cin.ignore();

        if (accountID == -2) {
            return;
        }
    
        if (accountID < 0 || accountID >= Account::accounts) {
            std::cout << "Enter valid account id or -2 to exit" << '\n';
        } else {
            break;
        }
    }

    int choice = -1;
    bool loop = true;
    while (loop) {
        std::cout << '\n' << "What would you like to do?" << '\n' << "1: Deposit" << '\n' << "2: Withdraw" << '\n' << "3. Get Account Balance" << '\n' << "4: Get Account History" << '\n' << "5: Exit" << "\n\n" << "Choice: ";
        std::cin >> choice;
        std::cin.ignore();

        switch(choice) {
            case 1: {
                double amount = 0;

                std::cout << "Enter amount: $";

                std::cin >> amount;

                if (std::cin.fail()) {
                    std::cin.clear(); // clear error flag
                    std::cin.ignore(10000, '\n');
                    std::cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                std::cin.ignore();
                std::cout << "New Balance: $" << std::to_string(accountMap->at(accountID).deposit(amount));
                break;
            }
            case 2: {
                double amount = 0;

                std::cout << "Enter amount: $";

                if (std::cin.fail()) {
                    std::cin.clear(); // clear error flag
                    std::cin.ignore(10000, '\n');
                    std::cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                std::cin >> amount;
                std::cin.ignore();
                std::cout << "New Balance: $" << std::to_string(accountMap->at(accountID).withdraw(amount));
                break;
            }
            case 3: {
                std::cout << "Current Balance: $" << std::to_string(accountMap->at(accountID).get_balance());
                break;
            }
            case 4: {
                accountMap->at(accountID).print_history();
                break;
            }
            case 5: {
                loop = false;
                continue;
            }
            default: {
                std::cout << "Enter a valid choice.";
                break;
            }
        }
        std::cout << '\n';
    }
}

int main(void) {
    std::map<int, Account> accounts;    
    
    bool loop = true;
    int choice = 0;

    std::cout << "-- Welcome to Terminal Banking --" << '\n';

    while (loop) {
        std::cout << "1. List Accounts" << '\n' << "2. Load Account" << '\n' << "3. Add Account" << '\n' << "4. Exit" << "\n\n" << "Choice: ";
        
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear(); // clear error flag
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        std::cin.ignore();

        switch(choice) {
            case 1: {
                list_accounts(&accounts);
                break;
            }
            case 2: {
                interact(&accounts);
                break;
            }
            case 3: {
                add_account(&accounts);
                break;
            }
            case 4: {
                loop = false;
                continue;
            }
            default: {
                std::cout << "Enter a valid choice.";
                break;
            }
        }

        std::cout << "\n";
    }
}