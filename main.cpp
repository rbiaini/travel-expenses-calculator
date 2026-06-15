

#include <iostream>
using namespace std;

double acceptInput(double); // function acceptInput to check the accepted time input is in 24hours ex: 6pm=18
double acceptInput(double,int); //function acceptInput to check number for the price and range
char acceptInput(char); // function acceptInput check 'y' or 'n'

// void to get the users input based on the question
void TotalDays(int &); // get user input on days total on trip
void DepartArrival_time(double &, double &); // get user input on the arrival and departure time on the trip
void RoundTripAir_fee(double &); //get user input on round trip air fees on trip
void RentalCars_fee(double &); //get user input on any rented cars fees on trip
void PrivateTransport_fee(double &); // get user input on any private vehicle fees on trip
void parkingFees(int, double &, double &, double &, double &); // get user input on parking fees 
void taxiFees(int, double &, double &, double &, double &); // get user input on taxi fees
void conferenceAndregistration(double &); // get user input on conference and registration fees
void hotelFees(int, double &, double &, double &, double &); // get user input on hotel fees
void MealFees(double &, double &, double &, double &, double, double);// get user input on meal fees

void display_Totals(int, double, double, double, double, double, double); //display the totals

int main ()
{
    //intialization
    double total_expenses = 0,
    total_allowable_expenses = 0,
    total_reimbursement = 0,
    total_amount_saved = 0,
    departure_time,
    arrival_time;
    int totaldays;
    
    TotalDays(totaldays);
    DepartArrival_time(departure_time, arrival_time);
    RoundTripAir_fee(total_expenses);
    RentalCars_fee(total_expenses);
    PrivateTransport_fee(total_expenses);
    parkingFees(totaldays, total_expenses, total_allowable_expenses, total_reimbursement, total_amount_saved);
    taxiFees(totaldays, total_expenses, total_allowable_expenses, total_reimbursement, total_amount_saved);
    conferenceAndregistration(total_expenses);
    hotelFees(totaldays, total_expenses, total_allowable_expenses, total_reimbursement, total_amount_saved);
    MealFees(total_expenses, total_allowable_expenses, total_reimbursement, total_amount_saved, departure_time, arrival_time);
    
    //call the void named display_Totals in main
    display_Totals(totaldays,
                   departure_time,
                   arrival_time,
                   total_expenses,
                   total_allowable_expenses,
                   total_reimbursement,
                   total_amount_saved);
    
    return 0;
    
}

// making sure the input stays 24 hr
// if the input of time is not in the range of 0 to 23.59 then, it is an error user have to reinput using thw while loop
double acceptInput(double time)
{
    while(!(cin >> time) ||
          ((time < 0 || time > 23.59) || (time - static_cast<int>(time)) > .59))
    {
        cout << "Error: a valid time must be entered. Try again: \n";
    }
    
    return time;
}

// when the input is an error it displays below using while loop
double acceptInput(double number, int range)
{
    while(!(cin >> number) || number < range)
    {
        cout << "Error: number must be greater than " << range << ". Try again: \n";
    }
    
    return number;
}
// if the input is not Y,N,y,n then it is an error using while loop
char acceptInput(char letter)
{
    cin >> letter;
    
    while (!(letter == 'Y' || letter == 'y' || letter == 'N' || letter == 'n'))
    {
        cout << "Error: enter 'Y' for Yes or 'N' for No. Try again: \n";
        cin >> letter;
    }
    
    return letter;
}

// making void for when getting the totaldays
void TotalDays(int &totaldays)
{
    cout << "Enter the total number of days spent on the trip: \n";
    totaldays = acceptInput(totaldays, 0);
}

// making void for when getting the time of departure and arrival
void DepartArrival_time(double &departure_time, double &arrival_time)
{
    cout << "\n\n(Use 24 hour clock to enter departure and arrival times." << endl
    << "Please use a decimal point." << endl
    << "For example, 6:30 am = 6.30 and 9:30 pm = 21.30)\n\n"
    << "Enter time of departure on the first day of the trip:" << endl;
    departure_time = acceptInput(departure_time);
    
    cout << "Enter the time of arrival back home on the last day of trip: \n";
    arrival_time = acceptInput(arrival_time);
}

