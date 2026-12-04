// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#pragma once

#include "employee.h"
#include <string>

class Manager : public Employee
{
public:
  void describeWork(std::ostream &out) const override;
  std::string getRole() const override;
  float getSalary() const override;
  Manager(const std::string &name, float base_salary, int size, float bonus_rate);

private:
  int size_;
  float bonus_rate_;
};