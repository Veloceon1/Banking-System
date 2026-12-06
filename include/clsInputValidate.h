#pragma once
#include <iostream>
#include <string>
#include "clsString.h"
#include "clsDate.h"
#include "clsPeriod.h"
class clsInputValidate
{

public:

	static bool IsNumberBetween(int Number, int From, int To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;

	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{

		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			)
		{
			return true;
		}


		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			)
		{
			return true;
		}

		return false;
	}


	static short ReadShortNumber(string ErrorMessage = "\t\t\t  [ ERROR ]   Invalid number. Enter it again : ")
	{
		short Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntNumber(string ErrorMessage = "\t\t\t  [ ERROR ]   Invalid number. Enter it again : ")
	{
		int Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "\t\t\t  [ ERROR ]   Number out of range. Enter it again : ")
	{
		int Number = ReadShortNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadShortNumber();
		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "\t\t\t  [ ERROR ]   Number out of range. Enter it again : ")
	{
		int Number = ReadIntNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static double ReadFloatNumber(string ErrorMessage = "\t\t\t  [ ERROR ]   Invalid number. Enter it again : ")
	{
		float Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadFloatNumberBetween(double From, double To, string ErrorMessage = "\t\t\t  [ ERROR ]   Number out of range. Enter it again : ")
	{
		float Number = ReadFloatNumber();

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "\t\t\t  [ ERROR ]   Invalid number. Enter it again : ")
	{
		double Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "\t\t\t  [ ERROR ]   Number out of range. Enter it again : ")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static bool IsValideDate(clsDate Date)
	{
		return	clsDate::IsValidDate(Date);
	}

	static string ReadString()
	{
		string  S1 = "";

		getline(cin >> ws, S1);
		return S1;
	}


	static clsDate ReadFullDate()
	{
		short Day = ReadIntNumber();
		short Month = ReadIntNumber();
		short Year = ReadIntNumber();

		return clsDate(Day, Month, Year);
	}

	static  clsPeriod ReadPeriod()
	{
		cout << "\n\t\t\t  Enter the start date (day, month, year) :\n";
		clsDate StartDate = ReadFullDate();

		cout << "\n\t\t\t  Enter the end date (day, month, year) :\n";
		clsDate EndDate = ReadFullDate();

		return clsPeriod(StartDate, EndDate);
	}

	static vector<string> ReadStringVector()
	{
		string S1;
		vector<string> vStr;

		cout << "\t\t\t  How many strings do you want to add : ";
		int Answer = ReadIntNumber();
		while (Answer < 0)
		{
			cout << "\t\t\t  How many strings do you want to add : ";
			Answer = ReadIntNumber();
		}

		cout << "\n\t\t\t  Enter your strings, one per line :\n\n";

		for (int i = 0; i < Answer; i++)
		{
			getline(cin >> ws, S1);
			vStr.push_back(S1);
		}

		return vStr;
	}


};
