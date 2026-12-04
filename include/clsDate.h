
#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdio>
#include "clsString.h"

using namespace std;

class clsDate
{
private:

    short _Day = 1;
    short _Month = 1;
    short _Year = 1900;

public:

    clsDate()
    {
        time_t t = time(0);
        tm* now = localtime(&t);
        _Day = now->tm_mday;
        _Month = now->tm_mon + 1;
        _Year = now->tm_year + 1900;
    }

    clsDate(string sDate)
    {
        vector<string> vDate;
        vDate = clsString::Split(sDate, "/");

        _Day = stoi(vDate[0]);
        _Month = stoi(vDate[1]);
        _Year = stoi(vDate[2]);
    }

    clsDate(short Day, short Month, short Year)
    {
        _Day = Day;
        _Month = Month;
        _Year = Year;
    }

    clsDate(short DateOrderInYear, short Year)
    {
        clsDate Date1 = FromDayOfYear(DateOrderInYear, Year);
        _Day = Date1.Day;
        _Month = Date1.Month;
        _Year = Date1.Year;
    }

    void SetDay(short Day)
    {
        _Day = Day;
    }

    short GetDay()
    {
        return _Day;
    }

    __declspec(property(get = GetDay, put = SetDay)) short Day;

    void SetMonth(short Month)
    {
        _Month = Month;
    }

    short GetMonth()
    {
        return _Month;
    }

    __declspec(property(get = GetMonth, put = SetMonth)) short Month;

    void SetYear(short Year)
    {
        _Year = Year;
    }

    short GetYear()
    {
        return _Year;
    }

    __declspec(property(get = GetYear, put = SetYear)) short Year;

    void Print()
    {
        cout << ToString() << endl;
    }

    static clsDate GetSystemDate()
    {
        time_t t = time(0);
        tm* now = localtime(&t);

        short Day, Month, Year;

        Year = now->tm_year + 1900;
        Month = now->tm_mon + 1;
        Day = now->tm_mday;

        return clsDate(Day, Month, Year);
    }

    static bool IsValidDate(clsDate Date)
    {
        if (Date.Day < 1 || Date.Day > 31)
            return false;

        if (Date.Month < 1 || Date.Month > 12)
            return false;

        if (Date.Month == 2)
        {
            if (IsLeapYear(Date.Year))
            {
                if (Date.Day > 29)
                    return false;
            }
            else
            {
                if (Date.Day > 28)
                    return false;
            }
        }

        short DaysInMonthCount = DaysInMonth(Date.Month, Date.Year);

        if (Date.Day > DaysInMonthCount)
            return false;

        return true;
    }

    bool IsValid()
    {
        return IsValidDate(*this);
    }

    static string ToString(clsDate Date)
    {
        return to_string(Date.Day) + "/" +
            to_string(Date.Month) + "/" +
            to_string(Date.Year);
    }

    string ToString()
    {
        return ToString(*this);
    }

    static bool IsLeapYear(short Year)
    {
        return (Year % 4 == 0 && Year % 100 != 0) ||
            (Year % 400 == 0);
    }

    bool IsLeapYear()
    {
        return IsLeapYear(_Year);
    }

    static short DaysInYear(short Year)
    {
        return IsLeapYear(Year) ? 366 : 365;
    }

    short DaysInYear()
    {
        return DaysInYear(_Year);
    }

    static short HoursInYear(short Year)
    {
        return DaysInYear(Year) * 24;
    }

    short HoursInYear()
    {
        return HoursInYear(_Year);
    }

    static int MinutesInYear(short Year)
    {
        return HoursInYear(Year) * 60;
    }

    int MinutesInYear()
    {
        return MinutesInYear(_Year);
    }

    static int SecondsInYear(short Year)
    {
        return MinutesInYear(Year) * 60;
    }

    int SecondsInYear()
    {
        return SecondsInYear(_Year);
    }

