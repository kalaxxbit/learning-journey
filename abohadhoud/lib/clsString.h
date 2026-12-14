// ProgrammingAdvices.com
// Mohammed Abu-Hadhoud

#pragma once

#include <iostream>
#include <vector>
using namespace std;

class clsString {

private:
  string _Value;

public:
  enum enWhatToCount { CapitalLetters, SmallLetters, All };

  clsString() { _Value = ""; }

  clsString(string Value) { _Value = Value; }

  void SetValue(string Value) { _Value = Value; }

  string GetValue() { return _Value; }

  __declspec(property(get = GetValue, put = SetValue)) string Value;

  static short CountWords(string S1) {

    string delim = " "; // delimiter
    short Counter = 0;
    short pos = 0;
    string sWord; // define a string variable

    // use find() function to get the position of the delimiters
    while ((pos = S1.find(delim)) != std::string::npos) {
      sWord = S1.substr(0, pos); // store the word
      if (sWord != "") {
        Counter++;
      }

      // erase() until positon and move to next word.
      S1.erase(0, pos + delim.length());
    }

    if (S1 != "") {
      Counter++; // it counts the last word of the string.
    }

    return Counter;
  }

  short CountWords() { return CountWords(_Value); };

  static void PrintFirstLetterOfEachWord(string S1) {
    bool IsFirstLetter = true;

    cout << "\nFirst letters of this string :\n";

    for (short i = 0; i < S1.length(); i++) {

      if (S1[i] != ' ' && IsFirstLetter) {
        cout << S1[i] << endl;
      }

      IsFirstLetter = (S1[i] == ' ' ? true : false);
    }
  }
  void PrintFirstLetterOfEachWord() { PrintFirstLetterOfEachWord(_Value); }

  static string UpperFirstLetterOfEachWord(string S1) {
    bool IsFirstLetter = true;

    for (short i = 0; i < S1.length(); i++) {

      if (S1[i] != ' ' && IsFirstLetter) {
        S1[i] = toupper(S1[i]);
      }

      IsFirstLetter = (S1[i] == ' ' ? true : false);
    }

    return S1;
  }
  string UpperFirstLetterOfEachWord() {
    return UpperFirstLetterOfEachWord(_Value);
  }

  static string LowerFirstLetterOfEachWord(string S1) {
    bool IsFirstLetter = true;

    for (short i = 0; i < S1.length(); i++) {

      if (S1[i] != ' ' && IsFirstLetter) {
        S1[i] = tolower(S1[i]);
      }

      IsFirstLetter = (S1[i] == ' ' ? true : false);
    }

    return S1;
  }
  string LowerFirstLetterOfEachWord() {
    return LowerFirstLetterOfEachWord(_Value);
  }

  static string UpperAllString(string S1) {

    for (short i = 0; i < S1.length(); i++) {
      S1[i] = toupper(S1[i]);
    }

    return S1;
  }
  string UpperAllString() { return UpperAllString(_Value); }

  static string LowerAllString(string S1) {

    for (short i = 0; i < S1.length(); i++) {
      S1[i] = tolower(S1[i]);
    }

    return S1;
  }
  string LowerAllString() { return LowerAllString(_Value); }

  static char InvertLetterCase(char char1) {

    return isupper(char1) ? tolower(char1) : toupper(char1);
  }
  static string InvertAllStringLettersCase(string S1) {
    for (short i = 0; i < S1.length(); i++) {
      S1[i] = InvertLetterCase(S1[i]);
    }

    return S1;
  }

  string InvertAllStringLettersCase() {
    return InvertAllStringLettersCase(_Value);
  }

  static short CountCapitalLetters(string S1) {
    short Counter = 0;

    for (short i = 0; i < S1.length(); i++) {
      if (isupper(S1[i]))
        Counter++;
    }

    return Counter;
  }
  short CountCapitalLetters() { return CountCapitalLetters(_Value); }

  static short CountSmallLetters(string S1) {
    short Counter = 0;

    for (short i = 0; i < S1.length(); i++) {
      if (islower(S1[i]))
        Counter++;
    }

    return Counter;
  }
  short CountSmallLetters() { return CountSmallLetters(_Value); }

