EMPLOYEE PAYROLL MANAGEMENT SYSTEM
=================================

1. INTRODUCTION
---------------
The Employee Payroll Management System is a menu-driven C program developed to
manage employee records and calculate salaries automatically. The system uses
structures, functions, arrays, and file handling concepts of the C programming
language. Salary deductions are computed internally based on leave policies,
eliminating manual errors.

This project is designed as a course-based project to demonstrate practical
implementation of core C programming concepts.

------------------------------------------------------------

2. FEATURES
-----------
- Add new employee details
- Department-wise employee storage
- Automatic salary deduction based on leave rules
- Categorization of leaves (Casual, Sick, Unpaid)
- Display summarized employee leave and salary details
- Search employee by ID
- Edit employee details
- Sort employees by name or salary
- Save and load employee records using file handling

------------------------------------------------------------

3. LEAVE POLICY USED
-------------------
- Casual Leaves Allowed   : 2 per month
- Sick Leaves Allowed     : 3 per month
- Unpaid Leaves Allowed   : 0 per month
- Working Days per Month  : 22

Deduction is calculated automatically for:
- Excess casual leaves
- Excess sick leaves
- All unpaid leaves

------------------------------------------------------------

4. SALARY CALCULATION LOGIC
--------------------------
Per Day Salary = Basic Pay / 22

Deduction = (Excess Casual Leaves
            + Excess Sick Leaves
            + Unpaid Leaves) × Per Day Salary

Net Salary = Basic Pay + Allowance − Deduction

------------------------------------------------------------

5. MODULE DESCRIPTION
---------------------
The program is divided into the following modules:

1. Data Structure Module
   - Defines the Employee structure.

2. Leave Policy Module
   - Defines constants for leave limits and working days.

3. Add Employee Module
   - Adds new employee details and leave information.

4. Salary Calculation Module
   - Calculates deduction and net salary automatically.

5. Display Module
   - Displays only employee ID, name, leave details, deduction, and net salary.

6. Search Module
   - Searches employee details using employee ID.

7. Edit Module
   - Updates employee details and recalculates salary.

8. File Handling Module
   - Saves and loads employee records using a text file.

------------------------------------------------------------

6. FILE HANDLING DETAILS
-----------------------
- Employee records are stored in a file named "payroll.txt"
- Data is saved using a delimiter-based format
- Records are automatically loaded when the program starts

------------------------------------------------------------

7. HOW TO COMPILE AND RUN
------------------------
Step 1: Open terminal or command prompt
Step 2: Compile the program using:
        gcc payroll.c -o payroll
Step 3: Run the program using:
        ./payroll

(For Windows)
        payroll.exe

------------------------------------------------------------

8. SAMPLE OUTPUT (DISPLAY ALL EMPLOYEES)
---------------------------------------
Employee ID: 101
Name: Rahul
Casual Leaves Taken: 2 (Allowed: 2)
Sick Leaves Taken: 3 (Allowed: 3)
Unpaid Leaves Taken: 0 (Allowed: 0)
Deduction: 0.00
Net Salary: 50000.00

------------------------------------------------------------

9. LIMITATIONS
--------------
- Leave limits are fixed and same for all departments
- No graphical user interface (console-based only)
- No authentication mechanism implemented

------------------------------------------------------------

10. FUTURE ENHANCEMENTS
-----------------------
- Department-wise leave policies
- Graphical user interface
- Employee deletion feature
- Monthly payroll reports
- Database integration

------------------------------------------------------------

11. CONCLUSION
--------------
This Employee Payroll Management System demonstrates efficient use of C
programming concepts such as structures, functions, conditional statements,
loops, and file handling. The automated leave-based deduction system ensures
accuracy, making the program suitable for academic and learning purposes.

------------------------------------------------------------

12. DEVELOPED USING
------------------
Language      : C
Compiler      : GCC
Platform      : Windows / Linux

------------------------------------------------------------

END OF README
