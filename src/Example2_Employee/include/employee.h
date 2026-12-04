// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#pragma once

#include <string>

class Employee
{
public:
  Employee(const std::string &name, float base_salary);

  virtual ~Employee() = default;

  virtual void describeWork(std::ostream &out) const = 0;
  virtual std::string getRole() const = 0;
  virtual float getSalary() const = 0;
  float getBaseSalary() const;
  std::string getName() const;

private:
  std::string name_;
  float base_salary_;
};