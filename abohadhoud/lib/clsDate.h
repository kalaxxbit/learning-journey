#pragma once

#include <cstdio>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum enDateCompare { Before = -1, Equal = 0, After = 1 };

class clsDate {
  short _Day = 0;
  short _Month = 0;
  short _Year = 0;

public:
  // Forward declare the period struct (defined after the class)
  struct stPeriod;

  // ==========================================
  // Constructors
  // ==========================================

  clsDate() {
    time_t t = time(0);
    tm *now = localtime(&t);
    this->_Year = now->tm_year + 1900;
    this->_Month = now->tm_mon + 1;
    this->_Day = now->tm_mday;
  }

  clsDate(short Day, short Month, short Year) {
    this->_Day = Day;
    this->_Month = Month;
    this->_Year = Year;
  }

  // Day order in year constructor
  clsDate(int DayOrderInYear, short Year) {
    *this = GetDateFromDayOrderInYear(DayOrderInYear, Year);
  }

  // String constructor
  clsDate(string Date) { *this = StringToDate(Date); }

  // ==========================================
  // Getters / Setters
  // ==========================================

  short GetDay() const { return _Day; }
  short GetMonth() const { return _Month; }
  short GetYear() const { return _Year; }
  void SetDay(short Day) { _Day = Day; }
  void SetMonth(short Month) { _Month = Month; }
  void SetYear(short Year) { _Year = Year; }

  void Print() const {
    cout << to_string(this->_Day) + "/" + to_string(this->_Month) + "/" +
                to_string(this->_Year)
         << endl;
  }

  // ==========================================
  // String Helpers
  // ==========================================

  static vector<string> SplitString(string S1, string Delim) {
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != std::string::npos) {
      sWord = S1.substr(0, pos);
      if (sWord != "") {
        vString.push_back(sWord);
      }
      S1.erase(0, pos + Delim.length());
    }

    if (S1 != "") {
      vString.push_back(S1);
    }

