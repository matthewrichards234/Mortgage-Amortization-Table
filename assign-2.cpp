#include <iostream>
#include <cmath> // For calculations we will need
#include <iomanip> // For formatting output. This will allow us to use 'fixed', 'setprecision', 'showpoint' later for formatting
#include <string> // For user to enter file name
#include <fstream> // For creating and writing the file/actual amortization table

using namespace std;

string userFileName;

int main()
{
    // Declare our variables for user input
    double loanAmount, annualInterestRate, principalPerMonths;
    int numberOfYears;
    string fileName;

    // Declare some constants using all caps to avoid typing errors
    const int MAXLOAN = 9999999;
    const int PERCENTAGECONVERT = 100;

    // We will use a do-while loop, as we will need many user inputs within a certain range
    // We will convert some of these and use them for calculations later
    do
    {
        cout << "Enter loan amount (0-999999), for example 300000.90: ";
        cin >> loanAmount;
    } while (loanAmount <= 0 || loanAmount > MAXLOAN);

    do
    {
        cout << "Enter annual interest rate(0-30), for example 4.25 meaning 4.25%: ";
        cin >> annualInterestRate;
    } while (annualInterestRate <= 0 || annualInterestRate > 30);

    do
    {
        cout << "Enter no. of years as an integer(1-99), for example 30: ";
        cin >> numberOfYears;
    } while (numberOfYears < 1 || numberOfYears > 99);

    do
    {
        cout << "Enter additional principal per month (0-9999999), for example 300: ";
        cin >> principalPerMonths;
    } while (principalPerMonths < 0 || principalPerMonths > MAXLOAN);

    // Taking in user input for file name
    cout << "Send the mortgage amortization table to a file (enter a name): ";
    cin >> fileName;

    // We use 'ofstream' for the purpose of writing the new file
    ofstream outFile(fileName);

    // Now we declare new variables to run some calculations and change some values for the amortization sheet
    // We make sure to declare these before beginning outFile outputs
    double montlyInterestRate = (annualInterestRate / PERCENTAGECONVERT / 12); // 12 is the number of months in a year.
    double monthlyPayment = (loanAmount * montlyInterestRate) / (1 - 1 / pow(1 + montlyInterestRate, numberOfYears * 12)); // Formula provided by professor edited using monthlyInterestRate.
    double actualPayment = monthlyPayment + principalPerMonths;
    double balance = loanAmount;
    double interest, principal;

    // We use outFile since to create a separate document
    // The following lines are organizing the top of the sheet
    outFile << "MORTGAGE AMORTIZATION TABLE" << endl;
    outFile << fixed << setprecision(5) << showpoint; // Using setprecision for formatting
    outFile << endl << "Amount: " << "$" << loanAmount << endl;
    outFile << "Interest Rate: " << annualInterestRate << "%" << endl;
    outFile << "Number of Years: " << numberOfYears << endl;
    outFile << "Monthly Payment:" << "$" << monthlyPayment << endl;
    outFile << "Additional Principal: " << "$" << principalPerMonths << endl;
    outFile << "Actual Payment: " << "$" << actualPayment << endl;
    outFile << " Principal " << " Interest " << " Balance " << endl;

    // Let's use a for loop to continually print our rows
    // This will print the data for the user in their own personal amortization sheet
    int i; // Declare an i variable so we can loop through

    // This for loop will check for the balance being greater than actualPayment
    // When it is, the following calculations below will run over and over until the condition is met, printing a new row each time
    for (i = 1; balance > actualPayment; i++) {
        interest = montlyInterestRate * balance;
        principal = actualPayment - interest;
        balance -= principal; // Changed formula balance = principal - balance

        // This being inside of the for loop will help print the dollar signs for the first row, while formatting the rest of the rows until the for loop is complete
        outFile << fixed << setprecision(5) << showpoint;
        if (i > 1)
            outFile << "\t\t" << setw(5) << right << principal << "\t" << setw(5) << right << interest << "\t" << setw(5) << right << balance << endl;
        else
            outFile << "\t$\t" << setw(5) << right << principal << "\t" << setw(5) << right << interest << "\t" << setw(5) << right << balance << endl;
    }

    // This if statement is for the last line of the table
    // This will update the balance to 0
    // We also make sure to pay attentuin to the scope, outside of the last for loop
    if(balance < actualPayment)
    {
        interest = montlyInterestRate * balance;
        principal = balance;
        balance = 0;
        outFile << i << "\t$\t" << setw(5) << right << principal << "\t" << setw(5) << right << interest << "\t" << setw(5) << right << balance << endl;
    }

    outFile.close();

    system("pause"); //'Press to continue' in terminal command

    return 0;
}

