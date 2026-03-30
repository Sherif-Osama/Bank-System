#pragma once
class ClsFindCurrencyScreen : protected ClsScreen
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

    static void _ShowResults(ClsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrency(Currency);
        }
        else
        {
            cout << "\nCurrency Was not Found :-(\n";
        }
    }
public:

	static void FindCurrency()
	{
		_DrawScreenHeader("Find currency");

		short Answer = 1;
		cout << "Find By : [1] currency code or [2] Country Name : ";
		Answer = ClsInputValidate<short>::ReadNumberBetween(1,2);

		if (Answer == 1)
		{
			string CurrencyCode;
			cout << "\nPlease enter currencyCode: ";
			CurrencyCode = ClsInputValidate<string>::ReadString();
			ClsCurrency Currency = ClsCurrency::FindByCode(CurrencyCode);
			_ShowResults(Currency);
		}
		else
		{
            string  CountryName;
            cout << "\nPlease enter Country name: ";
            CountryName = ClsInputValidate<string>::ReadString();
            ClsCurrency Currency = ClsCurrency::FindByCountry(CountryName);
            _ShowResults(Currency);
		}


	}
};

