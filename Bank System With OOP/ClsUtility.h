#pragma once
#include <iostream>
#include <ctime> 
#include <cstdlib>
using namespace std;
class ClsUtility
{
public:
	//Return Random Numbers
	static void InitRandom()
	{
		srand((unsigned)time(NULL));
	}
	//Swapping Value of 2 variable
	template<typename T>
	static void Swap(T& A, T& B)
	{
		T Temp;
		Temp = A; 
		A = B; 
		B = Temp;
	}
	static void Swap(double& A, double& B)
	{
		double Temp;
		Temp = A; 
		A = B; 
		B = Temp;
	}
	//Return random numbers within a specified range
	static int RandomNumber(int From, int To)
	{
		if (From > To)
			Swap(From, To);


		return rand() % (To - From + 1) + From;
	}
	//Return random numbers Character (Digit, Small Letter, Capital Letter, special Characters)
	enum enRandom { Digit = 1, SmallLetter = 2, CapitalLetter = 3, specialCharacters = 4, MixChar = 5 };
	static char GetRandomCharacter(enRandom CharType)
	{
		switch (CharType)
		{
		case enRandom::Digit:
		{
			return char(RandomNumber(48, 57));
			break;
		}
		case enRandom::SmallLetter:
		{
			return char(RandomNumber(97, 122));
			break;
		}
		case enRandom::CapitalLetter:
		{
			return char(RandomNumber(65, 90));
			break;
		}
		case enRandom::specialCharacters:
		{
			return char(RandomNumber(33, 47));
			break;
		}
		case enRandom::MixChar:
		{
			return GetRandomCharacter(enRandom(RandomNumber(1, 4)));
			break;
		}
		default:
			return '0';
		}

		return '0';
	}
	//Chack if the Number is a prime Number
	enum enPrimNotPrime { Prime = 1, NotPrime = 2 };
	static enPrimNotPrime CheckPrime(int Number)
	{
		if (Number <= 1)
			return enPrimNotPrime::NotPrime;

		for (int i = 2; i * i <= Number; ++i)
		{
			if (Number % i == 0)
				return enPrimNotPrime::NotPrime;
		}

		return enPrimNotPrime::Prime;
	}

	// Generat Random Words with any length (Default = 4)
	static string GeneratWord(enRandom CharType, int LengthOfWord)
	{
		if (LengthOfWord <= 0)
			throw invalid_argument("Invalid word length");



		string Word = "";
		for (int i = 0; i < LengthOfWord; i++)
		{
			Word += GetRandomCharacter(CharType);
		}

		return Word;
	}
	// Generat Random Keys with any length (Default = 4)
	static  string GenerateKey(enRandom ChrType = enRandom::CapitalLetter, int lengthOfKey = 4, int lengthOfWord = 4)
	{
		if (lengthOfKey <= 0 || lengthOfWord <= 0)
			throw invalid_argument("Invalid argument");



		string Key = "";
		for (int i = 1; i <= lengthOfKey; i++)
		{
			Key += GeneratWord(ChrType, lengthOfWord);

			if (i != lengthOfKey)
				Key += "-";

		}

		return Key;
	}
	//The number of times the number is repeated in�the�array
	static int CountNumberInArray(const int Array[], int Arraylength,int Number)
	{
		if (Arraylength < 0)
			throw invalid_argument("Invalid array length");



		int Counter = 0;
		for (int i = 0; i < Arraylength; i++)
		{
			if (Array[i] == Number)
			{
				Counter++;
			}
		}

		return Counter;
	}
	//Fill the Array with random numbers from 1 to 100
	static void FillArray(int Array[], int Arraylength)
	{
		if (Arraylength < 0)
			throw invalid_argument("Invalid array length");



		for (int i = 0; i < Arraylength; i++)
		{
			Array[i] = RandomNumber(1,100);
		}
	}
	//return the max Number in array
	static int MaxInArray(const int Array[], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		int MaxNumber = Array[0];
		for (int i = 0; i < ArrayLength; i++)
		{
			if (MaxNumber < Array[i])
			{
				MaxNumber = Array[i];
			}
		}

		return MaxNumber;
	}
	//return the Minimum Number in Array
	static int MinInArray(const int Array[], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		int MinNumber = Array[0];
		for (int i = 0; i < ArrayLength; i++)
		{
			if (MinNumber > Array[i])
			{
				MinNumber = Array[i];
			}
		}

		return MinNumber;
	}

