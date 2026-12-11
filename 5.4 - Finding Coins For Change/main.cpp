/*
 Project description:
 Write a program that tells what coins to give out for any amount of change from 1 cent to 99 cents. For example, if the amount is 86 cents, the output would be something like the following:
 86 cents can be given as 3 quarter(s) 1 dime(s) and 1 penny(pennies)
 Use coin denominations of 25 cents (quarters), 10 cents (dimes), and 1 cent (pennies). Do not use nickel and half-dollar coins.
 Include a loop that lets the user repeat this computation for new input values until the user says he or she wants to end the program. (Hint: Use integer division and the % operator to implement this function.)
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;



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



//Returns the given string vector as one string with standard punctuation (ex: {"a","b","c"} would be "a, b, and c")
string listToString(vector<string> list)
{
    //Handles the cases where commas aren't needed
    if (list.size() == 0) { return "nothing"; }
    if (list.size() == 1) { return list[0]; }
    if (list.size() == 2) { return list[0]+" and "+list[1]; }
    
    //Adds the elements in list to the output string
    string str = list[0]+", ";
    for (int i = 1; i < list.size() - 1; i++)
    {
        str += list[i] + ", ";
    }
    return str + "and " + list[list.size()-1];
}



//Finds the list of change that should be returned for the given number of cents
string findChange(int valueRemaining)
{
    //The coins (from largest to smallest value)
    const int COIN_VALUES[] = {25, 10, 5, 1};
    const string COIN_NAMES[] = {"quarter(s)", "dime(s)", "nickel(s)", "penny(-ies)"};
    
    //Finds how many of each coin needs to be returned
    vector<string> coins;
    for (int i = 0; i < 4; i++)
    {
        int numCoins = valueRemaining / COIN_VALUES[i];
        
        if (numCoins > 0)
        {
            valueRemaining %= COIN_VALUES[i];
            coins.push_back( to_string(numCoins)+" "+COIN_NAMES[i] );
        }
    }
    
    return listToString(coins);
}



int main()
{
    while (true)
    {
        //Asks for the number of cents to convert
        int targetValue = askPosInt("Value to convert to change (in cents): ", 99);
        
        //Gets the list of change and prints
        cout << targetValue << " cents can be given as "<< findChange(targetValue) <<endl;
        
        
        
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
