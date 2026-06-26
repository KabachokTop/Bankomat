#include "Bankomat.h"
#include <iostream>

Bankomat::Bankomat() : id(""), min_withdraw(0), max_withdraw(0),
count_100(0), count_200(0), count_500(0), count_1000(0) {}

int Bankomat::CalculateTotalAmount() const {
    return (count_100 * 100) + (count_200 * 200) + (count_500 * 500) + (count_1000 * 1000);
}

std::string Bankomat::IntToString(int number) const {
    if (number == 0) return "0";
    std::string result = "";
    bool is_negative = false;
    if (number < 0) {
        is_negative = true;
        number = -number;
    }
    while (number > 0) {
        result = char('0' + (number % 10)) + result;
        number /= 10;
    }
    return is_negative ? "-" + result : result;
}

void Bankomat::Init(std::string bankomat_id, int min_w, int max_w) {
    id = bankomat_id;
    min_withdraw = min_w;
    max_withdraw = max_w;
    count_100 = count_200 = count_500 = count_1000 = 0;
}

void Bankomat::LoadBanknotes(int c100, int c200, int c500, int c1000) {
    if (c100 < 0 || c200 < 0 || c500 < 0 || c1000 < 0) {
        std::cerr << "Error: The number of bills cannot be negative!\n";
        return;
    }
    count_100 += c100;
    count_200 += c200;
    count_500 += c500;
    count_1000 += c1000;
    std::cout << "Successfully loaded bills into ATM " << id << ".\n";
}

bool Bankomat::Withdraw(int amount) {
    if (amount < min_withdraw) {
        std::cout << "Error: The amount " << amount << " UAH is less than the minimum limit (" << min_withdraw << " UAH).\n";
        return false;
    }
    if (amount > max_withdraw) {
        std::cout << "Error: The amount " << amount << " UAH exceeds the maximum limit (" << max_withdraw << " UAH).\n";
        return false;
    }
    if (amount % 100 != 0) {
        std::cout << "Error: The amount " << amount << " UAH is not a multiple of 100 UAH.\n";
        return false;
    }

    int total_available = CalculateTotalAmount();
    if (amount > total_available) {
        std::cout << "Error: There are not enough funds in the ATM.\n";
        return false;
    }

    int remaining = amount;

    int take_1000 = remaining / 1000;
    if (take_1000 > count_1000) take_1000 = count_1000;
    remaining -= take_1000 * 1000;

    int take_500 = remaining / 500;
    if (take_500 > count_500) take_500 = count_500;
    remaining -= take_500 * 500;

    int take_200 = remaining / 200;
    if (take_200 > count_200) take_200 = count_200;
    remaining -= take_200 * 200;

    int take_100 = remaining / 100;
    if (take_100 > count_100) take_100 = count_100;
    remaining -= take_100 * 100;

    if (remaining > 0) {
        std::cout << "Error: It is not possible to dispense such an amount with the available bills.\n";
        return false;
    }

    count_100 -= take_100;
    count_200 -= take_200;
    count_500 -= take_500;
    count_1000 -= take_1000;

    std::cout << "Successfully dispensed " << amount << " UAH.\n";
    std::cout << "Dispensed bills: 1000 UAH x" << take_1000
        << ", 500 UAH x" << take_500
        << ", 200 UAH x" << take_200
        << ", 100 UAH x" << take_100 << "\n";
    return true;
}

std::string Bankomat::toString() const {
    int total = CalculateTotalAmount();
    return "ATM ID: " + id + " | Available Funds: " + IntToString(total) + " UAH";
}