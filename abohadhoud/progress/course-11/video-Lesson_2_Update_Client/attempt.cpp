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
void UpdateClientInfo() {
  string AccountNumber = "";
  cout << "Please Enter Account Number: ";
  AccountNumber = clsInputValidate::ReadString();

  while (!clsBankClient::IsClientExist(AccountNumber)) {
    cout << "Account Not Found ! ,Please Enter Another Account Number: ";
    AccountNumber = clsInputValidate::ReadString();
  }
  clsBankClient Client = clsBankClient::Find(AccountNumber);
  Client.Print();
  ReadClientInfo(Client);
  clsBankClient::enSaveResults SaveResult;
  SaveResult = Client.Save();
  switch (SaveResult) {
  case clsBankClient::enSaveResults::svSucceeded: {
    cout << "\nAccount Updated Successfully :-)\n";
    Client.Print();
    break;
  }
  case clsBankClient::enSaveResults::svFaildEmptyObject: {
    cout << "\nError account was not saved because it's Empty";
    break;
  }
  }
}
int main()

{
  UpdateClientInfo();
  return 0;
}