// making void for when getting the total of expenses from round-trip
void RoundTripAir_fee(double &total_expenses)
{
    cout << "\n\nWas there any round-trip airfare? (Y/N): \n";
    char user_choice = acceptInput(user_choice);
    
    if (user_choice == 'Y' || user_choice == 'y')
    {
        cout << "Enter the amount for round-trip airfare? \n$";
        double round_trip_airfare = acceptInput(round_trip_airfare, 0);
        total_expenses += round_trip_airfare;
    }
}

// making void for when getting the total of expenses from rental cars
void RentalCars_fee(double &total_expenses)
{
    cout << "\n\nRented any cars? (Y/N): \n";
    char user_choice = acceptInput(user_choice);
    
    if (user_choice == 'Y' || user_choice == 'y')
    {
        cout << "Enter the amount of car rental? \n$";
        double car_rental_fee = acceptInput(car_rental_fee, 0);
        total_expenses += car_rental_fee;
    }
}

// making void for when getting the total of expenses from private vehicle
void PrivateTransport_fee(double &total_expenses)
{
    cout << "\n\nWas a private vehicle used? (Y/N):" << endl;
    char user_choice = acceptInput(user_choice);
    
    if (user_choice == 'Y' || user_choice == 'y')
    {
        const double CENTS_PER_MILE = .27;
        
        cout << "Enter the amount of miles driven" << endl
        << "(The vehicle expense is calculated as $0.27 per mile driven): \n";
        int miles_driven = acceptInput(miles_driven, 0);
        total_expenses += (miles_driven * CENTS_PER_MILE);
    }
}

// making void for when getting the total expenses from parking fees
void parkingFees(int TotalDays, double &total_expenses, double &total_allowable_expenses, double &total_reimbursement, double &total_amount_saved)
{
	cout << "\n\nAre there any parking fees? (Up to $6 per day is allowed by the company)(Y/N) :\n";
	char user_choice = acceptInput(user_choice);
	
	if (user_choice == 'Y' || user_choice == 'y')
	{
		const double max = 6.00;
		double Parkingfee;
		
		for (int i = 0; i < TotalDays; i++)
		{
			total_allowable_expenses += max;
			
			cout << "\nEnter parking fees for day " << (i + 1) << ": \n$";
			Parkingfee = acceptInput(Parkingfee, 0);
			
			total_expenses += Parkingfee;
			
			if (Parkingfee > max)
			{
				total_reimbursement += (Parkingfee - max);
			}
			else if (Parkingfee <= max)
			{
				total_amount_saved += Parkingfee;
			}
		}
	}
}

// making void for when getting the total expenses from taxi fees
void taxiFees(int TotalDays, double &total_expenses, double &total_allowable_expenses, double &total_reimbursement, double &total_amount_saved)
{
	cout << "\n\nAre there any taxi fees? (Up to $10 per day is allowed by the company) (Y/N):\n";
	char user_choice = acceptInput(user_choice);
	
	if (user_choice == 'Y' || user_choice == 'y')
    {
        const double max = 10.00;
        double Taxifee;

        for (int i = 0; i < TotalDays; i++)
        {
            total_allowable_expenses += max;

            cout << "Enter taxi fees for day " << (i + 1) << ": \n$";
            Taxifee = acceptInput(Taxifee, 0);

            total_expenses += Taxifee;

            if (Taxifee > max) 
                total_reimbursement += (Taxifee - max);

            else if (Taxifee <= max) 
                total_amount_saved += Taxifee;
            
        }
        
    }
}

// making void for when getting the total expenses conference and registration fees
void conferenceAndregistration(double &total_expenses)
{
    cout << "\n\nAre they any conference or seminar registration fees? (Y/N):\n";
    char user_choice = acceptInput(user_choice);
    
    if (user_choice == 'Y' || user_choice == 'y')
    {
        cout << "Enter conference or seminar registration fees:\n$";
        double Conferencefees = 
            acceptInput(Conferencefees, 0);
        
        total_expenses += Conferencefees;

    }

}

