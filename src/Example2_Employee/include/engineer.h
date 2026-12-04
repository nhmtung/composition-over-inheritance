// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#pragma once

#include "employee.h"
#include <string>

class Engineer : public Employee
{
public:
  void describeWork(std::ostream &out) const override;
  std::string getRole() const override;
  float getSalary() const override;
  Engineer(const std::string &name, float base_salary_, float time, float bonus_rate);

private:
  float time_;
  float bonus_rate_;
};