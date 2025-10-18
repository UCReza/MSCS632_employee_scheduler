import java.util.*;

public class EmployeeScheduler {
    private static final String[] DAYS = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    private static final String[] SHIFTS = {"Morning", "Afternoon", "Evening"};
    private static final int MIN_EMPLOYEES_PER_SHIFT = 2;
    private static final int MAX_DAYS_PER_WEEK = 5;
    
    private List<Employee> employees;
    private Map<String, Map<String, List<Employee>>> schedule; // day -> shift -> employees
    private Map<String, Integer> employeeDaysWorked; // employee name -> days worked
    private Random random;
    
    public EmployeeScheduler() {
        employees = new ArrayList<>();
        schedule = new LinkedHashMap<>();
        employeeDaysWorked = new HashMap<>();
        random = new Random();
        
        // Initialize schedule structure
        for (String day : DAYS) {
            Map<String, List<Employee>> daySchedule = new LinkedHashMap<>();
            for (String shift : SHIFTS) {
                daySchedule.put(shift, new ArrayList<>());
            }
            schedule.put(day, daySchedule);
        }
    }
    
    public void addEmployee(String name, Map<String, String> preferences) {
        Employee emp = new Employee(name, preferences);
        employees.add(emp);
        employeeDaysWorked.put(name, 0);
    }
    
    public void generateSchedule() {
        // First pass: assign employees to their preferred shifts
        for (String day : DAYS) {
            for (Employee emp : employees) {
                String preferredShift = emp.getPreference(day);
                
                // Check if employee hasn't exceeded max days and has a preference
                if (preferredShift != null && !preferredShift.isEmpty() && 
                    employeeDaysWorked.get(emp.getName()) < MAX_DAYS_PER_WEEK) {
                    
                    // Check if employee is not already scheduled for this day
                    if (!isEmployeeScheduledForDay(emp.getName(), day)) {
                        schedule.get(day).get(preferredShift).add(emp);
                        employeeDaysWorked.put(emp.getName(), employeeDaysWorked.get(emp.getName()) + 1);
                    }
                }
            }
        }
        
        // Second pass: ensure minimum employees per shift
        for (String day : DAYS) {
            for (String shift : SHIFTS) {
                List<Employee> shiftEmployees = schedule.get(day).get(shift);
                
                while (shiftEmployees.size() < MIN_EMPLOYEES_PER_SHIFT) {
                    Employee availableEmp = findAvailableEmployee(day);
                    
                    if (availableEmp != null) {
                        shiftEmployees.add(availableEmp);
                        employeeDaysWorked.put(availableEmp.getName(), 
                            employeeDaysWorked.get(availableEmp.getName()) + 1);
                    } else {
                        // No available employees, break to avoid infinite loop
                        System.out.println("Warning: Could not fill minimum employees for " + 
                            shift + " shift on " + day);
                        break;
                    }
                }
            }
        }
        
        // Third pass: resolve conflicts and handle overscheduled employees
        resolveConflicts();
    }
    
    private boolean isEmployeeScheduledForDay(String name, String day) {
        Map<String, List<Employee>> daySchedule = schedule.get(day);
        for (List<Employee> shiftList : daySchedule.values()) {
            for (Employee emp : shiftList) {
                if (emp.getName().equals(name)) {
                    return true;
                }
            }
        }
        return false;
    }
    
    private Employee findAvailableEmployee(String day) {
        List<Employee> availableEmployees = new ArrayList<>();
        
        for (Employee emp : employees) {
            // Check if employee can work more days and is not scheduled for this day
            if (employeeDaysWorked.get(emp.getName()) < MAX_DAYS_PER_WEEK &&
                !isEmployeeScheduledForDay(emp.getName(), day)) {
                availableEmployees.add(emp);
            }
        }
        
        if (availableEmployees.isEmpty()) {
            return null;
        }
        
        // Return random available employee
        return availableEmployees.get(random.nextInt(availableEmployees.size()));
    }
    
    private void resolveConflicts() {
        // Check for employees scheduled multiple times on same day and remove duplicates
        for (String day : DAYS) {
            Set<String> scheduledEmployees = new HashSet<>();
            
            for (String shift : SHIFTS) {
                List<Employee> shiftEmployees = schedule.get(day).get(shift);
                List<Employee> toRemove = new ArrayList<>();
                
                for (Employee emp : shiftEmployees) {
                    if (scheduledEmployees.contains(emp.getName())) {
                        toRemove.add(emp);
                        employeeDaysWorked.put(emp.getName(), 
                            employeeDaysWorked.get(emp.getName()) - 1);
                    } else {
                        scheduledEmployees.add(emp.getName());
                    }
                }
                
                shiftEmployees.removeAll(toRemove);
            }
        }
    }
    
    public void printSchedule() {
        System.out.println("\n=== WEEKLY EMPLOYEE SCHEDULE ===\n");
        
        for (String day : DAYS) {
            System.out.println("--- " + day + " ---");
            Map<String, List<Employee>> daySchedule = schedule.get(day);
            
            for (String shift : SHIFTS) {
                List<Employee> shiftEmployees = daySchedule.get(shift);
                System.out.print("  " + shift + ": ");
                
                if (shiftEmployees.isEmpty()) {
                    System.out.println("No employees scheduled");
                } else {
                    for (int i = 0; i < shiftEmployees.size(); i++) {
                        System.out.print(shiftEmployees.get(i).getName());
                        if (i < shiftEmployees.size() - 1) {
                            System.out.print(", ");
                        }
                    }
                    System.out.println();
                }
            }
            System.out.println();
        }
        
        System.out.println("\n=== EMPLOYEE WORK SUMMARY ===");
        for (String empName : employeeDaysWorked.keySet()) {
            System.out.println(empName + ": " + employeeDaysWorked.get(empName) + " days");
        }
    }
    
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        EmployeeScheduler scheduler = new EmployeeScheduler();
        
        System.out.println("=== Employee Scheduling System ===\n");
        System.out.print("Enter number of employees: ");
        int numEmployees = scanner.nextInt();
        scanner.nextLine(); // consume newline
        
        // Collect employee information
        for (int i = 0; i < numEmployees; i++) {
            System.out.println("\nEmployee #" + (i + 1));
            System.out.print("Enter employee name: ");
            String name = scanner.nextLine();
            
            Map<String, String> preferences = new HashMap<>();
            
            System.out.println("Enter shift preferences for each day (Morning/Afternoon/Evening or press Enter to skip):");
            for (String day : DAYS) {
                System.out.print("  " + day + ": ");
                String preference = scanner.nextLine().trim();
                
                // Validate shift preference
                if (!preference.isEmpty()) {
                    boolean validShift = false;
                    for (String shift : SHIFTS) {
                        if (preference.equalsIgnoreCase(shift)) {
                            preferences.put(day, shift);
                            validShift = true;
                            break;
                        }
                    }
                    if (!validShift) {
                        System.out.println("    Invalid shift. Skipping this day.");
                    }
                }
            }
            
            scheduler.addEmployee(name, preferences);
        }
        
        System.out.println("\nGenerating schedule...");
        scheduler.generateSchedule();
        scheduler.printSchedule();
        
        scanner.close();
    }
}

class Employee {
    private String name;
    private Map<String, String> shiftPreferences; // day -> shift
    
    public Employee(String name, Map<String, String> preferences) {
        this.name = name;
        this.shiftPreferences = preferences;
    }
    
    public String getName() {
        return name;
    }
    
    public String getPreference(String day) {
        return shiftPreferences.getOrDefault(day, "");
    }
}