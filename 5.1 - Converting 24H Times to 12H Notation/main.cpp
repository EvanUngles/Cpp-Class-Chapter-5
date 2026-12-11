/*
 Project description:
 Write a program that converts from 24-hour notation to 12-hour notation. For example, it should convert 14:25 to 2:25 PM. The input is given as two integers.
 There should be at least three functions, one for input, one to do the conversion, and one for output. Record the AM/PM information as a value of type char, ‘A’ for AM and ‘P’ for PM. Thus, the function for doing the conversions will have a call-by-reference formal parameter of type char to record whether it is AM or PM. (The function will have other parameters as well.)
 Include a loop that lets the user repeat this computation for new input values again and again until the user says he or she wants to end the program.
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
Time askTime24H()
{
    while (true)
    {
        cout << "Enter the time in 24-hour notation: ";
        string response; cin >> response;
        //Clears any backlog of characters to be read by cin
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
        //Asks for the time, converts it, then prints the result
        Time time = askTime24H();
        convertTo12H(time);
        cout << "Converted to 12-hour notation: " << toString(time) <<endl;
        
        
        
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
