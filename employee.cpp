#include "employee.h"
#include <iomanip>

// Employee base class implementation
Employee::Employee(const std::string& n, int i) : name(n), id(i), grossPay(0), overtimePay(0), taxAmount(0), netPay(0) {}

void Employee::displayInfo() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Employee: " << name << " (ID: " << id << ")" << std::endl;
    std::cout << "Regular (Gross) Pay: $" << grossPay << std::endl;
    std::cout << "Overtime Pay: $" << overtimePay << std::endl;
    std::cout << "Tax Amount: $" << taxAmount << std::endl;
    std::cout << "Net Pay: $" << netPay << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}

// HourlyEmployee implementation
HourlyEmployee::HourlyEmployee(const std::string& n, int i, double rate, double hours, double overtime)
    : Employee(n, i), hourlyRate(rate), hoursWorked(hours), overtimeHours(overtime) {}

void HourlyEmployee::computePay() {
    // Regular pay (up to 40 hours) - this is the gross pay
    double regularHours = (hoursWorked > 40) ? 40 : hoursWorked;
    grossPay = regularHours * hourlyRate;
    
    // Overtime pay (1.5 times hourly rate for hours over 40)
    if (hoursWorked > 40) {
        overtimePay = (hoursWorked - 40) * hourlyRate * 1.5;
    } else {
        overtimePay = 0;
    }
    
    // Tax calculation (30% tax rate as per original code)
    double totalPay = grossPay + overtimePay;
    taxAmount = totalPay * 0.30;
    
    // Net pay
    netPay = totalPay - taxAmount;
}

void HourlyEmployee::displayInfo() const {
    std::cout << "HOURLY EMPLOYEE" << std::endl;
    std::cout << "Hours Worked: " << hoursWorked << std::endl;
    std::cout << "Hourly Rate: $" << hourlyRate << std::endl;
    std::cout << "Overtime Hours: " << overtimeHours << std::endl;
    Employee::displayInfo();
}

// SalaryEmployee implementation
SalaryEmployee::SalaryEmployee(const std::string& n, int i, double salary, double overtime)
    : Employee(n, i), yearlySalary(salary), overtimeHours(overtime) {}

void SalaryEmployee::computePay() {
    // Weekly gross pay (salary divided by 52 weeks) - as per Phase 2 requirements
    grossPay = yearlySalary / 52.0;
    
    // Calculate hourly rate for overtime calculation (gross pay divided by 40)
    double hourlyRate = grossPay / 40.0;
    
    // Overtime pay (1.5 times hourly rate for overtime hours)
    overtimePay = overtimeHours * hourlyRate * 1.5;
    
    // Tax calculation (30% tax rate as per original code)
    double totalPay = grossPay + overtimePay;
    taxAmount = totalPay * 0.30;
    
    // Net pay
    netPay = totalPay - taxAmount;
}

void SalaryEmployee::displayInfo() const {
    std::cout << "SALARY EMPLOYEE" << std::endl;
    std::cout << "Yearly Salary: $" << yearlySalary << std::endl;
    std::cout << "Overtime Hours: " << overtimeHours << std::endl;
    Employee::displayInfo();
} 