    static short DaysInMonth(short Month, short Year)
    {
        if (Month < 1 || Month > 12)
            return 0;

        int days[12] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        return (Month == 2) ?
            (IsLeapYear(Year) ? 29 : 28) :
            days[Month - 1];
    }

    short DaysInMonth()
    {
        return DaysInMonth(_Month, _Year);
    }

    static short HoursInMonth(short Month, short Year)
    {
        return DaysInMonth(Month, Year) * 24;
    }

    short HoursInMonth()
    {
        return DaysInMonth(_Month, _Year) * 24;
    }

    static int MinutesInMonth(short Month, short Year)
    {
        return HoursInMonth(Month, Year) * 60;
    }

    int MinutesInMonth()
    {
        return HoursInMonth(_Month, _Year) * 60;
    }

    static int SecondsInMonth(short Month, short Year)
    {
        return MinutesInMonth(Month, Year) * 60;
    }

    int SecondsInMonth()
    {
        return MinutesInMonth(_Month, _Year) * 60;
    }

    static short DayOfWeek(short Day, short Month, short Year)
    {
        short a, y, m;

        a = (14 - Month) / 12;
        y = Year - a;
        m = Month + (12 * a) - 2;

        return (Day + y + (y / 4) - (y / 100) +
            (y / 400) + ((31 * m) / 12)) % 7;
    }

    short DayOfWeek()
    {
        return DayOfWeek(_Day, _Month, _Year);
    }

    static string ShortDayName(short DayOfWeekOrder)
    {
        string arrDayNames[] = {
            "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
        };

        return arrDayNames[DayOfWeekOrder];
    }

    static string ShortDayName(short Day, short Month, short Year)
    {
        string arrDayNames[] = {
            "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
        };

        return arrDayNames[DayOfWeek(Day, Month, Year)];
    }

    string ShortDayName()
    {
        string arrDayNames[] = {
            "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
        };

        return arrDayNames[DayOfWeek(_Day, _Month, _Year)];
    }

    static string ShortMonthName(short MonthNumber)
    {
        string Months[12] = {
            "Jan", "Feb", "Mar", "Apr", "May", "Jun",
            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
        };

        return Months[MonthNumber - 1];
    }

    string ShortMonthName()
    {
        return ShortMonthName(_Month);
    }

    static void PrintMonthCalendar(short Month, short Year)
    {
        int NumberOfDays;
        int current = DayOfWeek(1, Month, Year);

        NumberOfDays = DaysInMonth(Month, Year);

        printf("\n  _______________%s_______________\n\n",
            ShortMonthName(Month).c_str());

        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        int i;

        for (i = 0; i < current; i++)
            printf("     ");

        for (int j = 1; j <= NumberOfDays; j++)
        {
            printf("%5d", j);

            if (++i == 7)
            {
                i = 0;
                printf("\n");
            }
        }

        printf("\n  _________________________________\n");
    }

    void PrintMonthCalendar()
    {
        PrintMonthCalendar(_Month, _Year);
    }

    static void PrintYearCalendar(int Year)
    {
        printf("\n  _________________________________\n\n");
        printf("           Calendar - %d\n", Year);
        printf("  _________________________________\n");

        for (int i = 1; i <= 12; i++)
        {
            PrintMonthCalendar(i, Year);
        }

        return;
    }

    void PrintYearCalendar()
    {
        printf("\n  _________________________________\n\n");
        printf("           Calendar - %d\n", _Year);
        printf("  _________________________________\n");

        for (int i = 1; i <= 12; i++)
        {
            PrintMonthCalendar(i, _Year);
        }

        return;
    }

    static short DayOfYear(short Day, short Month, short Year)
    {
        short TotalDays = 0;

        for (int i = 1; i <= Month - 1; i++)
        {
            TotalDays += DaysInMonth(i, Year);
        }

        TotalDays += Day;

        return TotalDays;
    }

    short DayOfYear()
    {
        short TotalDays = 0;

        for (int i = 1; i <= _Month - 1; i++)
        {
            TotalDays += DaysInMonth(i, _Year);
        }

        TotalDays += _Day;

        return TotalDays;
    }

