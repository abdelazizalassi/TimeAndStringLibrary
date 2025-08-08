#pragma once
#include<iostream>
#include"clsDate.h"
using namespace std;


class clsPeriod
{
public:
	clsDate dateStart;
	clsDate dateEnd;

	clsPeriod(clsDate dateStart,clsDate dateEnd) {
		this->dateStart = dateStart;
		this->dateEnd = dateEnd;
	}

	static bool isOverLapPeriod(clsPeriod period1,clsPeriod period2) {

		if (clsDate::isDate1BeforeDate2(period1.dateEnd,period2.dateStart)) {
			return false;
		}
		else if (clsDate::isDate1BeforeDate2(period2.dateEnd, period1.dateStart)) {
			return false;
		}
		return true;
	}

	bool isOverLapPeriodWithPeriod2(clsPeriod period2) {
		return isOverLapPeriod(*this, period2);
	}

	void print() {
		cout << "period start :";
			 dateStart.printDate();
			 cout << " , period end :";
			 dateEnd.printDate();

	}
};

