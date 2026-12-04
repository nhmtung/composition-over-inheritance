// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "../include/company.h"
#include <iostream>

void Company::listClear()
{
    for (auto emp : empList)
    {
        delete emp;
    }
    empList.clear();
}

Company::~Company()
{
    listClear();
}

void Company::addEmployee(Employee *emp)
{
    if (emp == nullptr)
        return;
    empList.push_back(emp);
}

void Company::describeAllEmployee(std::ostream &os) const
{
    for (auto emp : empList)
    {
        os << emp->getName() << " | " << emp->getRole() << " | " << emp->getSalary() << " | ";
        emp->describeWork(os);
        os << std::endl;
    }
}

float Company::getTotalSalary() const
{
    float totalSalary = 0;
    for (auto emp : empList)
    {
        totalSalary += emp->getSalary();
    }
    return totalSalary;
}