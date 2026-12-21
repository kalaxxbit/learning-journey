#include "../../../lib/clsInputValidate.h"
#include <iostream>

using namespace std;

int main() {

  int Number = 0;
  Number = clsInputValidate::ReadIntNumber();
  cout << "Number Value Is : " << Number << endl;

  Number = clsInputValidate::ReadintNumberBetween(
      "Number is not within range , enter again: ", 1, 10);
  cout << "Number Value Is : " << Number << endl;

  double dblNumber = 0.0;
  dblNumber = clsInputValidate::ReadDblNumber();
  cout << "Number Value Is : " << dblNumber << endl;

  Number = clsInputValidate::ReadDblNumberBetween(
      "Number is not within range , enter again: ", 1.5, 10.5);
  cout << "Number Value Is : " << dblNumber << endl;

  if (clsInputValidate::IsDateBetwen(clsDate(), clsDate(25, 2026),
                                     clsDate(365, 2026))) {
    cout << "Yes , Date " << clsDate().DateToString() << " Is Between "
         << clsDate(25, 2026).DateToString() << " And "
         << clsDate(365, 2026).DateToString() << endl;
  } else {
    cout << "No , Date " << clsDate().DateToString() << " Is Not Between "
         << clsDate(25, 2026).DateToString() << " And "
         << clsDate(365, 2026).DateToString() << endl;
  }
  clsDate Date;
  if (clsInputValidate::IsValidDate(Date)) {
    cout << "Yes , Date " << Date.DateToString() << " Is a Valid Date" << endl;
  } else {
    cout << "No , Date " << Date.DateToString() << " Is a Valid Date" << endl;
  }
  return 0;
}
