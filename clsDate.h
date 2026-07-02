#pragma once
#include<iostream>
#include<string>
#include<vector>


#pragma warning(disable : 4996)

using namespace std;
class clsDate
{

	 int _Days;
	 int _Months;
	 int _Years;

	public:

		
	vector< string> Splite(string st, string Delemeter)
	{
		vector <string> vString;
		string word = "";
		int pos = 0;
		while ((pos = st.find(Delemeter)) != string::npos)
		{
			word = st.substr(0, pos);
			if (word != "")
			{
				vString.push_back(word);
			}
			st.erase(0, pos + Delemeter.length());
		}
		if (st != "")
		{
			vString.push_back(st);
		}

		return vString;
	}
	static bool IsLeapYear(short year)
	{
		return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	}
	bool IsLeapYear()
	{
		return IsLeapYear(_Years);
	}
static	short NumberOfDaysInMonth(short Year, short Month)
	{
		if (Month < 1 || Month > 12)
			return 0;

		short NumberOfDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Month == 2) ? (IsLeapYear(Year) ? 29 : 28) : NumberOfDays[Month - 1];
	}
short NumberOfDaysInMonth()
{
	return NumberOfDaysInMonth(_Years, _Months);
}
static	short NumberOfDaysFromBeginingOFYear(short Year, short Month, short Days)
	{
		short sum = 0;
		for (int i = 1; i < Month; i++)
		{
			sum += NumberOfDaysInMonth(Year, i);
		}
		return sum += Days;
	}
	short NumberOfDaysFromBeginingOFYear()
	{
		return NumberOfDaysFromBeginingOFYear(_Years, _Months, _Days);
	}
	clsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);


		_Years = now->tm_year + 1900;
		_Months = now->tm_mon + 1;
		_Days = now->tm_mday;
		
	}
	clsDate(string Date)
	{
		vector <string> v = Splite(Date,"/");
		_Days = stoi(v[0]);
		_Months = stoi(v[1]);
		_Years = stoi(v[2]);

	}
	clsDate(int Days,int Months,int Years)
	{
		
		_Years = Years;
		_Months = Months;
		_Days = Days;
	}
	clsDate(int NumberOfDaysFromBeginingOfYear,int Year)
	{
		short Remaining = NumberOfDaysFromBeginingOfYear;
		short MonthDays = 0;
		_Months = 1;



		while (true)
		{
			MonthDays = NumberOfDaysInMonth(Year,_Months);

			if (Remaining > MonthDays)
			{
				Remaining = Remaining - MonthDays;
				_Months++;
				if (_Months > 12)
				{
					_Months = 1;
					Year += 1;
				}

			}
			else
			{
				_Days = Remaining;
				break;
			}

		}
		_Years = Year;
		
	}

	void Print()
	{
		cout << _Days << "/" << _Months << "/" << _Years << endl;
	}
	static bool Is31DaysOr30Days(int Month)
	{
		return (Month == 4 || Month == 6 || Month == 9 || Month == 11);

	}
	bool Is31DaysOr30Days()
	{
		return Is31DaysOr30Days(_Months);
	}
