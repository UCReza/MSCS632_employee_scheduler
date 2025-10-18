#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

const string DAYS[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
const string SHIFTS[] = {"Morning", "Afternoon", "Evening"};
const int NUM_DAYS = 7;
const int NUM_SHIFTS = 3;
const int MIN_EMPLOYEES_PER_SHIFT = 2;
const int MAX_DAYS_PER_WEEK = 5;

class Employee {
private:
    string name;
    map<string, string> shiftPreferences;

public:
    Employee(string n, map<string, string> prefs) : name(n), shiftPreferences(prefs) {}
    
    string getName() const {
        return name;
    }
    
    string getPreference(const string& day) const {
        auto it = shiftPreferences.find(day);
        if (it != shiftPreferences.end()) {
            return it->second;
        }
        return "";
    }
};

class EmployeeScheduler {
private:
    vector<Employee> employees;
    map<string, map<string, vector<Employee>>> schedule;
    map<string, int> employeeDaysWorked;
    
    void initializeSchedule() {
        for (int i = 0; i < NUM_DAYS; i++) {
            map<string, vector<Employee>> daySchedule;
            for (int j = 0; j < NUM_SHIFTS; j++) {
                daySchedule[SHIFTS[j]] = vector<Employee>();
            }
            schedule[DAYS[i]] = daySchedule;
        }
    }
    
    bool isEmployeeScheduledForDay(const string& name, const string& day) {
        map<string, vector<Employee>>& daySchedule = schedule[day];
        
        for (auto& shiftPair : daySchedule) {
            for (const Employee& emp : shiftPair.second) {
                if (emp.getName() == name) {
                    return true;
                }
            }
        }
        return false;
    }
    
    Employee* findAvailableEmployee(const string& day) {
        vector<Employee*> availableEmployees;
        
        for (Employee& emp : employees) {
            if (employeeDaysWorked[emp.getName()] < MAX_DAYS_PER_WEEK &&
                !isEmployeeScheduledForDay(emp.getName(), day)) {
                availableEmployees.push_back(&emp);
            }
        }
        
        if (availableEmployees.empty()) {
            return nullptr;
        }
        
        int randomIndex = rand() % availableEmployees.size();
        return availableEmployees[randomIndex];
    }
    
    void resolveConflicts() {
        for (int i = 0; i < NUM_DAYS; i++) {
            set<string> scheduledEmployees;
            
            for (int j = 0; j < NUM_SHIFTS; j++) {
                vector<Employee>& shiftEmployees = schedule[DAYS[i]][SHIFTS[j]];
                vector<Employee> toKeep;
                
                for (Employee& emp : shiftEmployees) {
                    if (scheduledEmployees.find(emp.getName()) == scheduledEmployees.end()) {
                        toKeep.push_back(emp);
                        scheduledEmployees.insert(emp.getName());
                    } else {
                        employeeDaysWorked[emp.getName()]--;
                    }
                }
                
                shiftEmployees = toKeep;
            }
        }
    }
    
public:
    EmployeeScheduler() {
        srand(time(0));
        initializeSchedule();
    }
    
    void addEmployee(const string& name, const map<string, string>& preferences) {
        employees.push_back(Employee(name, preferences));
        employeeDaysWorked[name] = 0;
    }
    
    void generateSchedule() {
        // First pass: assign employees to their preferred shifts
        for (int i = 0; i < NUM_DAYS; i++) {
            for (Employee& emp : employees) {
                string preferredShift = emp.getPreference(DAYS[i]);
                
                if (!preferredShift.empty() && 
                    employeeDaysWorked[emp.getName()] < MAX_DAYS_PER_WEEK) {
                    
                    if (!isEmployeeScheduledForDay(emp.getName(), DAYS[i])) {
                        schedule[DAYS[i]][preferredShift].push_back(emp);
                        employeeDaysWorked[emp.getName()]++;
                    }
                }
            }
        }
        
        // Second pass: ensure minimum employees per shift
        for (int i = 0; i < NUM_DAYS; i++) {
            for (int j = 0; j < NUM_SHIFTS; j++) {
                vector<Employee>& shiftEmployees = schedule[DAYS[i]][SHIFTS[j]];
                
                while (shiftEmployees.size() < MIN_EMPLOYEES_PER_SHIFT) {
                    Employee* availableEmp = findAvailableEmployee(DAYS[i]);
                    
                    if (availableEmp != nullptr) {
                        shiftEmployees.push_back(*availableEmp);
                        employeeDaysWorked[availableEmp->getName()]++;
                    } else {
                        cout << "Warning: Could not fill minimum employees for " 
                             << SHIFTS[j] << " shift on " << DAYS[i] << endl;
                        break;
                    }
                }
            }
        }
        
        // Third pass: resolve conflicts
        resolveConflicts();
    }
    
    void printSchedule() {
        cout << "\n=== WEEKLY EMPLOYEE SCHEDULE ===\n" << endl;
        
        for (int i = 0; i < NUM_DAYS; i++) {
            cout << "--- " << DAYS[i] << " ---" << endl;
            
            for (int j = 0; j < NUM_SHIFTS; j++) {
                vector<Employee>& shiftEmployees = schedule[DAYS[i]][SHIFTS[j]];
                cout << "  " << SHIFTS[j] << ": ";
                
                if (shiftEmployees.empty()) {
                    cout << "No employees scheduled";
                } else {
                    for (size_t k = 0; k < shiftEmployees.size(); k++) {
                        cout << shiftEmployees[k].getName();
                        if (k < shiftEmployees.size() - 1) {
                            cout << ", ";
                        }
                    }
                }
                cout << endl;
            }
            cout << endl;
        }
        
        cout << "\n=== EMPLOYEE WORK SUMMARY ===" << endl;
        for (const auto& pair : employeeDaysWorked) {
            cout << pair.first << ": " << pair.second << " days" << endl;
        }
    }
};

string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

bool isValidShift(const string& shift) {
    string lowerShift = toLowerCase(shift);
    for (int i = 0; i < NUM_SHIFTS; i++) {
        if (lowerShift == toLowerCase(SHIFTS[i])) {
            return true;
        }
    }
    return false;
}

string capitalizeShift(const string& shift) {
    string lowerShift = toLowerCase(shift);
    for (int i = 0; i < NUM_SHIFTS; i++) {
        if (lowerShift == toLowerCase(SHIFTS[i])) {
            return SHIFTS[i];
        }
    }
    return "";
}

int main() {
    EmployeeScheduler scheduler;
    
    cout << "=== Employee Scheduling System ===\n" << endl;
    cout << "Enter number of employees: ";
    int numEmployees;
    cin >> numEmployees;
    cin.ignore();
    
    // Collect employee information
    for (int i = 0; i < numEmployees; i++) {
        cout << "\nEmployee #" << (i + 1) << endl;
        cout << "Enter employee name: ";
        string name;
        getline(cin, name);
        
        map<string, string> preferences;
        
        cout << "Enter shift preferences for each day (Morning/Afternoon/Evening or press Enter to skip):" << endl;
        for (int j = 0; j < NUM_DAYS; j++) {
            cout << "  " << DAYS[j] << ": ";
            string preference;
            getline(cin, preference);
            
            if (!preference.empty()) {
                if (isValidShift(preference)) {
                    preferences[DAYS[j]] = capitalizeShift(preference);
                } else {
                    cout << "    Invalid shift. Skipping this day." << endl;
                }
            }
        }
        
        scheduler.addEmployee(name, preferences);
    }
    
    cout << "\nGenerating schedule..." << endl;
    scheduler.generateSchedule();
    scheduler.printSchedule();
    
    return 0;
}