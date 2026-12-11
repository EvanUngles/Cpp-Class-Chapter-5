/*
 Project description:
 Write a program that inputs a date (for example, July 4, 2008) and outputs the day of the week that corresponds to that date. The following algorithm is from http://en.wikipedia.org/wiki/Calculating_the_day_of_the_week. The implementation will require several functions.
 bool isLeapYear(int year);
 This function should return true if year is a leap year and false if it is not. Here is pseudocode to determine a leap year:
     leap_year = (year divisible by 400) or (year divisible by 4 and year not divisible by 100))
 int getCenturyValue(int year);
 This function should take the first two digits of the year (that is, the century), divide by 4, and save the remainder. Subtract the remainder from 3 and return this value multiplied by 2. For example, the year 2008 becomes: (20/4) = 5 with a remainder of 0. 3 − 0 = 3. Return 3 * 2 = 6.
 int getYearValue(int year);
 This function computes a value based on the years since the beginning of the century. First, extract the last two digits of the year. For example, 08 is extracted for 2008. Next, factor in leap years. Divide the value from the previous step by 4 and discard the remainder. Add the two results together and return this value. For example, from 2008 we extract 08. Then (8/4) = 2 with a remainder of 0. Return 2 + 8 = 10.
 int getMonthValue(int month, int year);
 This function should return a value based on the table below and will require invoking the isLeapYear function.
 Month      Return Value
 January    0 (6 if year is a leap year)
 February   3 (2 if year is a leap year)
 March      3
 April      6
 May        1
 June       4
 July       6
 August     2
 September  5
 October    0
 November   3
 December   5
 
 Finally, to compute the day of the week, compute the sum of the date’s day plus the values returned by getMonthValue, getYearValue, and getCenturyValue. Divide the sum by 7 and compute the remainder. A remainder of 0 corresponds to Sunday, 1 corresponds to Monday, etc., up to 6, which corresponds to Saturday. For example, the date July 4, 2008 should be computed as (day of month) + (getMonthValue) + (getYearValue) + (getCenturyValue) = 4 + 6 + 10 + 6 = 26. 26/7 = 3 with a remainder of 5. The fifth day of the week corresponds to Friday.
 Your program should allow the user to enter any date and output the corresponding day of the week in English. This program should include a void function named getInput that prompts the user for the date and returns the month, day, and year using pass-by-reference parameters. You may choose to have the user enter the date’s month as either a number (1–12) or a month name.
 */

#include <iostream>
#include <string>
using namespace std;



//A simple data structure to make things easier
struct Date
{
    int month, day, year;
};



//Returns true if the given year is a leap year
bool isLeapYear(int year)
{
    return (year % 400) == 0 || ( (year % 4) == 0 && (year % 100) != 0);
}

//Calculates the value associated with the given century
int getCenturyValue(int year)
{
    int century = static_cast<int>(year/100);
    return (3 - (century % 4)) * 2;
}

//Calculates the value associated with the given year
int getYearValue(int year)
{
    int digits = year % 100;
    return (digits / 4) + digits;
}

//Calculates the value associated with the given month/year
int getMonthValue(int month, int year)
{
    //Checks if it's one of the special cases with the leap year
    if (isLeapYear(year))
    {
        if (month == 1) { return 6; }
        if (month == 2) { return 2; }
    }
    
    //Returns the value from the table
    const int MONTH_VALS[] = {0,3,3,6,1,4,6,2,5,0,3,5};
    return MONTH_VALS[month-1];
}



//Asks for a date until the user gives a valid response
Date askDate()
{
    const string MONTHS[] = {"jan","feb","mar","apr","may","jun","jul","aug","sep","oct","nov","dec"};
    
    while (true)
    {
        cout << "Enter a date in the form of \"Month Day, Year\": ";
        string response; getline(cin, response);
        
        try
        {
            //Separates the month, day, and year substrings
            string monthStr = response.substr(0, response.find(' '));
            string dayStr = response.substr(response.find(' ') + 1, response.find(',') - response.find(' ')-1);
            string yearStr = response.substr(response.find(',') + 2);
            
            
            
            //Shortens monthStr to 3 characters and converts it to lowercase
            monthStr = monthStr.substr(0,3);
            for (char& ch : monthStr) { ch = tolower(ch); }
            
            //Checks if it's a valid month
            int month = -1;
            for (int i = 0; i < 12; i++)
            {
                if (monthStr == MONTHS[i]) { month = i+1; break; }
            }
            
            //If monthStr isn't a valid month
            if (month == -1) { throw string("Invalid month"); }
            
            
            
            //Checks that the day and year are the correct number of digits
            if (dayStr.length() != 1 && dayStr.length() != 2) { throw string("The day must be either 1 or 2 digits"); }
            if (yearStr.length() != 4) { throw string("The year must be 4-digits"); }
            
            //Tries to convert the day and year into numbers
            try
            {
                int day = stod(dayStr);
                int year = stod(yearStr);
                
                //Checks that the day and year are whole numbers
                if (day != floor(day) || year != floor(year)) { throw string("The day and year must be whole numbers"); }
                
                
                //Checks if the day number is valid
                int MONTH_LENGTHS[] = {31,28,31,30,31,30,31,31,30,31,30,31};
                if (month == 2 && isLeapYear(year)) { MONTH_LENGTHS[1]++; }
                if (day <= 0 || day > MONTH_LENGTHS[month-1]) { throw string("Not a real day number"); }
                
                
                
                //Returns the date
                return { month, day, year };
            }
            catch (invalid_argument)
            {
                cout << "\nThe day and year must be numbers\n";
            }
        }
        catch (string reason)
        {
            cout << "\n" << reason << "\n";
        }
        catch (...)
        {
            cout << "\nThe date must be formatted as \"[Month] [Day], [Year]\"\n";
        }
    }
}



int main()
{
    while (true)
    {
        //Asks for the date
        Date date = askDate();
        
        //Calculates the total of the values
        int dayNum = date.day + getMonthValue(date.month, date.year) + getYearValue(date.year) + getCenturyValue(date.year);
        dayNum %= 7;
        
        //Converts the number to a day of the week
        const string DAYS[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
        cout << "The day of the week is "<< DAYS[dayNum] <<endl;
        
        
        
        //Asks if the user wants to repeat the calculation
        while (true)
        {
            cout << "\nWould you like to run the calculation again? (y/n) ";
            char response = cin.get();
            
            //Clears the backlog of characters to be read by cin
            cin.ignore(10000, '\n');
            
            if (tolower(response) == 'y')
            {
                cout << endl;
                break;
            }
            else if (tolower(response) == 'n')
            {
                return 0;
            }
            cout << "Sorry, I didn't understand that, please enter either \"y\" (for yes) or \"n\" (for no)";
        }
    }
}