static	short DayOrder(short Year, short Month, short Day)
	{
		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month + (12 * a) - 2;

		short d = (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
		return d;
	}
	short DayOrder()
	{
		return DayOrder(_Years, _Months, _Days);
	}
	static string DayName(short DayOrder)
	{
		string DayOfWeek[7] = { "Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday" };

		return DayOfWeek[DayOrder];
	}
	static string MonthName(short Month)
	{
		string MonthOfYear[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };

		return MonthOfYear[Month - 1];
	}
	string MonthName()
	{
		return MonthName(_Months);
	}
	static void PrintMonthCalendar(short Year, short Month)
	{

		short Start = DayOrder(Year, Month, 1);
		short NumberOfDaysInMonthf = NumberOfDaysInMonth(Year, Month);

		printf("  _______________%s_______________\n\n",
			MonthName(Month).c_str());
		printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat \n");

		short j;
		for (j = 0; j < Start; j++)
		{
			printf("     ");
		}

		for (int i = 1; i <= NumberOfDaysInMonthf; i++)
		{
			printf("%5d", i);

			if (++j == 7)
			{
				cout << "\n";
				j = 0;
			}

		}

		printf("\n  _________________________________\n\n");


	}
	void PrintMonthCalendar()
	{
		PrintMonthCalendar(_Years, _Months);
	}
	static void PrintYearCalendar(short Year)
	{
		printf("_________________________________________\n\n");
		printf("            Calendar - %i\n", Year);
		printf("_________________________________________\n");
		for (int i = 1; i <= 12; i++)
		{
			PrintMonthCalendar(Year, i);
		}


	}
	void PrintYearCalendar()
	{
		PrintYearCalendar(_Years);
	}
	clsDate DateOfDay(clsDate Date, short TheAddedDays = 0)
	{

		short Remaining = TheAddedDays + NumberOfDaysFromBeginingOFYear(Date._Years, Date._Months, Date._Days);
		short MonthDays = 0;
		Date._Months = 1;



		while (true)
		{
			MonthDays = NumberOfDaysInMonth(Date._Years, Date._Months);

			if (Remaining > MonthDays)
			{
				Remaining = Remaining - MonthDays;
				Date._Months++;
				if (Date._Months > 12)
				{
					Date._Months = 1;
					Date._Years += 1;
				}

			}
			else
			{
		Date._Days = Remaining;
				break;
			}

		}
		return Date;
	}
	clsDate DateOfDay()
	{
		return DateOfDay(*this);
	}
	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Years < Date2._Years) ? true : ((Date1._Years == Date2._Years) ? (Date1._Months < Date2._Months) ? true : (Date1._Months == Date2._Months) ? (Date1._Days < Date2._Days) : false : false);
	}
	bool IsDate1BeforeDate2(clsDate Date2)
	{
		return IsDate1BeforeDate2(*this, Date2);
	}
	static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Years == Date2._Years) ? (Date1._Months == Date2._Months) ? (Date1._Days == Date2._Days) : false : false;
	}
	bool IsDate1EqualDate2(clsDate Date2)
	{
		return IsDate1EqualDate2(*this, Date2);
	}
	static bool IsLastDayInMonth(clsDate Date1)
	{
		return  (Date1._Days == NumberOfDaysInMonth(Date1._Years, Date1._Months));
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}
	static bool IsLastMonthInYear(short Month)
	{
		return (Month == 12);
	}
	bool IsLastMonthInYear()
	{
		return (_Months == 12);
	}
	static void SwapDates(clsDate& Date1, clsDate& Date2)
	{
		clsDate Swap;
		Swap = Date1;
		Date1 = Date2;
		Date2 = Swap;

	}
	void SwapDates( clsDate& Date2)
	{
		SwapDates(*this, Date2);
	}
	static clsDate IncreaseDateByOneDay(clsDate Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date._Months))
			{
				Date._Days = 1;
				Date._Months = 1;
				Date._Years++;
			}
			else
			{
				Date._Days = 1;
				Date._Months++;
			}


		}
		else
			Date._Days++;

		return Date;
	}
	clsDate IncreaseDateByOneDay()
	{
		return IncreaseDateByOneDay(*this);
	}
	static int DifferenceInDays(clsDate Date1, clsDate Date2, bool IncludingeEndDay = false)
	{
		int Days = 0;
		short SwapFlagValue = 1;

		if (!IsDate1BeforeDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			SwapFlagValue = -1;
		}
		while (IsDate1BeforeDate2(Date1, Date2) == 0)
		{
			Days++;
			Date1 = IncreaseDateByOneDay(Date2);
		}

		return IncludingeEndDay ? ++Days * SwapFlagValue : Days * SwapFlagValue;
	}
	int DifferenceInDays(clsDate Date2, bool IncludingeEndDay = false)
	{
		return DifferenceInDays(*this, Date2);
	}
	static clsDate IncreaseDateByXDay(clsDate Date, int Days)
	{
		for (int i = 1; i <= Days; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}
	void IncreaseDateByXDay(int Days)
	{
		*this =  IncreaseDateByXDay(*this, Days);
	}
	static clsDate IncreaseDateByOneWeek(clsDate Date)
	{
		for (int i = 1; i <= 7; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}
	void IncreaseDateByOneWeek()
	{
		*this = IncreaseDateByOneWeek(*this);
	}
	static clsDate IncreaseDateByXWeeks(clsDate Date, int Weeks)
	{
		for (int i = 1; i <= Weeks; i++)
		{
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void IncreaseDateByXWeeks(int Weeks)
	{
		*this =  IncreaseDateByXWeeks(*this , Weeks);
	}
	clsDate IncreaseDateByOneMonth(clsDate Date)
	{
		Date._Months++;
		return Date;
	}
	void IncreaseDateByOneMonth()
	{
		*this = IncreaseDateByOneMonth(*this);
	}
	clsDate IncreaseDateByXMonth(clsDate Date, int Months)
	{
		for (int i = 1; i <= Months; i++)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}
	void IncreaseDateByXMonth( int Months)
	{
		*this = IncreaseDateByXMonth(*this,  Months);
	}
	clsDate IncreaseDateByOneYear(clsDate Date)
	{
		Date._Years++;
		return Date;
	}
	void IncreaseDateByOneYear()
	{
		*this = IncreaseDateByOneYear(*this);
	}
	clsDate IncreaseDateByXYears(clsDate Date, int Years)
	{
		for (int i = 1; i <= Years; i++)
		{
			Date = IncreaseDateByOneYear(Date);
		}
		return Date;
	}
	void IncreaseDateByXYears(int Years)
	{
		*this = IncreaseDateByXYears(*this, Years);
	}
	clsDate IncreaseDateByXYears_Faster(clsDate Date, int Years)
	{
		for (int i = 1; i <= Years; i++)
		{
			Date._Years++;
		}
		return Date;
	}
	void IncreaseDateByXYears_Faster(int Years)
	{
		*this = IncreaseDateByXYears_Faster(*this, Years);
	}
	clsDate IncreaseDateByOneDecade(clsDate Date)
	{

		Date._Years += 10;

		return Date;
	}
	void IncreaseDateByOneDecade()
	{
		*this = IncreaseDateByOneDecade(*this);
	}
	clsDate IncreaseDateByXDecades(clsDate Date, int Decades)
	{
		for (int i = 1; i <= Decades; i++)
		{
			Date = IncreaseDateByOneDecade(Date);
		}
		return Date;
	}
	void IncreaseDateByXDecades(int Decades)
	{
		*this = IncreaseDateByXDecades(*this, Decades);
	}
	clsDate IncreaseDateByXDecades_Faster(clsDate Date, int Decades)
	{
		for (int i = 1; i <= Decades; i++)
		{
			Date._Years += 10;
		}
		return Date;
	}
	void IncreaseDateByXDecades_Faster(int Decades)
	{
		*this = IncreaseDateByXDecades_Faster(*this, Decades);
	}
	clsDate IncreaseDateByOneCentury(clsDate Date)
	{

		Date._Years += 100;

		return Date;
	}
	void IncreaseDateByOneCentury()
	{
		*this = IncreaseDateByOneCentury(*this);
	}
	clsDate IncreaseDateByOneMillennium(clsDate Date)
	{

		Date._Years += 1000;

		return Date;
	}
	void IncreaseDateByOneMillennium()
	{
		*this = IncreaseDateByOneMillennium(*this);
	}

};