// making void for when getting the total expenses from hotel fees
void hotelFees(int TotalDays, double &total_expenses, double &total_allowable_expenses, double &total_reimbursement, double &total_amount_saved)
{
    const double max = 90.00;
    double Hotelfee;

    cout << "\n\nEnter hotel expenses: " << endl
         << "(Up to $90 per night is allowed by the company): " << endl;

    for (int i = 0; i < (TotalDays - 1); i++) 
    {
        total_allowable_expenses += max;

        cout << "How much for night " << (i + 1) << ": \n$";
        Hotelfee = acceptInput(Hotelfee, 0);

        total_expenses += Hotelfee;

        if (Hotelfee > max) 
            total_reimbursement += (Hotelfee - max);

        else if (Hotelfee <= max) 
            total_amount_saved += Hotelfee;
        
    }

}

// Making void for getting the total expenses and from meal fees 
void MealFees(double &total_expenses, double &total_allowable_expenses, double &total_reimbursement, double &total_amount_saved, double departure_time, double arrival_time)
{
	const double AllowedB = 9.00;
	const double AllowedL = 12.00;
	const double AllowedD = 16.00;
	
	double Mealfee;
	
	cout << endl << "Did you eat a meal upon your departure? (Y/N) : " << endl;
	char user_choice = acceptInput(user_choice);
	
	if (user_choice == 'Y' || user_choice == 'y')
	{
		cout << "How much was your meal? " << endl << "$";
    	Mealfee = acceptInput(Mealfee, 0);
    	
    	total_expenses += Mealfee;
    	
    	if(departure_time < 7)
    	{
    		total_allowable_expenses += AllowedB;
    		
    		if(Mealfee > AllowedB)
    		total_reimbursement += (Mealfee - AllowedB);
    		
    		else if(Mealfee <= AllowedB)
    		total_amount_saved += Mealfee;
		}
		
		else if(departure_time >= 7 && departure_time < 12)
		{
			total_allowable_expenses += AllowedL;
			
			if(Mealfee > AllowedL)
    		total_reimbursement += (Mealfee - AllowedL);
    		
    		else if(Mealfee <= AllowedL)
    		total_amount_saved += Mealfee;
		}
		
		else if (departure_time >= 12 && departure_time < 18)
		{
			total_allowable_expenses += AllowedD;
			
			if(Mealfee > AllowedD)
    		total_reimbursement += (Mealfee - AllowedD);
    		
    		else if(Mealfee <= AllowedD)
    		total_amount_saved += Mealfee;
		}
		
		else if(departure_time >=18)
		total_reimbursement += Mealfee;
	}
	
	cout << endl << "Did you eat a meal upon your arrival? (Y/N) : " << endl;
    user_choice = acceptInput(user_choice);

    if(user_choice == 'Y' || user_choice == 'y')
    {
        cout << "How much was your meal? " << endl << "$";
        Mealfee = acceptInput(Mealfee, 0);

        total_expenses += Mealfee;

        if(arrival_time <= 8)
            total_reimbursement += Mealfee;

        else if(arrival_time > 8 && arrival_time <= 13)
        {
            total_allowable_expenses += AllowedB;

            if(Mealfee > AllowedB)
                total_reimbursement += (Mealfee - AllowedB);

            else if(Mealfee <= AllowedB)
                total_amount_saved += Mealfee;
        }

        else if(arrival_time > 13 && arrival_time <= 19)
        {
            total_allowable_expenses += AllowedL;

            if(Mealfee > AllowedL) 
                total_reimbursement += (Mealfee - AllowedL);

            else if(Mealfee <= AllowedL)
                total_amount_saved += Mealfee; 
        }

        else if(arrival_time > 19)
        {
            total_allowable_expenses += AllowedD;

            if(Mealfee > AllowedD)
                total_reimbursement += (Mealfee - AllowedD);

            else if(Mealfee <= AllowedD)
                total_amount_saved += Mealfee;
        }
    }
}


//void for display_Total to be called in main
void display_Totals(int totaldays,
                    double departure_time,
                    double arrival_time,
                    double total_expenses,
                    double total_allowable_expenses,
                    double total_reimbursement,
                    double total_amount_saved)

{
    cout << "\n\nTotal days on trip: " << totaldays << endl;
    cout << "Time of departure: " << departure_time << endl;
    cout << "Time of arrival: " << arrival_time << endl;
    cout << "Total expenses: $" << total_expenses << endl;
    cout << "Total allowable expenses: $" << total_allowable_expenses << endl;
    cout << "Total reimbursement: $" << total_reimbursement << endl;
    cout << "Total amount saved: $" << total_amount_saved << endl << endl;
}