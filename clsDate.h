#pragma once
#pragma warning (disable:4996)
#include<iostream>
#include<vector>
#include<string>
#include"clsString.h"
#include<iomanip>
using namespace std;

class clsDate
{
private:
	short _day;
	short _month;
	short _year;
public:
	clsDate() {
		time_t timeNow = time(0);
		tm* ptr = localtime(&timeNow);
		_day = ptr->tm_mday;
		_month = ptr->tm_mon + 1;
		_year = ptr->tm_year + 1900;
	}

	clsDate(string date) {
		vector<string>vDate = clsString::vSplitString(date, "/");
		_day = stoi(vDate[0]);
		_month = stoi(vDate[1]);
		_year = stoi(vDate[2]);
	}

	clsDate(short day, short month, short year) {
		_day = day;
		_month = month;
		_year = year;
	}

	clsDate(short dateOrderInYear, short year) {
		clsDate Date1 = getDateFromOrderDayInYear(dateOrderInYear, year);
		_day = Date1._day;
		_month = Date1._month;
		_year = Date1._year;
	}
	static bool isLeapYear(short year) {
		return (year % 400 == 0 || year % 100 != 0 && year % 4 == 0);
	}
	bool isLeapYear() {
		return isLeapYear(_year);
	}

	static short numberDayInMonth(short month, short year) {
		if (month < 0 || month>12) {
			return 0;
		}
		short arrNumDayInMonth[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return month == 2 ? isLeapYear(year) ? 29 : 28
			: arrNumDayInMonth[month - 1];
	}
	short  numberDayInMonth() {
		return numberDayInMonth(_month, _year);
	}


	static clsDate getDateFromOrderDayInYear(short dateOrderInYear, short year) {
		short remeainderDay = dateOrderInYear;
		clsDate date;
		short monthDays = 0;
		date._year = year;
		date._month = 1;
		while (remeainderDay > monthDays) {
			monthDays = numberDayInMonth(date._month, date._year);

			if (remeainderDay > monthDays) {
				date._month++;
				remeainderDay -= monthDays;
			}
			else
			{
				date._day = remeainderDay;
			}
		}
		return date;
	}
	void getDateFromOrderDayInYear(short dateOrderInYear) {
		clsDate date;
		date = getDateFromOrderDayInYear(dateOrderInYear, _year);
	}

	void setDay(short day) {
		_day = _day;
	}
	short getDay() {
		return _day;
	}
	__declspec(property(get = getDay, put = setDay))short day;

	void setMonth(short month) {
		_month = month;
	}
	short getMonth() {
		return _month;
	}
	__declspec(property(get = getMonth, put = setMonth))short month;

	void setYear(short year) {
		_year = year;
	}
	short getYear() {
		return _year;
	}
	__declspec(property(get = getYear, put = setYear))short year;

	static string dateToString(clsDate date) {
		return to_string(date.day) + "/" + to_string(date.month) + "/" + to_string(date.year);
	}
	string dateToString() {
		return dateToString(*this);
	}
	void printDate() {
		cout << dateToString();
	}

	static clsDate getSystemDate() {
		short day, month, year;
		time_t d_now_seconds = time(0);
		tm* ptr_local_time = localtime(&d_now_seconds);
		day = ptr_local_time->tm_mday;
		month = ptr_local_time->tm_mon + 1;
		year = ptr_local_time->tm_year + 1900;
		return clsDate(day, month, year);
	}

	static bool isVaildDate(clsDate date) {
		if (date._day < 1 || date._day>31) {
			return false;
		}
		else if (date._month < 1 || date._month>12) {
			return false;
		}
		else if (date._year < 1) {
			return false;
		}
		if (date._month == 2) {
			if (isLeapYear(date._year)) {
				if (date._day > 29)
					return false;
			}
			else
			{
				if (date._day > 28)
					return false;
			}
		}
		if (date._day > numberDayInMonth(date._month, date._year)) {
			return false;
		}
		return true;
	}
	bool isVaildDate() {
		return isVaildDate(*this);
	}

	static short numberDayInYear(short year) {
		return	isLeapYear(year) ? 366 : 365;
	}
	short numberDayInYear() {
		return numberDayInYear(_year);
	}

	static short numberHourInYear(short year) {
		return numberDayInYear(year) * 24;
	}
	short numberHourInYear() {
		return numberHourInYear(_year);
	}

	static int numberMinutesInYear(short Year) {
		return numberHourInYear(Year) * 60;
	}
	int numberMinutesInYear() {
		return numberHourInYear(_year) * 60;
	}

	static int numberSecoundsInYear(short year) {
		return numberMinutesInYear(year) * 60;
	}
	int numberSecoundsInYear() {
		return numberMinutesInYear() * 60;
	}

	static short numberHourInMonth(short month, short year) {
		return numberDayInMonth(month, year) * 24;
	}
	short numberHourInMonth() {
		return numberHourInMonth(_month, _year) * 24;
	}

	static int numberMinutesInMonth(short month, short year) {
		return numberHourInMonth(month, year) * 60;
	}
	int numberMinutesInMonth() {
		return numberMinutesInMonth(_month, _year) * 60;
	}

	static int numberSecoundsInMonth(short month, short year) {
		return numberMinutesInMonth(month, year) * 60;
	}
	int numberSecoundsInMonth() {
		return numberSecoundsInMonth(_month, _year) * 60;
	}

	static short dayOfWeekOrder(short day, short month, short year) {
		clsDate date;
		date._day = day;
		date.month = month;
		date._year = year;
		if (isVaildDate(date)) {
			int a = (14 - month) / 12;
			int y = year - a;
			int m = month + 12 * a - 2;

			int d = 0;

			d = (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
			return d; //
		}
		else
		{
			return 8;
		}

	}
	short dayOfWeekOrder() {
		return dayOfWeekOrder(_day, _month, _year);
	}

	static string dayShortName(short dayOrder) {
		vector<string>vShortName = { "Sun","Mon","Tus","Wed","Thi","Fri","Sat","Eror date change Date" };
		return vShortName[dayOrder];
	}
	static string dayShortName(short day, short month, short year) {
		return dayShortName(dayOfWeekOrder(day, month, year));
	}
	string dayShortName() {
		return dayShortName(_day, _month, _year);
	}

	static string monthShortName(short monthNumber) {
		string arrNameMonth[] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
		return arrNameMonth[monthNumber - 1];
	}
	string monthShortName() {
		return monthShortName(_month);
	}

	static void printClinderByMonth(short month, short year) {
		short orderFirstDay = dayOfWeekOrder(1, month, year);
		short numberDays = numberDayInMonth(month, year);
		printf("_________________%s__________________\n", monthShortName(month).c_str());
		printf("Sun   Mon   Tus   Wed   Thi   Fri   Sat\n");
		int i;
		for (i = 0; i < orderFirstDay; i++) {
			if (i < orderFirstDay) {
				printf("      ");
			}
		}
		for (int j = 1; j <= numberDays; j++) {
			printf("%2d    ", j);
			if (++i == 7) {
				i = 0;
				cout << "\n";
			}
		}
		printf("\n______________________________________\n");

	}
	void printClinderByMonth() {
		return printClinderByMonth(_month, _year);
	}

	static void printYearClinder(short year) {
		printf("______________________________________\n");
		printf("                  Year Clinder[%d]\n", year);
		printf("______________________________________\n");
		for (int i = 1; i <= 12; i++) {
			printClinderByMonth(i, year);
			cout << endl;
		}
	}
	void printYearClinder() {
		return printYearClinder(_year);
	}

	static bool isDate1BeforeDate2(clsDate date1, clsDate date2) {
		return	date1._year < date2._year ? true :
			date1._year == date1._year ? date1._month < date2._month ? true :
			date1._month == date2._month ? date1._day < date2._day ? true : false : false : false;
	}
	bool isDate1BeforeDate2(clsDate date2) {
		return isDate1BeforeDate2(*this, date2);
	}

	static clsDate increaseDateByOne(clsDate& date) {
		if (isVaildDate(date)) {
			if (date._month == 12) {
				if (date._day == numberDayInMonth(date._month, date._year)) {
					date._month = 1;
					date._year++;
					date._day = 1;
				}
				else
				{
					date._day++;
				}
			}
			else
			{
				if (date._day == numberDayInMonth(date._month, date._year)) {
					date._day = 1;
					date._month++;
				}
				else
				{
					date._day++;
				}
			}
		}
		else
		{
			cout << "Erorr date ";
			return date;
		}
		return date;

	}

	static short daysFromTheBeginingTheYear(short day, short month, short year) {
		short days = 0;

		for (int i = 1; i < month; i++) {
			days += numberDayInMonth(i, year);
		}
		return days + day;
	}
	short daysFromTheBeginingTheYear() {
		return daysFromTheBeginingTheYear(_day, _month, _year);
	}

	void addDays(short daysNum) {
		if (isVaildDate()) {
			short remainderDays = daysNum + daysFromTheBeginingTheYear(_day, _month, _year);
			short monthDays = 0;

			while (true) {
				monthDays = numberDayInMonth(_month, _year);
				if (monthDays < remainderDays) {
					remainderDays -= monthDays;
					_month++;

					if (_month > 12) {
						_month = 1;
						_year++;
					}
				}
				else
				{
					_day = remainderDays;
					break;
				}
			}
		}

	}

	static bool isDate1EquelDate2(clsDate d1, clsDate d2) {
		return d1._day == d2._day ? d1._month == d2._month ? d1._year == d2._year ? true : false : false : false;
	}
	bool isDate1EquelDate2(clsDate d2) {
		return isDate1EquelDate2(*this, d2);
	}

	static bool isLastDayMonth(clsDate date) {
		return date._day == numberDayInMonth(date._month, date._year);
	}
	bool isLastDayMonth() {
		return  isLastDayMonth(*this);
	}

	static bool isLastMonthInYear(short month) {
		return month == 12;
	}
	bool isLastMonthInYear() {
		return isLastMonthInYear(_month);
	}

	static clsDate addOneDay(clsDate& date) {
		if (isLastDayMonth(date)) {
			date._day = 1;
			if (isLastMonthInYear(date._month)) {
				date._day = 1;
				date._month = 1;
				date._year++;
			}
			else
			{
				date._month++;
				date._day = 1;
			}

		}
		else
		{
			date._day++;
		}
		return date;
	}
	void addOneDay() {
		*this = addOneDay(*this);
	}

	static void swapDate(clsDate& date1, clsDate& date2) {
		clsDate tempDate;
		tempDate = date1;
		date1 = date2;
		date2 = tempDate;
	}
	void swapDate(clsDate& date2) {
		return swapDate(*this, date2);
	}

	static int getDaysDifferanceBetweenTwoDate(clsDate date1, clsDate date2, bool includeEndDays = false) {
		short days = 0;
		short flagSwap = 1;
		if (!isDate1BeforeDate2(date1, date2)) {
			swapDate(date1, date2);
			flagSwap = -1;
		}
		while (isDate1BeforeDate2(date1, date2)) {
			days++;
			date1 = addOneDay(date1);
		}
		return includeEndDays ? ++days * flagSwap : days * flagSwap;

	}
	int getDaysDifferanceBetweenTwoDate(clsDate date2, bool includeEndDays = false) {
		return getDaysDifferanceBetweenTwoDate(*this, date2, includeEndDays);
	}

	static int calculateMyAgeInDays(clsDate myDate) {
		return getDaysDifferanceBetweenTwoDate(myDate, getSystemDate(), true);
	}

	static clsDate increaseDateByOneWeek(clsDate& date) {
		for (int i = 0; i < 7; i++) {
			date = increaseDateByOne(date);
		}
		return date;
	}
	void increaseDateByOneWeek() {
		increaseDateByOneWeek(*this);
	}

	static clsDate increaseDateByXweek(short weeksNumber, clsDate& date) {
		for (int i = 0; i < weeksNumber; i++) {
			date = increaseDateByOneWeek(date);
		}
		return date;
	}
	void increaseDateByXweek(short weeksNumber) {
		increaseDateByXweek(weeksNumber, *this);
	}

	static clsDate increaseDateByOneMonth(clsDate& date) {
		if (date._month == 12) {
			date._month = 1;
			date._year++;
		}
		else
		{
			date._month++;
		}

		short numberCurrentMonth = numberDayInMonth(date._month, date._year);
		if (date._day > numberCurrentMonth) {
			date._day = numberCurrentMonth;
		}
		return date;
	}
	clsDate increaseDateByOneMonth() {
		return increaseDateByOneMonth(*this);
	}

	static clsDate increaseDateByXdays(short daysNumber, clsDate& date) {

		for (int i = 0; i < daysNumber; i++) {
			date = addOneDay(date);
		}
		return date;
	}
	void increaseDateByXdays(short numberDays) {
		increaseDateByXdays(numberDays, *this);
	}

	static clsDate increaseDateByXmonths(short numberMonths, clsDate& date) {
		for (int i = 0; i < numberMonths; i++) {
			date = increaseDateByOneMonth(date);
		}
		return date;
	}
	void increaseDateByXmonths(short numberMonth) {
		increaseDateByXmonths(numberMonth, *this);
	}

	static clsDate increaseDateByOneYear(clsDate& date) {
		date._year = date._year++;
		return date;
	}
	void increaseDateByOneYear() {
		increaseDateByOneYear(*this);
	}

	static clsDate increaseDateByXyears(short numYears, clsDate& date) {
		date._year += numYears;
		return date;
	}
	void increaseDateByXyears(short numYears) {
		increaseDateByXyears(numYears, *this);
	}

	static clsDate increaseDateByOneDecade(clsDate& date) {
		date._year += 10;
		return date;
	}
	void increaseDateByOneDecade() {
		increaseDateByOneDecade(*this);
	}

	static clsDate increaseDateByXdecade(short numDecade, clsDate& date) {
		date._year += numDecade * 10;
		return date;
	}
	void increaseDateByXdecade(short numDecade) {
		increaseDateByXdecade(numDecade, *this);
	}

	static clsDate increaseDateByOneCenturey(clsDate& date) {
		date._year += 100;
		return date;
	}
	void increaseDateByOneCenturey() {
		increaseDateByOneCenturey(*this);
	}

	static clsDate increaseDateByOneMilinume(clsDate& date) {
		date._year += 1000;
		return date;
	}
	void increaseDateByOneMilinume() {
		increaseDateByOneMilinume(*this);
	}

	static clsDate decreaseDateByOneDay(clsDate& date) {
		if (date._day == 1) {
			if (date._month == 1) {
				date._day = 31;
				date._month = 12;
				date._year--;
			}
			else
			{
				date._month--;
				date._day = numberDayInMonth(date._month, date._year);
			}
		}
		else
		{
			date._day--;
		}
		return date;
	}
	void decreaseDateByOneDay() {
		decreaseDateByOneDay(*this);
	}

	static clsDate decreaseDateByOneWeek(clsDate& date) {
		for (int i = 0; i < 7; i++) {
			date = decreaseDateByOneDay(date);
		}
		return date;
	}
	void decreaseDateByOneWeek() {
		decreaseDateByOneWeek(*this);
	}

	static clsDate decreaseDateByXweeks(short numWeeks, clsDate& date) {
		for (int i = 0; i < numWeeks; i++) {
			date = decreaseDateByOneWeek(date);
		}
		return date;
	}
	void decreaseDateByXweeks(short numWeeks) {
		decreaseDateByXweeks(numWeeks, *this);
	}

	static clsDate decreaseDateByOneMonth(clsDate& date) {

		if (date._month == 1) {
			date._month = 12;
			date._year--;
		}
		else
		{
			date._month--;
		}
		short currentDayInMonth = numberDayInMonth(date._month, date._year);
		if (date._day > currentDayInMonth) {
			date._day = currentDayInMonth;
		}
		return date;
	}
	void decreaseDateByOneMonth() {
		decreaseDateByOneMonth(*this);
	}

	static clsDate decreaseDateByXdays(short daysNumber, clsDate& date) {
		for (int i = 0; i < daysNumber; i++) {
			date = decreaseDateByOneDay(date);
		}
		return date;
	}
	void decreaseDateByXdays(short daysNumber) {
		decreaseDateByXdays(daysNumber, *this);
	}

	static clsDate decreaseDateByXmonths(short numberMonths, clsDate& date) {
		for (int i = 0; i < numberMonths; i++) {
			date = decreaseDateByOneMonth(date);
		}
		return date;
	}
	void decreaseDateByXmonths(short numMonths) {
		decreaseDateByXmonths(numMonths, *this);
	}

	static clsDate decreaseDateByOneYear(clsDate& date) {
		date._year--;
		return date;
	}
	void decreaseDateByOneYear() {
		decreaseDateByOneYear(*this);
	}

	static clsDate decreaseDateByXyears(short numYears, clsDate& date) {
		for (int i = 0; i < numYears; i++) {
			date = decreaseDateByOneYear(date);
		}
		return date;
	}
	void decreaseDateByXyears(short numberYears) {
		decreaseDateByXyears(numberYears, *this);
	}

	static clsDate decreaseDateByOneDecade(clsDate& date) {
		date._year -= 10;
		return date;
	}
	void decreaseDateByOneDecade() {
		decreaseDateByOneDecade(*this);
	}

	static clsDate decreaseDateByXDecade(short decade, clsDate& date) {
		date._year -= 10 * decade;
		return date;
	}
	void decreaseDateByXDecade(short decade) {
		decreaseDateByXDecade(decade, *this);
	}

	static clsDate decreaseDateByOneCenturey(clsDate& date) {
		date._year -= 100;
		return date;
	}
	void decreaseDateByOneCenturey() {
		decreaseDateByOneCenturey(*this);
	}

	static clsDate decreaseDateByOneMillenum(clsDate& date) {
		date._year -= 1000;
		return date;
	}
	void decreaseDateByOneMillenum() {
		decreaseDateByOneMillenum(*this);
	}

	static bool isEndOfWeek(clsDate date) {
		return (dayOfWeekOrder(date._day, date._month, date._year) == 6);
	}
	void isEndOfWeek() {
		isEndOfWeek(*this);
	}

	static bool isWeekEnd(clsDate date) {
		short dayOrder = dayOfWeekOrder(date._day, date._month, date._year);
		return dayOrder == 5 || dayOrder == 6;
	}
	void isWeekEnd() {
		isWeekEnd(*this);
	}

	static bool isBusniessDay(clsDate date) {
		return  !isWeekEnd(date);
	}
	void isBusniessDay() {
		isBusniessDay(*this);
	}

	static short daysUntilTheEndOfWeek(clsDate date) {
		return 6 - dayOfWeekOrder(date._day, date._month, date._year);
	}
	short daysUntilTheEndOfWeek() {
		return daysUntilTheEndOfWeek(*this);
	}

	static short DaysUntilTheEndOfMonth(clsDate date) {
		clsDate endDate;
		endDate._day = numberDayInMonth(date._month, date._year);
		endDate._month = date._month;
		endDate._year = date._year;

		return getDaysDifferanceBetweenTwoDate(date, endDate, true);
	}
	short DaysUntilTheEndOfMonth() {
		return DaysUntilTheEndOfMonth(*this);
	}

	static short daysUntilTheEndOfYear(clsDate date) {
		clsDate dateEnd;
		dateEnd._day = 31;
		dateEnd._month = 12;
		dateEnd._year = date._year;
		return getDaysDifferanceBetweenTwoDate(date, dateEnd, true);

	}
	short daysUntilTheEndOfYear() {
		return daysUntilTheEndOfYear(*this);
	}

	static short calculateBusinessDay(clsDate dateFrom, clsDate dateTo) {
		short counter = 0;
		while (isDate1BeforeDate2(dateFrom, dateTo)) {
			if (isBusniessDay(dateFrom)) {
				counter++;
			}
			dateFrom = addOneDay(dateFrom);
		}
		return counter;

	}

	static short calculateVicationDaysIfYouNeed(clsDate dateFrom, clsDate dateTo) {
		return calculateBusinessDay(dateFrom, dateTo);
	}

	static clsDate calculateVicationDaysReturnDate(clsDate& dateFrom, short veccationDays) {
		short numWeekEnd = 0;

		for (int i = 0; i < veccationDays; i++) {
			if (isWeekEnd(dateFrom))
				numWeekEnd++;
			dateFrom = addOneDay(dateFrom);
		}

		for (int i = 0; i < numWeekEnd; i++) {
			dateFrom = addOneDay(dateFrom);
		}
		return dateFrom;
	}

	static bool isDate1AfterDate2(clsDate date1, clsDate date2) {
		return isDate1BeforeDate2(date1, date2) ? false : isDate1EquelDate2(date1, date2) ? false : true;
	}
	bool isDate1AfterDate2(clsDate date2) {
		return isDate1BeforeDate2(*this, date2);
	}

	enum enCompareDate {
		before = 1, equel = 2, after = 3
	};
	static enCompareDate compareDate(clsDate date1, clsDate date2) {
		enCompareDate compareDate;
		return isDate1BeforeDate2(date1, date2) ? compareDate = enCompareDate::before :
			isDate1EquelDate2(date1, date2) ? compareDate = enCompareDate::equel : compareDate = enCompareDate::after;
	}
	enCompareDate compareDate(clsDate date2) {
		return compareDate(*this, date2);
	}

};