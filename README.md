Employee Scheduling System:  Control Structure Implementation: Java and C++
Project Overview
This project implements an employee scheduling system in two different programming languages: Java and C++. The application manages employee shifts across a 7-day week with three shift types (Morning, Afternoon, Evening) while enforcing various scheduling constraints.
Features Implemented
1. Input and Storage: Collects employee names and shift preferences for each day
2. Scheduling Logic:
o Ensures no employee works more than one shift per day
o Limits employees to maximum 5 days per week
o Guarantees at least 2 employees per shift per day
o Randomly assigns additional employees when needed
3. Shift Conflict Resolution: Detects and resolves scheduling conflicts
4. Output: Displays complete weekly schedule in readable format
Control Structures Demonstrated
* Conditionals: if/else statements for validation and conflict detection
* Loops: for loops, while loops for iterating through days, shifts, and employees
* Branching: switch-like behavior through map lookups
* Data Structures: Maps, Lists, Vectors, Sets for efficient data management
Java Implementation
Prerequisites
* Java JDK: Version 8 or higher
* Operating System: Windows, macOS, or Linux
For compilation 
 javac EmployeeScheduler.java 
To Run
java EmployeeScheduler

C++ Implementation
Prerequisites
* C++ Compiler
To compile 
g++ EmployeeScheduler.cpp -o EmployeeScheduler
To run 
./EmployeeScheduler    

Control Structures Used
Conditionals:
* Validate shift preferences
* Check scheduling constraints
* Detect conflicts
Loops:
* For loops: Iterate through days, shifts, employees
* While loops: Fill minimum shift requirements
* Nested loops: Multi-dimensional schedule traversal
Branching:
* Map-based lookups for shift assignment
* Conditional branches for conflict resolution


