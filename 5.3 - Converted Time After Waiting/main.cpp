/*
 Project description:
 Modify your program for Programming Project 2 so that it uses 12-hour notation, such as 3:45 PM.
 
        Programming project 2:
        Write a program that requests the current time and a waiting time as two integers for the number of hours and the number of minutes to wait.
        The program then outputs what the time will be after the waiting period. Use 24-hour notation for the times. Include a loop that lets the user repeat this calculation for additional input values until the user says she or he wants to end the program.
 */

#include <iostream>
#include <string>
using namespace std;



//A simple data structure to make things easier
struct Time
{
    int hour;
    int minute;
    char period; //'A' for AM, 'P' for PM, ' ' for 24-hour notation
};



//Repeatedly asks the given question until the user puts in a time in 24-hour notation
Time askTime(string question)
{
    while (true)
    {
        cout << question;
        string response; cin >> response;
        cin.ignore(10000, '\n');
        
        try
        {
            //Takes the substrings that would be the hour and minute portions of the time
            string hourStr = response.substr(0, response.find(':'));
            string minuteStr = response.substr(response.find(':') + 1);
            
            //Checks if either the hour or minute are the wrong length
            if ( !(hourStr.length() == 1 || hourStr.length() == 2) || minuteStr.length() != 2 ) { throw 0; }
            
            //Converts the hour and minute substrings to integers
            int hour = stoi(hourStr);
            int minute = stoi(minuteStr);
            
            //Checks if it's a real time
            if ((0 <= hour && hour < 24) && (0 <= minute && minute < 60) && (response.find('.') > response.length()))
            {
                return { hour, minute, ' ' };
            }
            
            //If the input is formatted correctly but isn't a real time (ex: -.1:63)
            cout << "\nPlease enter a valid time\n";
        }
        catch (...) //If there isn't a ':' or the hours/minutes aren't numbers
        {
            cout << "\nPlease enter a time in 24-hour notation\n";
        }
    }
}



//Converts a time from 24-hour notation to 12-hour notation
void convertTo12H(Time& time)
{
    //Checks if it's already in 12-hour notation
    if (time.period != ' ') { return; }
    
    //Sets the period to 'A' (AM) or 'P' (PM) and adjusts the hour
    if (time.hour >= 12)
    {
        time.hour -= 12;
        time.period = 'P';
    }
    else
    {
        time.period = 'A';
    }
    
    //Fixes the hour if it's 0 when it should be 12
    if (time.hour == 0) { time.hour = 12; }
}



//Repeatedly asks the given question until the user enters a positive integer that is <= max
int askPosInt(string question, int max)
{
    while (true)
    {
        try
        {
            //Asks the question and gets the response as a double
            cout << question;
            double num; cin >> num;
            cin.ignore(10000, '\n');
            
            
            
            //Checks if it's a whole number
            if (num == floor(num))
            {
                //Checks if it's within the accepted range
                if (num >= 0 && num <= max) { return num; }
                cout << "\nNumber must be between 0 and "<< max <<endl;
            }
            else //If it has a non-zero decimal
            {
                cout << "\nPlease enter a whole number\n";
            }
        }
        catch (invalid_argument) //If it's not a number
        {
            cout << "\nPlease enter a number\n";
        }
    }
}



//Creates a string with the formatted time stored in the given Time struct
string toString(Time time)
{
    //Adds the hour to the string
    string timeStr = to_string(time.hour) + ":";
    
    //Adds the minute to the string
    if (time.minute < 10) { timeStr += "0"; } //So 12:01 won't print as 12:1
    timeStr += to_string(time.minute);
    
    //Adds AM/PM if necessary
    if (time.period == 'A')      { timeStr += " AM"; }
    else if (time.period == 'P') { timeStr += " PM"; }
    
    return timeStr;
}



int main()
{
    while (true)
    {
        //Asks for the current time
        Time current = askTime("Enter the current time (in 24-hour notation): ");
        
        //Asks for the wait duration
        int waitHours = askPosInt("Hours to wait: ", 23);
        int waitMinutes = askPosInt("Minutes to wait: ", 59);
        
        
        
        //Adds the wait minutes to the current time
        current.minute += waitMinutes;
        //Makes sure it won't go over 60
        if (current.minute >= 60)
        {
            current.hour += floor(current.minute / 60);
            current.minute %= 60;
        }
        //Adds the wait hours to the current time
        current.hour = (current.hour + waitHours) % 24;
        
        
        
        //Converts to 12-hour notation and prints out the results
        convertTo12H(current);
        cout << "The time will be " << toString(current);
        
        
        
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
