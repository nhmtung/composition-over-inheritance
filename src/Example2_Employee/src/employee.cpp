// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "../include/employee.h"

Employee::Employee(const std::string &name, float base_salary)
    : name_(name), base_salary_(base_salary) {}

std::string Employee::getName() const { return name_; }

float Employee::getBaseSalary() const
{
    return base_salary_;
}