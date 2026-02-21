//
//  main.cpp
//  Project 3
//  Created by Spoorthi Saranu on 1/24/26

#include <iostream>
#include <string>
#include <cassert>
using namespace std;

int extractNumber(string s, size_t &position)
{
    int result = -1;
    int total = 0;
    for (; position < s.length(); position++)
    {
        char c = s.at(position);
        if (c >= '0' && c <= '9')
        {
            total = total * 10 + (c - '0');
            result = total;
        }
        else
        {
            break; // stop at first non-digit
        }
    }
    return result;
}

// Validator Function

bool isValidSlotMachineString(string slotstring)
{
    if (slotstring == "")
    {
        return false;
    }
    
    // Need to start with D
    
    if (slotstring.at(0) != 'D')
    {
        return false;
    }
    
    int balance = 0;
    
    bool wasLastBet = false;
    bool betWon = false;
    
    size_t position = 0;
    
    
    while (position < slotstring.length())
    {
        char validLetter = slotstring.at(position);
        
        // Only valid letters
        
        if (validLetter != 'D' && validLetter != 'B' && validLetter != 'W' && validLetter != 'C')
        {
            return false;
        }
        
        position = position + 1; // Moves past valid letter
        
        // Need digits after valid letter
        if (position >= slotstring.length())
        {
            return false;
        }
        
        if (slotstring.at(position) == '0')
        {
            return false;
        }
        
        int amount = extractNumber(slotstring, position);
        
        // Need to be greater than 0
        if (amount <= 0)
        {
            return false;
        }
        
        // Deposit
        
        if (validLetter == 'D')
        {
            balance = balance + amount;
            wasLastBet = false;
            betWon = false;
        }
        
        // Bet
        
        else if (validLetter == 'B')
        {
            if (amount > balance)
            {
                return false;
            }
            
            balance = balance - amount;
            wasLastBet = true;
            betWon = false;
        }
        
        // Win
        
        else if (validLetter == 'W')
        {
            if (!wasLastBet)
            {
                return false;
            }
            
            if (betWon)
            {
                return false;
            }
            
            balance = balance + amount;
            betWon = true;
            wasLastBet = false;
        }
        
        // Cashout
        
        else if(validLetter == 'C')
        {
            if (amount != balance)
            {
                return false;
            }
            
            balance = 0;
            wasLastBet = false;
            betWon = false;
        }
        
        // Balance should not be negative
        
        if (balance < 0)
        {
            return false;
        }
                
    }
    
    return true;
}
    
// ANALYZER FUNCTIONS

// Counters

int howManyDeposits(string slotstring)
{
    if (!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int count = 0;
    
    for (size_t i = 0; i < slotstring.length(); i++)
        if (slotstring.at(i) == 'D')
        {
            count++;
        }
    
    return count;
}

int howManyBets(string slotstring)
{
    if (!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int count = 0;
    
    for (size_t i = 0; i < slotstring.length(); i++)
        if (slotstring.at(i) == 'B')
        {
            count++;
        }
    
    return count;
}

int howManyWins(string slotstring)
{
    if (!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int count = 0;
    
    for (size_t i = 0; i < slotstring.length(); i++)
        if (slotstring.at(i) == 'W')
        {
            count++;
        }
    
    return count;
}

int howManyCashouts(string slotstring)
{
    if (!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int count = 0;
    
    for (size_t i = 0; i < slotstring.length(); i++)
        if (slotstring.at(i) == 'C')
        {
            count++;
        }
    
    return count;
}
    
    
// Summer Functions

int howMuchDeposited(string slotstring)
{
    if(!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int total = 0;
    size_t position = 0;
    
    while (position < slotstring.length())
    {
        char validLetter = slotstring.at(position);
        position++;
        
        int amount = extractNumber(slotstring, position);
        
        if (validLetter == 'D')
        {
            total = total + amount;
        }
    }
    
    return total;
}

int howMuchBet(string slotstring)
{
    if(!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int total = 0;
    size_t position = 0;
    
    while (position < slotstring.length())
    {
        char validLetter = slotstring.at(position);
        position++;
        
        int amount = extractNumber(slotstring, position);
        
        if (validLetter == 'B')
        {
            total = total + amount;
        }
    }
    
    return total;
}

int howMuchWon(string slotstring)
{
    if(!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int total = 0;
    size_t position = 0;
    
    while (position < slotstring.length())
    {
        char validLetter = slotstring.at(position);
        position++;
        
        int amount = extractNumber(slotstring, position);
        
        if (validLetter == 'W')
        {
            total = total + amount;
        }
    }
    
    return total;
}

int howMuchCashedout(string slotstring)
{
    if(!isValidSlotMachineString(slotstring))
    {
        return -1;
    }
    
    int total = 0;
    size_t position = 0;
    
    while (position < slotstring.length())
    {
        char validLetter = slotstring.at(position);
        position++;
        
        int amount = extractNumber(slotstring, position);
        
        if (validLetter == 'C')
        {
            total = total + amount;
        }
    }
    
    return total;
}

int main()

{

       
    // === Test cases for the validator ===

    assert( ! isValidSlotMachineString(""));    // Invalid: Empty string

    assert( ! isValidSlotMachineString("C10")); // Invalid: Must start with D

    assert( ! isValidSlotMachineString("D10B11"));

    // Invalid: Bet ($11) exceeds current balance ($10)

    assert( ! isValidSlotMachineString("D10B5C6"));

    // Invalid: Cashout ($6) doesn't match balance ($5)

    assert( ! isValidSlotMachineString("D10W5"));

    // Invalid: Win must follow a bet

    assert( isValidSlotMachineString("D10B5W1C6"));

    // A perfectly valid string


    // === Test cases for analyzers ===

    assert( howManyBets("D10B5W1C6") == 1 );

    // Valid string that doesn't end in a cashout is still valid for analysis

    assert( howMuchWon("D50B10W20B5W10") == 30 );

    // Analyzers must return -1 for any invalid string

    assert( howManyDeposits("invalid string") == -1 );

 

    cerr << "All tests succeeded" << endl;

}
