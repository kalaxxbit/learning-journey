#include "clsDate.h"
#include <iostream>
#include <string>
class clsInputValidate {
public:
  static bool IsNumberBetween(int Number, int From, int To) {
    return (Number >= From && Number <= To);
  }

  static bool IsNumberBetween(double Number, double From, double To) {
    return (Number >= From && Number <= To);
  }
  static bool IsDateBetwen(clsDate Date, clsDate DateStart, clsDate DateEnd) {

    if (clsDate::IsDate1BeforeDate2(DateEnd, DateStart)) {
      clsDate::SwapTwoDates(DateEnd, DateStart);
    }
    // I Use Bools To Make The Code Readable
    bool IsAfterStart = clsDate::IsDate1AfterDate2(Date, DateStart) ||
                        clsDate::IsDate1EqualDate2(Date, DateStart);
    bool IsBeforeEnd = clsDate::IsDate1BeforeDate2(Date, DateEnd) ||
                       clsDate::IsDate1EqualDate2(Date, DateEnd);
    return (IsAfterStart && IsBeforeEnd);
  }
  static int
  ReadIntNumber(string ErrorMessage = "Invaild Number Enter Again: ") {

    int Number = 0;
    //  cout << "Please Enter a Number: ";
    cin >> Number;
    while (!cin) {
      cin.clear();
      cin.ignore();
      cout << ErrorMessage;
      cin >> Number;
    }
    return Number;
  }

  static int ReadintNumberBetween(
      string ErrorMessage = "Number is not within range , enter again: ",
      int From = 0, int To = 1) {

    int Number = 0;
    cout << "Please Enter a Number Between " << From << " and " << To << " : ";
    cin >> Number;

    while (!cin || !IsNumberBetween(Number, From, To)) {
      if (!cin) {
        cin.clear();
        cin.ignore();
        cout << "Invaild Number Enter Again: ";
        cin >> Number;
      } else if (!IsNumberBetween(Number, From, To)) {
        cout << ErrorMessage;
        cin >> Number;
      }
    }
    return Number;
  }

  static double
  ReadDblNumber(string ErrorMessage = "Invaild Number Enter Again: ") {

    double Number = 0;
    // cout << "Please Enter a double Number: ";
    cin >> Number;
    while (!cin) {
      cin.clear();
      cin.ignore();
      cout << ErrorMessage;
      cin >> Number;
    }
    return Number;
  }

  static double ReadDblNumberBetween(
      string ErrorMessage = "Number is not within range , enter again: ",
      double From = 0, double To = 1) {

    double Number = 0;
    cout << "Please Enter a double Number Between " << From << " and " << To
         << " : ";
    cin >> Number;

    while (!cin || !IsNumberBetween(Number, From, To)) {
      if (!cin) {
        cin.clear();
        cin.ignore();
        cout << "Invaild Number Enter Again: ";
        cin >> Number;
      } else if (!IsNumberBetween(Number, From, To)) {
        cout << ErrorMessage;
        cin >> Number;
      }
    }
    return Number;
  }

  static bool IsValidDate(clsDate Date) { return clsDate::IsValidDate(Date); }
};