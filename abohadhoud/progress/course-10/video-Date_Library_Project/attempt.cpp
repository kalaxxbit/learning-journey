#include "../../../lib/clsDate.h"
#include <iostream>
using namespace std;

int main() {
  clsDate Date;
  Date.Print();
  clsDate Date1(1, 2026);
  Date1.Print();
  clsDate Date2("15/12/2026");
  Date2.Print();

  return 0;
}
