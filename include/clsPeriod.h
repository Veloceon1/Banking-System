#pragma once
#include "clsDate.h"

class clsPeriod
{
public:

    clsDate StartDate;
    clsDate EndDate;

    clsPeriod(clsDate StartDate, clsDate EndDate)
    {
        this->StartDate = StartDate;
        this->EndDate = EndDate;
    }

    static bool IsOverlapPeriods(clsPeriod Period1, clsPeriod Period2)
    {
        if (
            clsDate::CompareDates(Period2.EndDate, Period1.StartDate) == clsDate::enDateCompare::Before
            ||
            clsDate::CompareDates(Period2.StartDate, Period1.EndDate) == clsDate::enDateCompare::After
            )
            return false;
        else
            return true;
    }

    bool IsOverLapWith(clsPeriod Period2)
    {
        return IsOverlapPeriods(*this, Period2);
    }

    static int PeriodLengthInDays(clsPeriod Period, bool IncludeEndDay = false)
    {
        return clsDate::GetDifferenceInDays(Period.StartDate,Period.EndDate,IncludeEndDay
        );
    }

    static bool IsDateInPeriod(clsPeriod Period, clsDate Date)
    {
        return !(
            clsDate::CompareDates(Date, Period.StartDate) == clsDate::enDateCompare::Before ||
            clsDate::CompareDates(Date, Period.EndDate) == clsDate::enDateCompare::After
            );
    }

    static short CounterOverlapPeriods(clsPeriod Period1, clsPeriod Period2)
    {
        int Period1Length = PeriodLengthInDays(Period1, true);
        int Period2Length = PeriodLengthInDays(Period2, true);

        short Counter = 0;

        if (!IsOverlapPeriods(Period1, Period2))
            return 0;

        if (Period1Length < Period2Length)
        {
            while (clsDate::CompareDates(Period1.StartDate, Period1.EndDate)
                != clsDate::enDateCompare::After)
            {
                if (IsDateInPeriod(Period2, Period1.StartDate))
                    Counter++;

                Period1.StartDate = clsDate::AddOneDay(Period1.StartDate);
            }
        }
        else
        {
            while (clsDate::CompareDates(Period2.StartDate, Period2.EndDate)
                != clsDate::enDateCompare::After)
            {
                if (IsDateInPeriod(Period1, Period2.StartDate))
                    Counter++;

                Period2.StartDate = clsDate::AddOneDay(Period2.StartDate);
            }
        }

        return Counter;
    }

    void Print()
    {
        cout << "\t\t\t  Period Start : ";
        StartDate.Print();

        cout << "\t\t\t  Period End   : ";
        EndDate.Print();
    }
};