	//Return the sum of Array elements
	static int SumArray(const int Array[], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		int Sum = 0;
		for (int i = 0; i < ArrayLength; i++)
		{
			Sum += Array[i];
		}

		return Sum;
	}
	//return average of Array elements
	static int AverageOfArray(int Array[], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		return (SumArray(Array, ArrayLength) / ArrayLength);
	}
	//Copy array elements to another array (Max size 100 to both array)
	static void CopyArray(const int arrSource[100], int arrDestination[100], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		for (int i = 0; i < ArrayLength; i++)
		{
			arrDestination[i] = arrSource[i];
		}
	}
	//Copy only prime  Number in array to another array
	static void CopyPrimeNumbersInArray(const int arrSource[100], int arrDestination[100], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		int Counter = 0;
		for (int i = 0; i < ArrayLength; i++)
		{
			if (CheckPrime(arrSource[i]) == enPrimNotPrime::Prime)
			{
				arrDestination[Counter] = arrSource[i];
				Counter++;
			}
		}
	}
	//Sum of 2 array to a third one array
	static void  SumOf2Arrays(const int arr1[], const int arr2[], int arrSum[], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");
		
		
		for (int i = 0; i < ArrayLength; i++)
		{
			arrSum[i] = arr1[i] + arr2[i];
		}
	}
	//Shuffle array elements
	static void ShuffleArray(int Array[], int ArrayLength)
	{
		if (ArrayLength < 0)
			throw invalid_argument("Invalid array length");


		int Index1 = 0;
		int Index2 = 0;
		for (int i = 0; i < ArrayLength; i++)
		{
			Index1 = RandomNumber(0 , ArrayLength - 1);
			Index2 = RandomNumber(0 , ArrayLength - 1);
			Swap(Array[Index1], Array[Index2]);
		}
	}
	//Copy Array in Reverse Order
	static void CopyArrayInReverseOrder(int arrSource[], int arrDestination[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");


		for (int i = 0; i < arrLength; i++)
			arrDestination[i] = arrSource[arrLength - 1 - i];
	}
	//Fill Array With Random Keys
	static void FillArrayWithKeys(string arr[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		for (int i = 0; i < arrLength; i++)
			arr[i] = GenerateKey();
	}
	//Return Number idex in array
	static int NumberPositionInArray(int Array[], int arrLength, int NumSearchfor)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		for (int i = 0; i < arrLength; i++)
		{
			if (Array[i] == NumSearchfor)
			{
				return i;
			}
		}
		//If the loop completes without finding the number, return -1.
		return -1;
	}
	//Chack if Number in array or not 
	static bool IsNumberInArray(int Array[], int arrLength, int NumSearchfor)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		return (NumberPositionInArray(Array, arrLength, NumSearchfor) != -1);
	}
		//Copy only odd Numbers
	static void CopyOddNumbers(const int arrSource[], int arrDestination[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		int Index = 0;

		for (int i = 0; i < arrLength; i++)
		{
			if (arrSource[i] % 2 != 0)
			{
				arrDestination[Index] = arrSource[i];
				Index++;
			}
		}
	}
	//Copy only Prime Numbers
	static void CopyPrimeNumbers(const int arrSource[], int arrDestination[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		int Index = 0;

		for (int i = 0; i < arrLength; i++)
		{
			if (CheckPrime(arrSource[i]) == enPrimNotPrime::Prime)
			{
				arrDestination[Index] = arrSource[i];
				Index++;
			}
		}
	}
	//
	static void CopyDistinctNumbersToArray(const int arrSource[100], int arrDestination[100], int SourceLength, int& DestinationLength)
	{
		if (SourceLength < 0)
			throw invalid_argument("Invalid array length");

		DestinationLength = 0;

		for (int i = 0; i < SourceLength; i++)
		{
			if (!IsNumberInArray(arrDestination, DestinationLength, arrSource[i]))
			{
				arrDestination[DestinationLength] = arrSource[i];
				DestinationLength++;
			}
		}
	}
	//check if array is Palindrome
	static bool IsPalindromeArray(int arr[100], int Length)
	{
		if (Length < 0)
			throw invalid_argument("Invalid array length");

		for (int i = 0; i < Length / 2; i++)
		{

			if (arr[i] != arr[Length - i - 1])
			{
				return false;
			}
		}

		return true;
	}
      // Count the odd numbers in an array
	static int CountOddNumbers(const int arr[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		int Counter = 0;

		for (int i = 0; i < arrLength; i++)
		{
			if (arr[i] % 2 != 0)
				Counter++;
		}

		return Counter;
	}
	// Count the even numbers in an array
	static int CountEvenNumbers(const int arr[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		int Counter = 0;

		for (int i = 0; i < arrLength; i++)
		{
			if (arr[i] % 2 == 0)
				Counter++;
		}

		return Counter;
	}
	// Count positive numbers in an array
	static int CountPositiveNumbers(const int arr[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		int Counter = 0;

		for (int i = 0; i < arrLength; ++i)
		{
			if (arr[i] >= 0)
				Counter++;
		}

		return Counter;
	}
	// Count Negative numbers in an array
	static int CountNegativeNumbers(const int arr[], int arrLength)
	{
		if (arrLength < 0)
			throw invalid_argument("Invalid array length");

		int Counter = 0;

		for (int i = 0; i < arrLength; ++i)
		{
			if (arr[i] < 0)
				Counter++;
		}

		return Counter;
	}
	//Returns the absolute value of a number
	static float ABS(float Number)
	{
		return (Number < 0) ? -Number : Number;
	}
	//Return Round Numbert
	static int MyRound(float Number)
	{
		int IntPart;
		IntPart = int(Number);

		float FractionsPart = Number - int(Number);

		if (abs(FractionsPart) >= 0.5)
		{
			if (Number > 0)
				return ++IntPart;
			else
				return --IntPart;
		}
		else
		{
			return IntPart;
		}
	}
	//Floor of Number
	static int Floor(float Number)
	{
		if (Number > 0)
			return int(Number);
		else
			return int(Number) - 1;
	}
	//Ceil of Number
	static int Ceil(float Number)
	{
		if (abs((Number - int(Number))) > 0)
		{
			if (Number > 0)
				return int(Number) + 1;
			else
				return int(Number);
		}
		else
		{
			return int(Number);

		}
	}
	//return square root of a number
	static double MySqrt(double Number)
	{
		return pow(Number, 0.5);
	}
	static string NumberToText(int Number)
	{
		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
		  "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			return  arr[Number] + " ";

		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return  arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 199)
		{
			return  "One Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 200 && Number <= 999)
		{
			return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 1999)
		{
			return  "One Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 2000 && Number <= 999999)
		{
			return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 1999999)
		{
			return  "One Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 2000000 && Number <= 999999999)
		{
			return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return  "One Billion " + NumberToText(Number % 1000000000);
		}
		else
		{
			return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		}


	}

	static string EncryptText(string Text, short EncryptionKey = 10)
	{

		for (int i = 0; i <= Text.length(); i++)
		{

			Text[i] = char((int)Text[i] + EncryptionKey);

		}

		return Text;

	}
	static string  DecryptText(string Text, short EncryptionKey = 10)
	{

		for (int i = 0; i <= Text.length(); i++)
		{

			Text[i] = char((int)Text[i] - EncryptionKey);

		}
		return Text;

	}
};

