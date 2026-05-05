//remaking the HYSA calculator in cpp

//libraries
#include <format>
#include <iostream>

//namespaces
using namespace std;

//classes
class HYSA_Account 
{
    //private data
    double apy, initial_deposit, monthly_deposit, one_year_total,
        one_year_invested, three_year_total, three_year_invested,
        five_year_total, five_year_invested, custom_total, custom_invested;
    int custom_time = 0;

    public:
    //needs apy, initial deposit, monthly deposit, and custom year view
    HYSA_Account(double w, double x, double y, int z) 
    {
        apy = w;
        initial_deposit = x;
        monthly_deposit = y;
        custom_time = z;//default is  (#years for growth)
        one_year_invested = (initial_deposit + (monthly_deposit * 12.0));
        three_year_invested = (initial_deposit + (monthly_deposit * 36.0));
        five_year_invested = (initial_deposit + (monthly_deposit * 60.0));
        if(custom_time) custom_invested = (initial_deposit + (monthly_deposit * (custom_time * 12.0)));
        custom_total = 0;
    } 
    void calculate_growth();
    void print_growth();
};//HYSA Account

void HYSA_Account::calculate_growth() 
{
    //starting account balance
    int time = (custom_time == 0 || custom_time < 5) ? 60 : (custom_time * 12);//default time is 60, unless custom is specified
    double total = initial_deposit;
    int one_year = 11, three_years = 35, five_years = 59;

    cout << "\n" << time;

    //simulate compounding interest and monthly investments
    for (int i = 0; i < time; i++) 
    {
        //adding monthly deposit and apy interest
        total += monthly_deposit;
        total += (total * (apy/100.0/12.0));

        //catching totals overtime
        if(i == one_year) one_year_total = total;
        if(i == three_years) three_year_total = total;
        if(i == five_years) five_year_total = total;
        if(i == (custom_time * 12) - 1) custom_total = total;
    }
}

void HYSA_Account::print_growth() 
{
    cout << format("\n############\nAccount Details\n############\nAccount APY: {:.2f}\nInitial Investment: {:.2f}\nPlanned Monthly Deposit: {:.2f}\n\n############\nPotential Growth\n############\n1-Year Invested: {:.2f}\n1-Year Total: {:.2f}\n\n3-Year Invested: {:.2f}\n3-Year Total: {:.2f}\n\n5-Year Invested: {:.2f}\n5-Year Total: {:.2f}\n", apy, initial_deposit, monthly_deposit, one_year_invested, one_year_total, three_year_invested, three_year_total, five_year_invested, five_year_total);
    if(custom_time != 0) cout << format("\n{}-Year Invested: {:.2f}\n{}-Year Total: {:.2f}\n", custom_time, custom_invested, custom_time, custom_total);
}

//main
int main() 
{
    double w, x, y;
    int z = 0;
    char a;
    cout << "\nEnter the account's APY: ";
    cin >> w;
    cout << "\nEnter the initial deposit: ";
    cin >> x;
    cout << "\nEnter the planned monthly deposit: ";
    cin >> y;
    cout << "\nDo you want to see a custom timeline? (Y/N)";
    cin >> a;
    if(a == 'Y')
    {
        cout << "\nEnter the timeline you want to see in years: ";
        cin >> z;
    cout << "\nCalculating investment potential...";
    } else
    {
       cout << "\nCalculating investment potential..."; 
    }
    HYSA_Account account(w, x, y, z);

    account.calculate_growth();
    account.print_growth();
}

