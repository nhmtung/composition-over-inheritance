// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "../include/engineer.h"

#include <iostream>

Engineer::Engineer(const std::string &name, float base_salary, float time,
                   float bonus_rate)
    : Employee(name, base_salary), time_(time), bonus_rate_(bonus_rate) {}

void Engineer::describeWork(std::ostream &out) const { out << "Solve technical problem"; }

std::string Engineer::getRole() const { return "Engineer"; }

float Engineer::getSalary() const { return getBaseSalary() + time_ * bonus_rate_; }