#pragma once
#include "clsDate.h"
#include <iostream>
#include <limits>
#include <string>
class clsInputValidate {
public:
  static bool IsNumberBetween(short Number, short From, short To) {
    return (Number >= From && Number <= To);
  }

  static bool IsNumberBetween(float Number, float From, float To) {
    return (Number >= From && Number <= To);
  }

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
    // cin >> Number;
    while (!(cin >> Number)) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << ErrorMessage;
    }
    return Number;
  }

  static int ReadintNumberBetween(
      int From, int To,
      string ErrorMessage = "Number is not within range , enter again: ") {

    int Number = ReadIntNumber();

    while (!IsNumberBetween(Number, From, To)) {
      cout << ErrorMessage;
      Number = ReadIntNumber();
    }

    return Number;
  }

  static double
  ReadDblNumber(string ErrorMessage = "Invaild Number Enter Again: ") {

    double Number = 0;
    //  cout << "Please Enter a Number: ";
    // cin >> Number;
    while (!(cin >> Number)) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << ErrorMessage;
    }
    return Number;
  }

  static double ReadDblNumberBetween(
      double From, double To,
      string ErrorMessage = "Number is not within range , enter again: ") {

    double Number = ReadIntNumber();

    while (!IsNumberBetween(Number, From, To)) {
      cout << ErrorMessage;
      Number = ReadIntNumber();
    }

    return Number;
  }

  static float
  ReadFloatNumber(string ErrorMessage = "Invaild Number Enter Again: ") {

    float Number = 0;
    //  cout << "Please Enter a Number: ";
    // cin >> Number;
    while (!(cin >> Number)) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << ErrorMessage;
    }
    return Number;
  }

  static float ReadFloatNumberBetween(
      float From, float To,
      string ErrorMessage = "Number is not within range , enter again: ") {

    float Number = ReadIntNumber();

    while (!IsNumberBetween(Number, From, To)) {
      cout << ErrorMessage;
      Number = ReadIntNumber();
    }

    return Number;
  }

  static bool IsValideDate(clsDate Date) { return clsDate::IsValidDate(Date); }

  static string ReadString() {
    string S1 = "";
    // Usage of std::ws will extract allthe whitespace character
    getline(cin >> ws, S1);
    return S1;
  }
};