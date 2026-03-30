#pragma once
class ClsCurrencyCalculatorScreen : protected ClsScreen
{
private:
	static void _PrintCurrencyInfoCard(ClsCurrency Currency, string Title)
	{
		cout << "\n" << Title;
		cout << "\n_____________________________\n";
		cout << "\nCountry    : " << Currency.GetCountry();
		cout << "\nCode       : " << Currency.GetCurrencyCode();
		cout << "\nName       : " << Currency.GetCurrencyName();
		cout << "\nRate(1$) = : " << Currency.GetRate();
		cout << "\n_____________________________\n";
	}
	static void _PrintCalculationsResults(double Amount,ClsCurrency CurrencyFrom,ClsCurrency CurrencyTo)
	{

		_PrintCurrencyInfoCard(CurrencyFrom, "Convert from");

		double AmountInUSD = CurrencyFrom.ConvertToUSD(Amount);

		cout << " " << Amount << " " << CurrencyFrom.GetCurrencyCode() << " = " << AmountInUSD << " USD\n";

		if (CurrencyTo.GetCurrencyCode() != "USD")
		{
			_PrintCurrencyInfoCard(CurrencyTo, "Convert to");
			double AmountToOtherCurrency  = CurrencyFrom.ConvertToOtherCurrency(Amount, CurrencyTo);
			cout << " " << Amount << " " << CurrencyFrom.GetCurrencyCode() << " = " << AmountToOtherCurrency << " " << CurrencyTo.GetCurrencyCode();
		}
	}
	static ClsCurrency _GetCurrency(string Message)
	{
		string CurrencyCode;
		cout << Message;
		CurrencyCode = ClsInputValidate<string>::ReadString();

		while (!ClsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "The currency code does not exist, Enter another code: ";
			CurrencyCode = ClsInputValidate<string>::ReadString();
		}

		ClsCurrency Currency = ClsCurrency::FindByCode(CurrencyCode);


		return Currency;
	}
	static double _ReadAmount()
	{
		double Amount = 0;
		cout << "\nEnter amount to exchange: ";
		Amount = ClsInputValidate<double>::ReadNumber();

		return Amount;
	}
	static void _PerformCalculation()
	{

		_DrawScreenHeader("Currency calculator");

		ClsCurrency CurrencyFrom = _GetCurrency("\nEnter the currency code you want to convert from: ");
		ClsCurrency CurrencyTo = _GetCurrency("\nEnter the currency code you want to convert to: ");
		double Amount = _ReadAmount();

		_PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);

	}
public:

	static void CurrencyCalculator()
	{
		char Answer = 'N';
		do
		{
			system("cls");
			_PerformCalculation();
			cout << "\n\nDo you want to perform another calculation? [Y/N]? ";
			cin >> Answer;
			Answer = toupper(Answer);

		} while (Answer == 'Y');

	}
};