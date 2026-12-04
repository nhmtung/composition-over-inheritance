// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#pragma once

#include "employee.h"
#include <vector>

class Company
{
public:
    Company() = default;
    Company(const Company &other) = delete;
    Company &operator=(const Company &other) = delete;
    ~Company();
    void addEmployee(Employee *emp);
    void describeAllEmployee(std::ostream &os) const;
    float getTotalSalary() const;

private:
    std::vector<Employee *> empList;
    void listClear();
};