#include "employee.h"
#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

// Function to clear input buffer
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Function to get valid double input
double getValidDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0) {
            return value;
        }
        std::cout << "Invalid input. Please enter a non-negative number." << std::endl;
        clearInput();
    }
}

// Function to get valid int input
int getValidInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > 0) {
            return value;
        }
        std::cout << "Invalid input. Please enter a positive integer." << std::endl;
        clearInput();
    }
}

// Function to display all employees
void displayAllEmployees(const std::vector<Employee*>& employees) {
    if (employees.empty()) {
        std::cout << "\nNo employees to display." << std::endl;
        return;
    }

    std::cout << "\nEmployee Payroll Information:" << std::endl;
    std::cout << "================================" << std::endl;
    
    for (const auto* emp : employees) {
        emp->displayInfo();
    }
}

// Function to sort employees by net pay (ascending order)
void sortEmployeesByNetPay(std::vector<Employee*>& employees) {
    std::sort(employees.begin(), employees.end(), 
        [](Employee* a, Employee* b) {
            return a->getNetPay() < b->getNetPay();
        });
}

int main() {
    std::vector<Employee*> employees;
    int choice;

    std::cout << "=== Interactive Employee Payroll Program ===" << std::endl;

    do {
        std::cout << "\nMenu:" << std::endl;
        std::cout << "1. Add Hourly Employee" << std::endl;
        std::cout << "2. Add Salary Employee" << std::endl;
        std::cout << "3. Process Payroll (Compute & Display)" << std::endl;
        std::cout << "4. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            clearInput();
            continue;
        }
        clearInput(); // Consume newline after integer input

        if (choice == 1 || choice == 2) {
            std::string name;
            std::cout << "Enter Name: ";
            std::getline(std::cin, name);
            
            int id = getValidInt("Enter ID: ");
            
            if (choice == 1) {
                double rate = getValidDouble("Enter Hourly Rate: ");
                double hours = getValidDouble("Enter Hours Worked: ");
                double overtime = 0;
                if (hours > 40) {
                     // Simple logic: if they input total hours, we might need to ask for overtime explicitly 
                     // OR calculate it. The original main.cpp passed overtime explicitly.
                     // Let's ask for overtime hours explicitly to match the constructor signature 
                     // and give the user control, or we could calculate it. 
                     // The constructor takes `overtime` as a parameter.
                     // Let's ask for it to be safe/flexible.
                     overtime = getValidDouble("Enter Overtime Hours: ");
                }
                employees.push_back(new HourlyEmployee(name, id, rate, hours, overtime));
            } else {
                double salary = getValidDouble("Enter Yearly Salary: ");
                double overtime = getValidDouble("Enter Overtime Hours (if any): ");
                employees.push_back(new SalaryEmployee(name, id, salary, overtime));
            }
            std::cout << "Employee added successfully!" << std::endl;

        } else if (choice == 3) {
            if (employees.empty()) {
                std::cout << "No employees added yet." << std::endl;
            } else {
                std::cout << "\nComputing payroll..." << std::endl;
                for (auto* emp : employees) {
                    emp->computePay();
                }
                
                sortEmployeesByNetPay(employees);
                displayAllEmployees(employees);
                
                // Summary stats
                double totalNetPay = 0;
                double minNet = employees[0]->getNetPay();
                double maxNet = employees[0]->getNetPay();
                
                for (const auto* emp : employees) {
                    double net = emp->getNetPay();
                    totalNetPay += net;
                    if (net < minNet) minNet = net;
                    if (net > maxNet) maxNet = net;
                }
                
                std::cout << "\nSummary:" << std::endl;
                std::cout << "Count: " << employees.size() << std::endl;
                std::cout << "Min Net Pay: $" << std::fixed << std::setprecision(2) << minNet << std::endl;
                std::cout << "Max Net Pay: $" << std::fixed << std::setprecision(2) << maxNet << std::endl;
                std::cout << "Avg Net Pay: $" << std::fixed << std::setprecision(2) << (totalNetPay / employees.size()) << std::endl;
            }
        }

    } while (choice != 4);

    // Cleanup
    for (auto* emp : employees) {
        delete emp;
    }

    std::cout << "Goodbye!" << std::endl;
    return 0;
}