    static clsDate FromDayOfYear(short DateOrderInYear, short Year)
    {
        clsDate Date;
        short RemainingDays = DateOrderInYear;
        short MonthDays = 0;

        Date.Year = Year;
        Date.Month = 1;

        while (true)
        {
            MonthDays = DaysInMonth(Date.Month, Year);

            if (RemainingDays > MonthDays)
            {
                RemainingDays -= MonthDays;
                Date.Month++;
            }
            else
            {
                Date.Day = RemainingDays;
                break;
            }
        }

        return Date;
    }

    static bool IsBefore(clsDate Date1, clsDate Date2)
    {
        return (Date1.Year < Date2.Year) ? true :
            ((Date1.Year == Date2.Year) ?
                (Date1.Month < Date2.Month ? true :
                    (Date1.Month == Date2.Month ?
                        Date1.Day < Date2.Day : false))
                : false);
    }

    bool IsBefore(clsDate Date2)
    {
        return IsBefore(*this, Date2);
    }

    static bool IsEqual(clsDate Date1, clsDate Date2)
    {
        return (Date1.Year == Date2.Year) ?
            ((Date1.Month == Date2.Month) ?
                (Date1.Day == Date2.Day) : false)
            : false;
    }

    bool IsEqual(clsDate Date2)
    {
        return IsEqual(*this, Date2);
    }

    static bool IsLastDayOfMonth(clsDate Date)
    {
        return Date.Day == DaysInMonth(Date.Month, Date.Year);
    }

    bool IsLastDayOfMonth()
    {
        return IsLastDayOfMonth(*this);
    }

    static bool IsLastMonthOfYear(short Month)
    {
        return Month == 12;
    }

    static clsDate AddOneDay(clsDate Date)
    {
        if (IsLastDayOfMonth(Date))
        {
            if (IsLastMonthOfYear(Date.Month))
            {
                Date.Month = 1;
                Date.Day = 1;
                Date.Year++;
            }
            else
            {
                Date.Day = 1;
                Date.Month++;
            }
        }
        else
        {
            Date.Day++;
        }

        return Date;
    }

    void AddOneDay()
    {
        *this = AddOneDay(*this);
    }

    static void Swap(clsDate& Date1, clsDate& Date2)
    {
        clsDate TempDate;
        TempDate = Date1;
        Date1 = Date2;
        Date2 = TempDate;
    }

    static int DaysBetween(clsDate Date1, clsDate Date2,
        bool IncludeEndDay = false)
    {
        int Days = 0;
        short SawpFlagValue = 1;

        if (!IsBefore(Date1, Date2))
        {
            Swap(Date1, Date2);
            SawpFlagValue = -1;
        }

        while (IsBefore(Date1, Date2))
        {
            Days++;
            Date1 = AddOneDay(Date1);
        }

        return IncludeEndDay ?
            ++Days * SawpFlagValue :
            Days * SawpFlagValue;
    }

    int DaysBetween(clsDate Date2, bool IncludeEndDay = false)
    {
        return DaysBetween(*this, Date2, IncludeEndDay);
    }

    static short AgeInDays(clsDate DateOfBirth)
    {
        return DaysBetween(DateOfBirth, clsDate::GetSystemDate(), true);
    }

    static clsDate AddWeeks(clsDate& Date)
    {
        for (int i = 1; i <= 7; i++)
        {
            Date = AddOneDay(Date);
        }

        return Date;
    }

    void AddWeeks()
    {
        AddWeeks(*this);
    }

    static clsDate AddWeeks(short Weeks, clsDate& Date)
    {
        for (short i = 1; i <= Weeks; i++)
        {
            Date = AddWeeks(Date);
        }

        return Date;
    }

    void AddWeeks(short Weeks)
    {
        AddWeeks(Weeks, *this);
    }

