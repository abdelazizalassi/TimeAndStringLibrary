#include <iostream>
#include"clsDate.h"
#include"clsString.h"
#include "clsPeriod.h"
using namespace std;
int main()
{
	clsDate date1Start("3/3/2000");
	clsDate date1End("4/3/2000");

	clsDate date2Start("5/3/2000");
	clsDate date2End("6/3/2000");
	
	clsPeriod period1(date1Start, date1End);
	clsPeriod period2(date2Start, date2End);

	cout << clsPeriod::isOverLapPeriod(period1, period2) << endl;

	cout << period1.isOverLapPeriodWithPeriod2(period2) << endl;

	period1.print();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
