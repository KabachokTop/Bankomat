#include <iostream>
#include "Bankomat.h"

int main() {
    Bankomat atm;

    atm.Init("ATM-404", 200, 4000);

    std::cout << "--- Loading funds ---\n";
    atm.LoadBanknotes(10, 5, 2, 3);

    std::cout << "\n" << atm.toString() << "\n\n";

    std::cout << "--- Test 1: Withdrawal of 1500 UAH ---\n";
    atm.Withdraw(1500);

    std::cout << "\n--- Test 2: Attempt to withdraw 5000 UAH (exceeding limit) ---\n";
    atm.Withdraw(5000);

    std::cout << "\n" << atm.toString() << "\n";

    return 0;
}