  static short CountLetters(string S1,
                            enWhatToCount WhatToCount = enWhatToCount::All) {

    if (WhatToCount == enWhatToCount::All) {
      return S1.length();
    }

    short Counter = 0;

    for (short i = 0; i < S1.length(); i++) {
      if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
        Counter++;
      else if (WhatToCount == enWhatToCount::SmallLetters && islower(S1[i]))
        Counter++;
    }

    return Counter;
  }
  short CountLetters() { return CountLetters(_Value); }

  static bool IsVowel(char Letter) {
    Letter = tolower(Letter);

    return (Letter == 'a') || (Letter == 'e') || (Letter == 'o') ||
           (Letter == 'u') || (Letter == 'i');
  }

  static short CountVowels(string S1) {
    short Counter = 0;

    for (short i = 0; i < S1.length(); i++) {
      if (IsVowel(S1[i]))
        Counter++;
    }

    return Counter;
  }
  short CountVowels() { return CountVowels(_Value); }

  static void PrintAllVowels(string S1) {
    cout << "\nVowels in string are : ";

    for (short i = 0; i < S1.length(); i++) {
      if (IsVowel(S1[i]))
        cout << S1[i] << "\t";
    }
  }
  void PrintAllVowels() { PrintAllVowels(_Value); }

  static void PrintEachWordInString(string S1) {
    string delim = " ";

    cout << "\nYour string words are : \n\n";
    short pos = 0;
    string sWord;

    while ((pos = S1.find(delim)) != std::string::npos) {
      sWord = S1.substr(0, pos);
      if (sWord != "") {
        cout << sWord << endl;
      }

      S1.erase(0, pos + delim.length());
    }

    if (S1 != "") {
      cout << S1 << endl;
    }
  }
  void PrintEachWordInString() { PrintEachWordInString(_Value); }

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
  vector<string> SplitString(string Delim) {
    return SplitString(_Value, Delim);
  }

  static string TrimLeft(string S1) {

    for (short i = 0; i < S1.length(); i++) {

      if (S1[i] != ' ') {
        return S1.substr(i, S1.length() - i);
      }
    }

    return "";
  }
  string TrimLeft() { return TrimLeft(_Value); }

  static string TrimRight(string S1) {

    for (short i = S1.length() - 1; i >= 0; i--) {

      if (S1[i] != ' ') {
        return S1.substr(0, i + 1);
      }
    }

    return "";
  }
  string TrimRight() { return TrimRight(_Value); }

  static string Trim(string S1) { return TrimLeft(TrimRight(S1)); }
  string Trim() { return Trim(_Value); }

  static string JoinString(vector<string> vString, string Delim) {
    string S1 = "";

    for (string &s : vString) {
      S1 = S1 + s + Delim;
    }

    return S1.substr(0, S1.length() - Delim.length());
  }

  static string JoinString(string arrString[], short Length, string Delim) {
    string S1 = "";

    for (short i = 0; i < Length; i++) {
      S1 += arrString[i] + Delim;
    }

    return S1.substr(0, S1.length() - Delim.length());
  }

  static string ReverseWordsInString(string S1) {
    vector<string> vString;
    string S2 = "";

    vString = SplitString(S1, " ");

    vector<string>::iterator iter = vString.end();

    while (iter != vString.begin()) {

      --iter;

      S2 += *iter + " ";
    }

    S2 = S2.substr(0, S2.length() - 1);

    return S2;
  }
  string ReverseWordsInString() { return ReverseWordsInString(_Value); }

  static string ReplaceWordInString(string S1, string sToReplace,
                                    string sReplaceTo) {
    short pos = S1.find(sToReplace);

    while (pos != std::string::npos) {
      S1 = S1.replace(pos, sToReplace.length(), sReplaceTo);
      pos = S1.find(sToReplace);
    }

    return S1;
  }
  string ReplaceWordInString(string sToReplace, string sReplaceTo) {
    return ReplaceWordInString(_Value, sToReplace, sReplaceTo);
  }

  static string RemovePunctuationsFromString(string S1) {
    string S2 = "";

    for (short i = 0; i < S1.length(); i++) {
      if (!ispunct(S1[i])) {
        S2 += S1[i];
      }
    }

    return S2;
  }
  string RemovePunctuationsFromString() {
    return RemovePunctuationsFromString(_Value);
  }
};