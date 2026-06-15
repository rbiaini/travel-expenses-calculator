Business Travel Expenses Calculator (C++)

A comprehensive C++ command-line application designed to calculate and display the total travel expenses incurred by a businessperson during a trip, applying corporate allowance limits and validating inputs.

Rabbi Aini binti Mandih- Developed the entire application, including the application workflow, corporate policy logic, and input validation.

Features & Corporate Policies Applied

1. Strict Input Validation: Rejects negative dollar amounts, negative miles, and trip durations of less than 1 day.

2. Smart Allowance Deductions:
   Parking: Up to $6/day allowed.
   Taxi: Up to $10/day allowed.
   Hotel: Up to $90/night allowed.
   Private Vehicle: Reimbursed at $0.27 per mile.

3. Time-Based Meal Constraints: Dynamically calculates eligible breakfast ($9), lunch ($12), and dinner ($16) claims based on departure and arrival times.

Program Outputs
The program calculates and outputs:
1. Total expenses actually incurred.
2. Total allowable expenses under company policy.
3. Excess amount the employee must reimburse (if over budget).
4. Total amount saved (if under budget).

How to Compile and Run
Compile using any C++11 compliant compiler:

```bash
g++ -std=c++11 main.cpp -o TravelCalculator
./TravelCalculator