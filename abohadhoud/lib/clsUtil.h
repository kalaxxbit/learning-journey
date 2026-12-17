#pragma once
#include "clsDate.h"
#include <ctime>
#include <iostream>
#include <random>
#include <string>
using namespace std;
class clsUtil {
public:
  static void SeedRandomNumberGenerator() { srand((unsigned)time(NULL)); }

  static int RandomNumber(int From, int To) {
    // rand() int حجمه مثل = يعطي رقم عشوائي عادة يكون الرقم كبير مثلا 87513
    int RandNum = rand() % (To - From + 1) + From;
    // 87513 % "10" ( 10 - 1 +1 ) = 3 + 1 = 4
    return RandNum; // 4
  }

  enum enCharTayp {
    SmallLetter = 1,
    CapitalLetter = 2,
    SpecialCharacter = 3,
    Digit = 4,
    MixChars = 5
  };

  static string Tabs(int Length) {
    string Tab = "";
    for (int i = 0; i < Length; i++) {
      Tab += " ";
    }
    return Tab;
  }
  static char GetRandomCharacter(enCharTayp CharType) {
    switch (CharType) {
    case enCharTayp::SmallLetter: {
      return char(RandomNumber(97, 122)); // char( 110 ) = n
      break;
    }
    case enCharTayp::CapitalLetter: {
      return char(RandomNumber(65, 90));
      break;
    }
    case enCharTayp::SpecialCharacter: {
      return char(RandomNumber(33, 47));
      break;
    }
    case enCharTayp::Digit: {
      return char(RandomNumber(48, 57));
      break;
    }

    case enCharTayp::MixChars: {
      return char(RandomNumber(48, 122));
      break;
    }
    }
  }

  static string GenerateWord(enCharTayp CharType, short Length) {
    string Word;
    for (int i = 1; i <= Length; i++) // 1 <= 4 ? | 2 <= 4 ...
    {
      Word += GetRandomCharacter(CharType);
    }
    return Word;
  }
  static string GenerateKey(enCharTayp CharType) {
    string Key = "";
    Key = GenerateWord(CharType, 4) + "-";
    Key = Key + GenerateWord(CharType, 4) + "-";
    Key = Key + GenerateWord(CharType, 4) + "-";
    Key = Key + GenerateWord(CharType, 4);
    return Key;
  }

  static void GenerateKeys(short NumberOfKeys, enCharTayp CharType) {
    for (int i = 1; i <= NumberOfKeys; i++) {
      cout << "Kay [" << i << "] : " << GenerateKey(CharType) << endl;
    }
  }
  static void FillArrayWithRandomNumbers(int arr[100], int arrLength)
  // & main لترجع ) تخزن ( القيمة المدخلة في
  {
    for (int i = 0; i < arrLength; i++)
      // index[0] == arr مكان تخزين أول قيمة في
      arr[i] = RandomNumber(1, 100); // [1] == arr أول قيمة عنصر في
  }

  static void FillArrayWithRandomWords(string arr[100], int arrLength,
                                       enCharTayp CharType, int WordLength)
  // & main لترجع ) تخزن ( القيمة المدخلة في
  {
    for (int i = 0; i < arrLength; i++)

      arr[i] = GenerateWord(CharType, WordLength);
  }

  //////////////////////////////////////////

  static void FillArrayWithRandomKeys(string arr[100], int arrLength,
                                      enCharTayp CharType)
  // & main لترجع ) تخزن ( القيمة المدخلة في
  {
    for (int i = 0; i < arrLength; i++)

      arr[i] = GenerateKey(CharType);
  }

  static void Swap(int &Num1, int &Num2) {
    int Temp = Num1;
    Num1 = Num2;
    Num2 = Temp;
  }
  static void Swap(double &Num1, double &Num2) {
    double Temp = Num1;
    Num1 = Num2;
    Num2 = Temp;
  }

  static void Swap(string &Num1, string &Num2) {
    string Temp = Num1;
    Num1 = Num2;
    Num2 = Temp;
  }

  static void Swap(clsDate &Num1, clsDate &Num2) {
    clsDate Temp = Num1;
    Num1 = Num2;
    Num2 = Temp;
  }
  static void ShuffleArray(int arr[100], int arrLength) {
    for (int i = 0; i < arrLength; i++) {
      Swap(arr[RandomNumber(1, arrLength) - 1],
           arr[RandomNumber(1, arrLength) - 1]);
    }
  }

  static void ShuffleArray(string arr[100], int arrLength) {
    for (int i = 0; i < arrLength; i++) {
      Swap(arr[RandomNumber(1, arrLength) - 1],
           arr[RandomNumber(1, arrLength) - 1]);
    }
  }
  static string EncryptText(string Text, short EncryptionKey) {
    // Text = Saeed
    // EncryptionKey = 2
    for (int i = 0; i <= Text.length();
         i++) { // Text.length() ( تجزئة النص حرف حرف : موقع الحرف ) إنديكس
      Text[i] = char((int)Text[i] + EncryptionKey);
      // Text[i] == (int) Text[S] == Text[83] + 2 == (char) Text[85] << U[0];
      // .....
    }
    return Text; // Ucggf
  }
  static string DecryptText(string Text, short EncryptionKey) {
    for (int i = 0; i <= Text.length(); i++) {
      Text[i] = char((int)Text[i] - EncryptionKey);
      // Text[i] == (int) Text[U] == Text[85] - 2 == (char) Text[83] << S[0];
      // .....
    }
    return Text;
  }
};