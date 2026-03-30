#pragma once
class ClsUpdateCurrencyRateScreen : protected ClsScreen
{
private:
	static void _PrintCurrency(ClsCurrency Currency)
	{
		cout << "\nCurrency Card:\n";
		cout << "_____________________________\n";
		cout << "\nCountry    : " << Currency.GetCountry();
		cout << "\nCode       : " << Currency.GetCurrencyCode();
		cout << "\nName       : " << Currency.GetCurrencyName();
		cout << "\nRate(1$) = : " << Currency.GetRate();
		cout << "\n_____________________________\n";

	}
	static double _ReadRate()
	{
		cout << "\nEnter New Rate: ";
		double NewRate = 0;

		NewRate = ClsInputValidate<double>::ReadNumber();
		return NewRate;
	}
public:
	static void UpdateCurrencyRate()
	{
		_DrawScreenHeader("Update currency rate");

		string CurrencyCode;
		cout << "\nEnter currency code : ";
		CurrencyCode = ClsInputValidate<string>::ReadString();

		while (!ClsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "The currency code does not exist, Enter another code: ";
			CurrencyCode = ClsInputValidate<string>::ReadString();
		}

		ClsCurrency Currency = ClsCurrency::FindByCode(CurrencyCode);
		_PrintCurrency(Currency);

		char Answer;
		cout << "\nAre you sure you want to update the rate of this Currency y/n? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			cout << "\n\nUpdate Currency Rate:";
			cout << "\n____________________\n";

			Currency.UpdateRate(_ReadRate());


			cout << "\nCurrency Rate Updated Successfully :-)\n";
			_PrintCurrency(Currency);
		}
		else
		{
			cout << "\nThe operation has been cancelled...." << endl;
		}
	}
};

