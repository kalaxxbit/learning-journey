#include "../../../lib/clsInputValidate.h"
#include "solution.h"
#include <iostream>
void ReadClientInfo(clsBankClient &Client) {
  cout << "Enter First Name: ";
  Client.FirstName = clsInputValidate::ReadString();

  cout << "Enter Last Name: ";
  Client.LastName = clsInputValidate::ReadString();

  cout << "Enter Email: ";
  Client.Email = clsInputValidate::ReadString();

  cout << "Enter Phone: ";
  Client.Phone = clsInputValidate::ReadString();
  cout << "Enter PinCode: ";
  Client.PinCode = clsInputValidate::ReadString();

  cout << "Enter AccountBalance: ";
  Client.AccountBalance = clsInputValidate::ReadFloatNumber();
}
void AddNewClientInfo() {
  string AccountNumber = "";
  cout << "Please Enter Account Number: ";
  AccountNumber = clsInputValidate::ReadString();

  while (clsBankClient::IsClientExist(AccountNumber)) {
    cout << "\nAccount Number Is Already Used, Choose another one: ";
    AccountNumber = clsInputValidate::ReadString();
  }
  clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
  ReadClientInfo(NewClient);
  clsBankClient::enSaveResults SaveResult;
  SaveResult = NewClient.Save();
  switch (SaveResult) {
  case clsBankClient::enSaveResults::svSucceeded: {
    cout << "\nAccount Addeded Successfully :-)\n";
    NewClient.Print();
    break;
  }
  case clsBankClient::enSaveResults::svFaildEmptyObject: {
    cout << "\nError account was not saved because it's Empty";
    break;
  }
  case clsBankClient::enSaveResults::svFaildAccountNumberExists: {
    cout << "\nError account was not saved because account number is used!\n";
    break;
  }
  }
}
int main()

{
  AddNewClientInfo();
  return 0;
}