    static clsDate AddMonths(clsDate& Date)
    {
        if (Date.Month == 12)
        {
            Date.Month = 1;
            Date.Year++;
        }
        else
        {
            Date.Month++;
        }

        short NumberOfDaysInCurrentMonth =
            DaysInMonth(Date.Month, Date.Year);

        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }

        return Date;
    }

    void AddMonths()
    {
        AddMonths(*this);
    }

    static clsDate AddDays(short Days, clsDate& Date)
    {
        for (short i = 1; i <= Days; i++)
        {
            Date = AddOneDay(Date);
        }

        return Date;
    }

    void AddDays(short Days)
    {
        AddDays(Days, *this);
    }

    static clsDate AddMonths(short Months, clsDate& Date)
    {
        for (short i = 1; i <= Months; i++)
        {
            Date = AddMonths(Date);
        }

        return Date;
    }

    void AddMonths(short Months)
    {
        AddMonths(Months, *this);
    }

    static clsDate AddYears(clsDate& Date)
    {
        Date.Year++;
        return Date;
    }

    void AddYears()
    {
        AddYears(*this);
    }

    static clsDate AddYears(short Years, clsDate& Date)
    {
        Date.Year += Years;
        return Date;
    }

    void AddYears(short Years)
    {
        AddYears(Years, *this);
    }

    static clsDate AddDecades(clsDate& Date)
    {
        Date.Year += 10;
        return Date;
    }

    void AddDecades()
    {
        AddDecades(*this);
    }

    static clsDate AddDecades(short Decade, clsDate& Date)
    {
        Date.Year += Decade * 10;
        return Date;
    }

    void AddDecades(short Decade)
    {
        AddDecades(Decade, *this);
    }

    static clsDate AddCenturies(clsDate& Date)
    {
        Date.Year += 100;
        return Date;
    }

    void AddCenturies()
    {
        AddCenturies(*this);
    }

    static clsDate AddMillennia(clsDate& Date)
    {
        Date.Year += 1000;
        return Date;
    }

    clsDate AddMillennia()
    {
        return AddMillennia(*this);
    }

    static clsDate SubtractDays(clsDate Date)
    {
        if (Date.Day == 1)
        {
            if (Date.Month == 1)
            {
                Date.Month = 12;
                Date.Day = 31;
                Date.Year--;
            }
            else
            {
                Date.Month--;
                Date.Day = DaysInMonth(Date.Month, Date.Year);
            }
        }
        else
        {
            Date.Day--;
        }

        return Date;
    }

    void SubtractDays()
    {
        *this = SubtractDays(*this);
    }

    static clsDate SubtractWeeks(clsDate& Date)
    {
        for (int i = 1; i <= 7; i++)
        {
            Date = SubtractDays(Date);
        }

        return Date;
    }

    void SubtractWeeks()
    {
        SubtractWeeks(*this);
    }

    static clsDate SubtractWeeks(short Weeks, clsDate& Date)
    {
        for (short i = 1; i <= Weeks; i++)
        {
            Date = SubtractWeeks(Date);
        }

        return Date;
    }

    void SubtractWeeks(short Weeks)
    {
        SubtractWeeks(Weeks, *this);
    }

    static clsDate SubtractMonths(clsDate& Date)
    {
        if (Date.Month == 1)
        {
            Date.Month = 12;
            Date.Year--;
        }
        else
        {
            Date.Month--;
        }

        short NumberOfDaysInCurrentMonth =
            DaysInMonth(Date.Month, Date.Year);

        if (Date.Day > NumberOfDaysInCurrentMonth)
        {
            Date.Day = NumberOfDaysInCurrentMonth;
        }

        return Date;
    }

    void SubtractMonths()
    {
        SubtractMonths(*this);
    }

    static clsDate SubtractDays(short Days, clsDate& Date)
    {
        for (short i = 1; i <= Days; i++)
        {
            Date = SubtractDays(Date);
        }

        return Date;
    }

    void SubtractDays(short Days)
    {
        SubtractDays(Days, *this);
    }

    static clsDate SubtractMonths(short Months, clsDate& Date)
    {
        for (short i = 1; i <= Months; i++)
        {
            Date = SubtractMonths(Date);
        }

        return Date;
    }

    void SubtractMonths(short Months)
    {
        SubtractMonths(Months, *this);
    }

    static clsDate SubtractYears(clsDate& Date)
    {
        Date.Year--;
        return Date;
    }

    void SubtractYears()
    {
        SubtractYears(*this);
    }

    static clsDate SubtractYears(short Years, clsDate& Date)
    {
        Date.Year -= Years;
        return Date;
    }

    void SubtractYears(short Years)
    {
        SubtractYears(Years, *this);
    }

    static clsDate SubtractDecades(clsDate& Date)
    {
        Date.Year -= 10;
        return Date;
    }

    void SubtractDecades()
    {
        SubtractDecades(*this);
    }

    static clsDate SubtractDecades(short Decades, clsDate& Date)
    {
        Date.Year -= Decades * 10;
        return Date;
    }

    void SubtractDecades(short Decades)
    {
        SubtractDecades(Decades, *this);
    }

    static clsDate SubtractCenturies(clsDate& Date)
    {
        Date.Year -= 100;
        return Date;
    }

    void SubtractCenturies()
    {
        SubtractCenturies(*this);
    }

    static clsDate SubtractMillennia(clsDate& Date)
    {
        Date.Year -= 1000;
        return Date;
    }

    void SubtractMillennia()
    {
        SubtractMillennia(*this);
    }

    static short IsEndOfWeek(clsDate Date)
    {
        return DayOfWeek(Date.Day, Date.Month, Date.Year) == 6;
    }

    short IsEndOfWeek()
    {
        return IsEndOfWeek(*this);
    }

    static bool IsWeekend(clsDate Date)
    {
        short DayIndex = DayOfWeek(Date.Day, Date.Month, Date.Year);
        return (DayIndex == 5 || DayIndex == 6);
    }

    bool IsWeekend()
    {
        return IsWeekend(*this);
    }

    static bool IsBusinessDay(clsDate Date)
    {
        return !IsWeekend(Date);
    }

    bool IsBusinessDay()
    {
        return IsBusinessDay(*this);
    }

    static short DaysRemainingInWeek(clsDate Date)
    {
        return 6 - DayOfWeek(Date.Day, Date.Month, Date.Year);
    }

    short DaysRemainingInWeek()
    {
        return DaysRemainingInWeek(*this);
    }

    static short DaysRemainingInMonth(clsDate Date1)
    {
        clsDate EndOfMontDate;
        EndOfMontDate.Day = DaysInMonth(Date1.Month, Date1.Year);
        EndOfMontDate.Month = Date1.Month;
        EndOfMontDate.Year = Date1.Year;

        return DaysBetween(Date1, EndOfMontDate, true);
    }

    short DaysRemainingInMonth()
    {
        return DaysRemainingInMonth(*this);
    }

    static short DaysRemainingInYear(clsDate Date1)
    {
        clsDate EndOfYearDate;
        EndOfYearDate.Day = 31;
        EndOfYearDate.Month = 12;
        EndOfYearDate.Year = Date1.Year;

        return DaysBetween(Date1, EndOfYearDate, true);
    }

    short DaysRemainingInYear()
    {
        return DaysRemainingInYear(*this);
    }

    static short CountBusinessDays(clsDate DateFrom, clsDate DateTo)
    {
        short Days = 0;

        while (IsBefore(DateFrom, DateTo))
        {
            if (IsBusinessDay(DateFrom))
                Days++;

            DateFrom = AddOneDay(DateFrom);
        }

        return Days;
    }

    static short CountVacationDays(clsDate DateFrom, clsDate DateTo)
    {
        return CountBusinessDays(DateFrom, DateTo);
    }

    static clsDate GetVacationReturnDate(clsDate DateFrom, short VacationDays)
    {
        short WeekEndCounter = 0;

        for (short i = 1; i <= VacationDays; i++)
        {
            if (IsWeekend(DateFrom))
                WeekEndCounter++;

            DateFrom = AddOneDay(DateFrom);
        }

        for (short i = 1; i <= WeekEndCounter; i++)
            DateFrom = AddOneDay(DateFrom);

        return DateFrom;
    }

    static bool IsAfter(clsDate Date1, clsDate Date2)
    {
        return (!IsBefore(Date1, Date2) && !IsEqual(Date1, Date2));
    }

    bool IsAfter(clsDate Date2)
    {
        return IsAfter(*this, Date2);
    }

    enum enDateCompare
    {
        Before = -1,
        Equal = 0,
        After = 1
    };

    static enDateCompare CompareTo(clsDate Date1, clsDate Date2)
    {
        if (IsBefore(Date1, Date2))
            return enDateCompare::Before;

        if (IsEqual(Date1, Date2))
            return enDateCompare::Equal;

        return enDateCompare::After;
    }

    enDateCompare CompareTo(clsDate Date2)
    {
        return CompareTo(*this, Date2);
    }

    static clsDate FromString(string stDate)
    {
        clsDate Date;
        vector<string> vDate = clsString::Split(stDate, "/");

        if (vDate.size() >= 3)
        {
            Date.Day = static_cast<short>(stoi(vDate[0]));
            Date.Month = static_cast<short>(stoi(vDate[1]));
            Date.Year = static_cast<short>(stoi(vDate[2]));
        }

        return Date;
    }

    static string Format(clsDate Date, string stDate = "dd/mm/yyyy")
    {
        string Format = stDate;

        Format = clsString::ReplaceWord(Format, "dd", to_string(Date.Day));
        Format = clsString::ReplaceWord(Format, "mm", to_string(Date.Month));
        Format = clsString::ReplaceWord(Format, "yyyy", to_string(Date.Year));

        return Format;
    }

    string Format(string stDate = "dd/mm/yyyy")
    {
        return Format(*this, stDate);
    }

    static string NumberToWords(long long Number)
    {
        if (Number == 0)
            return "";

        if (Number >= 1 && Number <= 19)
        {
            string arr[] = {
                "", "One", "Two", "Three", "Four", "Five", "Six",
                "Seven", "Eight", "Nine", "Ten", "Eleven", "Twelve",
                "Thirteen", "Fourteen", "Fifteen", "Sixteen",
                "Seventeen", "Eighteen", "Nineteen"
            };

            return arr[Number];
        }

        if (Number >= 20 && Number <= 99)
        {
            string arr[] = {
                "", "", "Twenty", "Thirty", "Forty", "Fifty",
                "Sixty", "Seventy", "Eighty", "Ninety"
            };

            string rest = NumberToWords(Number % 10);

            return arr[Number / 10] +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 100 && Number <= 199)
        {
            string rest = NumberToWords(Number % 100);

            return "One Hundred" +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 200 && Number <= 999)
        {
            string rest = NumberToWords(Number % 100);

            return NumberToWords(Number / 100) + " Hundreds" +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 1000 && Number <= 1999)
        {
            string rest = NumberToWords(Number % 1000);

            return "One Thousand" +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 2000 && Number <= 999999)
        {
            string rest = NumberToWords(Number % 1000);

            return NumberToWords(Number / 1000) + " Thousands" +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 1000000 && Number <= 1999999)
        {
            string rest = NumberToWords(Number % 1000000);

            return "One Million" +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 2000000 && Number <= 999999999)
        {
            string rest = NumberToWords(Number % 1000000);

            return NumberToWords(Number / 1000000) + " Millions" +
                (rest.empty() ? "" : " " + rest);
        }

        if (Number >= 1000000000 && Number <= 1999999999)
        {
            string rest = NumberToWords(Number % 1000000000);

            return "One Billion" +
                (rest.empty() ? "" : " " + rest);
        }

        string rest = NumberToWords(Number % 1000000000);

        return NumberToWords(Number / 1000000000) + " Billions" +
            (rest.empty() ? "" : " " + rest);
    }
};
