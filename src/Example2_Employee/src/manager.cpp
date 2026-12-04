// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "../include/manager.h"

#include <iostream>

Manager::Manager(const std::string &name, float base_salary, int size,
                 float bonus_rate)
    : Employee(name, base_salary), size_(size), bonus_rate_(bonus_rate) {}

void Manager::describeWork(std::ostream &out) const { out << "Manage the team"; }

std::string Manager::getRole() const { return "Manager"; }

float Manager::getSalary() const { return getBaseSalary() + size_ * bonus_rate_; }