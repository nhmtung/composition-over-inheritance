// Name: Ngô Huy Mạnh Tùng - Student ID: 25120152
#include "../include/company.h"
#include "../include/engineer.h"
#include "../include/manager.h"
#include <iostream>
#include <vector>

using namespace std;

int main()
{
    cout << "Name: Ngo Huy Manh Tung - Student ID: 25120152" << endl << endl;
    Company A;
    A.addEmployee(new Engineer("Nguyen Van A", 3.0, 6, 1.2));
    A.addEmployee(new Manager("Tran Thi B", 4.5, 10, 1.3));
    cout << "List Employee: " << endl;
    A.describeAllEmployee(cout);
    cout << "Total salary: " << A.getTotalSalary();
}