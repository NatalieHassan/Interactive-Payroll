#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>
#include <iostream>

// Base Employee class - abstract class with pure virtual function
class Employee {
protected:
    std::string name;
    int id;
    double grossPay;
    double overtimePay;
    double taxAmount;
    double netPay;

public:
    Employee(const std::string& n, int i);
    virtual ~Employee() = default;
    
    // Pure virtual function for salary computation - required for polymorphism
    virtual void computePay() = 0;
    
    // Getters for accessing employee data
    std::string getName() const { return name; }
    int getId() const { return id; }
    double getGrossPay() const { return grossPay; }
    double getOvertimePay() const { return overtimePay; }
    double getTaxAmount() const { return taxAmount; }
    double getNetPay() const { return netPay; }
    
    // Virtual display function for polymorphic behavior
    virtual void displayInfo() const;
};

// HourlyEmployee class - inherits from Employee
class HourlyEmployee : public Employee {
private:
    double hourlyRate;
    double hoursWorked;
    double overtimeHours;

public:
    HourlyEmployee(const std::string& n, int i, double rate, double hours, double overtime);
    void computePay() override;  // Implements the pure virtual function
    void displayInfo() const override;  // Overrides the base class display
};

// SalaryEmployee class - inherits from Employee
class SalaryEmployee : public Employee {
private:
    double yearlySalary;
    double overtimeHours;

public:
    SalaryEmployee(const std::string& n, int i, double salary, double overtime);
    void computePay() override;  // Implements the pure virtual function
    void displayInfo() const override;  // Overrides the base class display
};

#endif 