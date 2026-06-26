#pragma once
#include <string>

class Bankomat {
private:
    std::string id;       
    int min_withdraw;   
    int max_withdraw;     

    int count_100;
    int count_200;
    int count_500;
    int count_1000;

    int CalculateTotalAmount() const;
    std::string IntToString(int number) const;

public:
    Bankomat();

    void Init(std::string bankomat_id, int min_w, int max_w);
    void LoadBanknotes(int c100, int c200, int c500, int c1000);
    bool Withdraw(int amount);
    std::string toString() const;
};