    return vString;
  }

  static string ReplaceWordInString(string S1, string StringToReplace,
                                    string sRepalceTo) {
    short pos = S1.find(StringToReplace);
    while (pos != std::string::npos) {
      S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
      pos = S1.find(StringToReplace);
    }
    return S1;
  }

  static clsDate StringToDate(string DateString) {
    clsDate Date;
    vector<string> vDate = SplitString(DateString, "/");
    Date._Day = stoi(vDate[0]);
    Date._Month = stoi(vDate[1]);
    Date._Year = stoi(vDate[2]);
    return Date;
  }

  string ToString() const {
    return to_string(this->_Day) + "/" + to_string(this->_Month) + "/" +
           to_string(this->_Year);
  }

  string Format(string DateFormat = "dd/mm/yyyy") const {
    string FormattedDateString = DateFormat;
    FormattedDateString =
        ReplaceWordInString(FormattedDateString, "dd", to_string(this->_Day));
    FormattedDateString =
        ReplaceWordInString(FormattedDateString, "mm", to_string(this->_Month));
    FormattedDateString = ReplaceWordInString(FormattedDateString, "yyyy",
                                              to_string(this->_Year));
    return FormattedDateString;
  }

  // ==========================================
  // Static Calendar Utilities
  // ==========================================

  static bool IsLeapYear(short year) {
    return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
  }

  static short GetTotalDaysInYear(short year) {
    return IsLeapYear(year) ? 366 : 365;
  }

  static int GetTotalHoursInYear(short year) {
    return GetTotalDaysInYear(year) * 24;
  }

  static long GetTotalMinutesInYear(short year) {
    return GetTotalHoursInYear(year) * 60;
  }

  static long long GetTotalSecondsInYear(short year) {
    return GetTotalMinutesInYear(year) * 60;
  }

  static short GetTotalDaysInMonth(short year, short month) {
    short DaysInMonths[13] = {0,  31, 28, 31, 30, 31, 30,
                              31, 31, 30, 31, 30, 31};
    return (month == 2 && IsLeapYear(year)) ? 29 : DaysInMonths[month];
  }

  static int GetTotalHoursInMonth(short year, short month) {
    return GetTotalDaysInMonth(year, month) * 24;
  }

  static int GetTotalMinutesInMonth(short year, short month) {
    return GetTotalHoursInMonth(year, month) * 60;
  }

  static int GetTotalSecondsInMonth(short year, short month) {
    return GetTotalMinutesInMonth(year, month) * 60;
  }

  static short GetDayOfWeekOrder(short year, short month, short day = 1) {
    short a = (14 - month) / 12;
    short y = year - a;
    short m = month + (12 * a) - 2;
    return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
  }

  short GetDayOfWeekOrder() const {
    return GetDayOfWeekOrder(this->_Year, this->_Month, this->_Day);
  }

  static string GetWeekDayName(short DayOfWeekOrder) {
    string arrWeekDaysName[7] = {"Sun", "Mon", "Tue", "Wed",
                                 "Thu", "Fri", "Sat"};
    return arrWeekDaysName[DayOfWeekOrder];
  }

  static string GetMonthShortName(short Month) {
    string Months[13] = {"",    "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                         "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    return Months[Month];
  }

  static void PrintMonthCalendar(short Month, short Year) {
    int NumberOfDays = GetTotalDaysInMonth(Year, Month);
    int current = GetDayOfWeekOrder(Year, Month, 1);

    printf("\n  _______________%s_______________\n\n",
           GetMonthShortName(Month).c_str());
    printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

    int i;
    for (i = 0; i < current; i++)
      printf("     ");

    for (int j = 1; j <= NumberOfDays; j++) {
      printf("%5d", j);
      if (++i == 7) {
        i = 0;
        printf("\n");
      }
    }

    printf("\n  _________________________________\n");
  }

  static void PrintYearCalendar(int Year) {
    printf("\n  ---------------------------------\n");
    printf("           Calendar - %d           \n", Year);
    printf("  ---------------------------------\n");

    for (int i = 1; i <= 12; i++) {
      PrintMonthCalendar(i, Year);
    }
  }

  // ==========================================
  // Day Order & Conversions
  // ==========================================

  static short GetNumberOfDaysFromTheBeginingOfTheYear(short year, short month,
                                                       short day) {
    short TotalDays = 0;
    for (short i = 1; i < month; i++) {
      TotalDays += GetTotalDaysInMonth(year, i);
    }
    return TotalDays + day;
  }

  short GetNumberOfDaysFromTheBeginingOfTheYear() const {
    return GetNumberOfDaysFromTheBeginingOfTheYear(this->_Year, this->_Month,
                                                   this->_Day);
  }

  static clsDate GetDateFromDayOrderInYear(short DayOrderInYear, short year) {
    short DaysInCurrentMonth = 0;

    for (short Month = 1; Month <= 12; Month++) {
      DaysInCurrentMonth = GetTotalDaysInMonth(year, Month);

      if (DayOrderInYear <= DaysInCurrentMonth) {
        return clsDate(DayOrderInYear, Month, year);
      }

      DayOrderInYear -= DaysInCurrentMonth;
    }

    return clsDate((short)0, (short)0, year);
  }

  // ==========================================
  // Validation
  // ==========================================

  static bool IsValidDate(clsDate Date) {
    if (Date._Month < 1 || Date._Month > 12)
      return false;

    short DaysInMonth = GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day < 1 || Date._Day > DaysInMonth)
      return false;

    return true;
  }

  bool IsValid() const { return IsValidDate(*this); }

  bool IsLastDayInMonth() const {
    return (this->_Day == GetTotalDaysInMonth(this->_Year, this->_Month));
  }

  static bool IsLastMonthInYear(short Month) { return (Month == 12); }
  bool IsLastMonthInYear() const { return IsLastMonthInYear(this->_Month); }

  // ==========================================
  // Date Comparison (this is Date1)
  // ==========================================

  static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2) {
    return (Date1._Year < Date2._Year) ? true
           : (Date1._Year == Date2._Year)
               ? ((Date1._Month < Date2._Month)    ? true
                  : (Date1._Month == Date2._Month) ? (Date1._Day < Date2._Day)
                                                   : false)
               : false;
  }

  bool IsBefore(clsDate Date2) const {
    return IsDate1BeforeDate2(*this, Date2);
  }

  static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2) {
    return ((Date1._Year == Date2._Year) && (Date1._Month == Date2._Month) &&
            (Date1._Day == Date2._Day));
  }

  bool IsEqual(clsDate Date2) const { return IsDate1EqualDate2(*this, Date2); }

  static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2) {
    return (!IsDate1BeforeDate2(Date1, Date2) &&
            !IsDate1EqualDate2(Date1, Date2));
  }

  bool IsAfter(clsDate Date2) const { return IsDate1AfterDate2(*this, Date2); }

  static enDateCompare CompareDates(clsDate Date1, clsDate Date2) {
    if (IsDate1BeforeDate2(Date1, Date2))
      return enDateCompare::Before;
    if (IsDate1EqualDate2(Date1, Date2))
      return enDateCompare::Equal;
    return enDateCompare::After;
  }

  enDateCompare CompareWith(clsDate Date2) const {
    return CompareDates(*this, Date2);
  }

  // ==========================================
  // Increment Operations
  // ==========================================

  clsDate IncreaseDateByOneDay() const {
    clsDate Date = *this;
    if (Date.IsLastDayInMonth()) {
      Date._Day = 1;
      if (IsLastMonthInYear(Date._Month)) {
        Date._Month = 1;
        Date._Year++;
      } else {
        Date._Month++;
      }
    } else {
      Date._Day++;
    }
    return Date;
  }

  clsDate IncreaseDateByXDays(short DaysToAdd) const {
    clsDate Date = *this;
    for (short i = 1; i <= DaysToAdd; i++) {
      Date = Date.IncreaseDateByOneDay();
    }
    return Date;
  }

  clsDate IncreaseDateByOneWeek() const { return IncreaseDateByXDays(7); }

  clsDate IncreaseDateByXWeeks(short WeeksToAdd) const {
    clsDate Date = *this;
    for (short i = 1; i <= WeeksToAdd; i++) {
      Date = Date.IncreaseDateByOneWeek();
    }
    return Date;
  }

  clsDate IncreaseDateByOneMonth() const {
    clsDate Date = *this;
    if (Date._Month == 12) {
      Date._Month = 1;
      Date._Year++;
    } else {
      Date._Month++;
    }

    short NumberOfDaysInCurrentMonth =
        GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day > NumberOfDaysInCurrentMonth) {
      Date._Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
  }

  clsDate IncreaseDateByXMonths(short MonthsToAdd) const {
    clsDate Date = *this;
    for (short i = 1; i <= MonthsToAdd; i++) {
      Date = Date.IncreaseDateByOneMonth();
    }
    return Date;
  }

  clsDate IncreaseDateByOneYear() const {
    clsDate Date = *this;
    Date._Year++;
    short NumberOfDaysInCurrentMonth =
        GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day > NumberOfDaysInCurrentMonth) {
      Date._Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
  }

  clsDate IncreaseDateByXYears(short YearsToAdd) const {
    clsDate Date = *this;
    for (short i = 1; i <= YearsToAdd; i++) {
      Date = Date.IncreaseDateByOneYear();
    }
    return Date;
  }

  clsDate IncreaseDateByXYearsFaster(short YearsToAdd) const {
    clsDate Date = *this;
    Date._Year += YearsToAdd;
    short NumberOfDaysInCurrentMonth =
        GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day > NumberOfDaysInCurrentMonth) {
      Date._Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
  }

  clsDate IncreaseDateByOneDecade() const {
    return IncreaseDateByXYearsFaster(10);
  }

  clsDate IncreaseDateByXDecades(short DecadesToAdd) const {
    clsDate Date = *this;
    for (short i = 1; i <= DecadesToAdd; i++) {
      Date = Date.IncreaseDateByOneDecade();
    }
    return Date;
  }

  clsDate IncreaseDateByXDecadesFaster(short DecadesToAdd) const {
    return IncreaseDateByXYearsFaster(DecadesToAdd * 10);
  }

  clsDate IncreaseDateByOneCentury() const {
    return IncreaseDateByXDecadesFaster(10);
  }

  clsDate IncreaseDateByXCenturiesFaster(short CenturiesToAdd) const {
    return IncreaseDateByXYearsFaster(CenturiesToAdd * 100);
  }

  clsDate IncreaseDateByOneMillennium() const {
    return IncreaseDateByXCenturiesFaster(10);
  }

  // ==========================================
  // Decrement Operations
  // ==========================================

  clsDate DecreaseDateByOneDay() const {
    clsDate Date = *this;
    if (Date._Day == 1) {
      if (Date._Month == 1) {
        Date._Month = 12;
        Date._Year--;
      } else {
        Date._Month--;
      }
      Date._Day = GetTotalDaysInMonth(Date._Year, Date._Month);
    } else {
      Date._Day--;
    }
    return Date;
  }

  clsDate DecreaseDateByXDays(short DaysToRemove) const {
    clsDate Date = *this;
    for (short i = 1; i <= DaysToRemove; i++) {
      Date = Date.DecreaseDateByOneDay();
    }
    return Date;
  }

  clsDate DecreaseDateByOneWeek() const { return DecreaseDateByXDays(7); }

  clsDate DecreaseDateByXWeeks(short WeeksToRemove) const {
    clsDate Date = *this;
    for (short i = 1; i <= WeeksToRemove; i++) {
      Date = Date.DecreaseDateByOneWeek();
    }
    return Date;
  }

  clsDate DecreaseDateByOneMonth() const {
    clsDate Date = *this;
    if (Date._Month == 1) {
      Date._Month = 12;
      Date._Year--;
    } else {
      Date._Month--;
    }

    short NumberOfDaysInCurrentMonth =
        GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day > NumberOfDaysInCurrentMonth) {
      Date._Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
  }

  clsDate DecreaseDateByXMonths(short MonthsToRemove) const {
    clsDate Date = *this;
    for (short i = 1; i <= MonthsToRemove; i++) {
      Date = Date.DecreaseDateByOneMonth();
    }
    return Date;
  }

  clsDate DecreaseDateByOneYear() const {
    clsDate Date = *this;
    Date._Year--;
    short NumberOfDaysInCurrentMonth =
        GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day > NumberOfDaysInCurrentMonth) {
      Date._Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
  }

  clsDate DecreaseDateByXYears(short YearsToRemove) const {
    clsDate Date = *this;
    for (short i = 1; i <= YearsToRemove; i++) {
      Date = Date.DecreaseDateByOneYear();
    }
    return Date;
  }

  clsDate DecreaseDateByXYearsFaster(short YearsToRemove) const {
    clsDate Date = *this;
    Date._Year -= YearsToRemove;
    short NumberOfDaysInCurrentMonth =
        GetTotalDaysInMonth(Date._Year, Date._Month);
    if (Date._Day > NumberOfDaysInCurrentMonth) {
      Date._Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
  }

  clsDate DecreaseDateByOneDecade() const {
    return DecreaseDateByXYearsFaster(10);
  }

  clsDate DecreaseDateByXDecades(short DecadesToRemove) const {
    clsDate Date = *this;
    for (short i = 1; i <= DecadesToRemove; i++) {
      Date = Date.DecreaseDateByOneDecade();
    }
    return Date;
  }

  clsDate DecreaseDateByXDecadesFaster(short DecadesToRemove) const {
    return DecreaseDateByXYearsFaster(DecadesToRemove * 10);
  }

  clsDate DecreaseDateByOneCentury() const {
    return DecreaseDateByXDecadesFaster(10);
  }

  clsDate DecreaseDateByXCenturiesFaster(short CenturiesToRemove) const {
    return DecreaseDateByXYearsFaster(CenturiesToRemove * 100);
  }

  clsDate DecreaseDateByOneMillennium() const {
    return DecreaseDateByXCenturiesFaster(10);
  }

  // ==========================================
  // Workdays & Vacation Operations
  // ==========================================

  bool IsEndOfWeek() const { return GetDayOfWeekOrder() == 6; }

  bool IsWeekEnd() const {
    short DayOfWeekOrder = GetDayOfWeekOrder();
    return (DayOfWeekOrder == 5 || DayOfWeekOrder == 6);
  }

  bool IsBusinessDay() const { return !IsWeekEnd(); }

  short GetDaysUntilEndOfWeek() const { return 6 - GetDayOfWeekOrder(); }

  static void SwapTwoDates(clsDate &Date1, clsDate &Date2) {
    clsDate Temp = Date1;
    Date1 = Date2;
    Date2 = Temp;
  }

  // this is Date1
  int GetDiffInDaysBetWeenTwoDates(clsDate Date2,
                                   bool IncludeEndDay = false) const {
    clsDate Date1 = *this;
    short SwapFlagValue = 1;

    if (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2)) {
      SwapTwoDates(Date1, Date2);
      SwapFlagValue = -1;
    }

    int DaysDiff = 0;
    while (IsDate1BeforeDate2(Date1, Date2)) {
      DaysDiff++;
      Date1 = Date1.IncreaseDateByOneDay();
    }

    return IncludeEndDay ? (DaysDiff + 1) * SwapFlagValue
                         : DaysDiff * SwapFlagValue;
  }

  short GetDaysUntilEndOfMonth() const {
    clsDate EndOfMonthDate = *this;
    EndOfMonthDate._Day = GetTotalDaysInMonth(this->_Year, this->_Month);
    return GetDiffInDaysBetWeenTwoDates(EndOfMonthDate, true);
  }

  short GetDaysUntilEndOfYear() const {
    clsDate EndOfYearDate(31, 12, this->_Year);
    return GetDiffInDaysBetWeenTwoDates(EndOfYearDate, true);
  }

  // this is VacationStart
  short GetVacationDays(clsDate VacationEnd) const {
    short Counter = 0;
    clsDate VacationStart = *this;
    while (IsDate1BeforeDate2(VacationStart, VacationEnd)) {
      if (VacationStart.IsBusinessDay()) {
        Counter++;
      }
      VacationStart = VacationStart.IncreaseDateByOneDay();
    }
    return Counter;
  }

  // this is VacationStart
  clsDate CalculateVacationReturnDate(short VacationDays) const {
    short WeekEndCounter = 0;
    clsDate VacationStart = *this;

    while (VacationStart.IsWeekEnd()) {
      VacationStart = VacationStart.IncreaseDateByOneDay();
    }

    for (short i = 1; i <= VacationDays + WeekEndCounter; i++) {
      if (VacationStart.IsWeekEnd())
        WeekEndCounter++;
      VacationStart = VacationStart.IncreaseDateByOneDay();
    }

    while (VacationStart.IsWeekEnd()) {
      VacationStart = VacationStart.IncreaseDateByOneDay();
    }

    return VacationStart;
  }

  // ==========================================
  // Period Operations (defined after stPeriod)
  // ==========================================

  static bool IsOverlapPeriods(const stPeriod &Period1,
                               const stPeriod &Period2);
  static int GetPeriodLengthInDays(const stPeriod &Period,
                                   bool IncludeEndDate = false);
  bool IsInPeriod(const stPeriod &Period) const;
  static int CountOverlapDays(const stPeriod &Period1, const stPeriod &Period2);

  // ==========================================
  // Number To Text
  // ==========================================

  static string ConvertNumToText(long long Num) {
    if (Num == 0)
      return "";

    static const string NumbersFrom1To19[] = {
        "",        "One",     "Two",       "Three",    "Four",
        "Five",    "Six",     "Seven",     "Eight",    "Nine",
        "Ten",     "Eleven",  "Twelve",    "Thirteen", "Fourteen",
        "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};

    static const string Tens[] = {"",       "",      "Twenty", "Thirty",
                                  "Forty",  "Fifty", "Sixty",  "Seventy",
                                  "Eighty", "Ninety"};

    if (Num >= 1 && Num <= 19)
      return NumbersFrom1To19[Num];

    if (Num >= 20 && Num <= 99) {
      string remainder = ConvertNumToText(Num % 10);
      return Tens[Num / 10] + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 100 && Num <= 999) {
      string remainder = ConvertNumToText(Num % 100);
      return ConvertNumToText(Num / 100) + " Hundred" +
             (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000 && Num <= 999999) {
      string remainder = ConvertNumToText(Num % 1000);
      return ConvertNumToText(Num / 1000) + " Thousand" +
             (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000 && Num <= 999999999) {
      string remainder = ConvertNumToText(Num % 1000000);
      return ConvertNumToText(Num / 1000000) + " Million" +
             (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000000 && Num <= 999999999999LL) {
      string remainder = ConvertNumToText(Num % 1000000000);
      return ConvertNumToText(Num / 1000000000) + " Billion" +
             (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000000000LL && Num <= 999999999999999LL) {
      string remainder = ConvertNumToText(Num % 1000000000000LL);
      return ConvertNumToText(Num / 1000000000000LL) + " Trillion" +
             (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000000000000LL && Num <= 999999999999999999LL) {
      string remainder = ConvertNumToText(Num % 1000000000000000LL);
      return ConvertNumToText(Num / 1000000000000000LL) + " Quadrillion" +
             (remainder.empty() ? "" : " " + remainder);
    }

    return "";
  }
};

// ==========================================
// Nested stPeriod Definition (uses clsDate)
// ==========================================

struct clsDate::stPeriod {
  clsDate StartDate;
  clsDate EndDate;
};

// ==========================================
// Period Method Definitions
// ==========================================

inline bool clsDate::IsOverlapPeriods(const stPeriod &Period1,
                                      const stPeriod &Period2) {
  if (CompareDates(Period2.EndDate, Period1.StartDate) ==
          enDateCompare::Before ||
      CompareDates(Period2.StartDate, Period1.EndDate) == enDateCompare::After)
    return false;
  return true;
}

inline int clsDate::GetPeriodLengthInDays(const stPeriod &Period,
                                          bool IncludeEndDate) {
  return Period.StartDate.GetDiffInDaysBetWeenTwoDates(Period.EndDate,
                                                       IncludeEndDate);
}

inline bool clsDate::IsInPeriod(const stPeriod &Period) const {
  return !(CompareDates(*this, Period.StartDate) == enDateCompare::Before ||
           CompareDates(*this, Period.EndDate) == enDateCompare::After);
}

inline int clsDate::CountOverlapDays(const stPeriod &Period1,
                                     const stPeriod &Period2) {
  int Period1Length = GetPeriodLengthInDays(Period1, true);
  int Period2Length = GetPeriodLengthInDays(Period2, true);
  int OverlapDays = 0;

  if (!IsOverlapPeriods(Period1, Period2))
    return 0;

  if (Period1Length < Period2Length) {
    stPeriod P1 = Period1;
    while (IsDate1BeforeDate2(P1.StartDate, P1.EndDate)) {
      if (P1.StartDate.IsInPeriod(Period2))
        OverlapDays++;
      P1.StartDate = P1.StartDate.IncreaseDateByOneDay();
    }
    if (P1.EndDate.IsInPeriod(Period2))
      OverlapDays++;
  } else {
    stPeriod P2 = Period2;
    while (IsDate1BeforeDate2(P2.StartDate, P2.EndDate)) {
      if (P2.StartDate.IsInPeriod(Period1))
        OverlapDays++;
      P2.StartDate = P2.StartDate.IncreaseDateByOneDay();
    }
    if (P2.EndDate.IsInPeriod(Period1))
      OverlapDays++;
  }

  return OverlapDays;
}