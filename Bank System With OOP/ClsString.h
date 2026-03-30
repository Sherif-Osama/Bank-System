#pragma once
#include <iostream>
#include <vector>
using namespace std;

class ClsString
{
private:
    string _Value;
public:

    ClsString() {}
    ClsString(string Value)
    {
        _Value = Value;
    }
    void SetWord(string Value)
    {
        _Value = Value;
    }
    string GetWord()
    {
        return _Value;
    }
    __declspec (property(get = GetWord, put = SetWord)) string Value;
    // Returns the number of characters in the string.
    static size_t Length(const string& S1)
    {
        return  S1.length();
    }
     size_t Length()
    {
        return Length(_Value);
    }
    // Counts how many words are present in the string (split by spaces).
    static int CountWords(string S1)
    {
        string Delimiter = " ";
        size_t Pos = 0;
        string Word;
        int Counter = 0;

        while ((Pos = S1.find(Delimiter)) != std::string::npos)
        {
            Word = S1.substr(0, Pos);

            if (Word != "")
            {
                Counter++;
            }

            S1.erase(0, Pos + Delimiter.length());
        }

        if (S1 != "")
        {
            Counter++;
        }

        return Counter;
    }
    int CountWords()
    {
        return CountWords(_Value);
    }
    // Prints the first character of each word in the string.
    static void PrintFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;

        cout << "\nFirst letters of this string: \n";

        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
            {
                cout << S1[i] << endl;
            }

            isFirstLetter = (S1[i] == ' ' ? true : false);
        }
    }
    void PrintFirstLetterOfEachWord()
    {
        PrintFirstLetterOfEachWord(_Value);
    }
    // Converts the first letter of each word to uppercase.
    static string  UpperFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;

        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
            {
                S1[i] = toupper(S1[i]);
            }

            isFirstLetter = (S1[i] == ' ' ? true : false);
        }

        return S1;
    }
    void UpperFirstLetterOfEachWord()
    {
        _Value = UpperFirstLetterOfEachWord(_Value);
    }
    // Converts the first letter of each word to lowercase.
    static string LowerFirstLetterOfEachWord(string S1)
    {
        bool isFirstLetter = true;
        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ' && isFirstLetter)
            {
                S1[i] = tolower(S1[i]);
            }

            isFirstLetter = (S1[i] == ' ' ? true : false);
        }

        return S1;
    }
    void LowerFirstLetterOfEachWord()
    {
        _Value = LowerFirstLetterOfEachWord(_Value);
    }
    // Converts all characters in the string to uppercase.
    static string UpperAllString(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            S1[i] = toupper(S1[i]);
        }
        return S1;
    }
    void  UpperAllString()
    {
        _Value = UpperAllString(_Value);
    }
    // Converts all characters in the string to lowercase.
    static string  LowerAllString(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            S1[i] = tolower(S1[i]);
        }

        return S1;
    }
    void  LowerAllString()
    {
        _Value = LowerAllString(_Value);
    }
    // Inverts the case of all letters (upper to lower and vice versa).
private:
    static char InvertLetterCase(char char1)
    {
        return isupper(char1) ? tolower(char1) : toupper(char1);
    }
public:
    static string  InvertAllStringLettersCase(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            S1[i] = InvertLetterCase(S1[i]);

        }
        return S1;
    }
    void  InvertAllStringLettersCase()
    {
        _Value = InvertAllStringLettersCase(_Value);
    }
    // Counts the number of uppercase letters in the string.
    static int  CountCapitalLetters(string S1)
    {
        int Counter = 0;

        for (int i = 0; i < S1.length(); i++)
        {
            if (isupper(S1[i]))
                Counter++;
        }

        return Counter;
    }
    int CountCapitalLetters()
    {
        return  CountCapitalLetters(_Value);
    }
    // Counts the number of lowercase letters in the string.
    static int  CountSmallLetters(string S1)
    {
        int Counter = 0;

        for (int i = 0; i < S1.length(); i++)
        {
            if (islower(S1[i]))
                Counter++;
        }

        return Counter;
    }
    int CountSmallLetters()
    {
        return CountSmallLetters(_Value);
    };
    // Counts how many times a specific letter appears (case-insensitive).
    static int  CountLetter(string S1, char Letter)
    {
        int Counter = 0;

        for (int i = 0; i < S1.length(); i++)
        {
            if (tolower(S1[i]) == tolower(Letter))

                Counter++;
        }

        return Counter;
    }
    int CountLetter(char Letter)
    {
        return CountLetter(_Value, Letter);
    }
    // Counts the number of vowels (a, e, i, o, u) in the string.
private:
    static bool IsVowel(char Ch1)
    {
        Ch1 = tolower(Ch1); return ((Ch1 == 'a') || (Ch1 == 'e') || (Ch1 == 'i') || (Ch1 == 'o') || (Ch1 == 'u'));
    }
public:
    static int  CountVowels(string S1)
    {
        int Counter = 0;

        for (int i = 0; i < S1.length(); i++)
        {
            if (IsVowel(S1[i]))
                Counter++;
        }
        return Counter;
    }
    int  CountVowels()
    {
        return CountVowels(_Value);
    }
    // Prints all vowel characters in the string.
    static void PrintVowels(string S1)
    {
        cout << "\nVowels in string are: ";

        for (int i = 0; i < S1.length(); i++)
        {

            if (IsVowel(S1[i]))
                cout << S1[i] << "    ";
        }
    }
    void PrintVowels()
    {
        PrintVowels(_Value);
    }
    // Prints each word in the string on a new line.
    static void PrintEachWordInString(string S1)
    {
        size_t Pos = 0;
        string Delimiter = " ";
        string Word;

        while ((Pos = S1.find(Delimiter)) != std::string::npos)
        {
            Word = S1.substr(0, Pos);

            if (Word != "")
            {
                cout << Word << endl;
            }

            S1 = S1.erase(0, Pos + Delimiter.length());
        }

        if (S1 != "")
        {
            cout << S1 << endl;
        }
    }
    void PrintEachWordInString()
    {
        PrintEachWordInString(_Value);
    }
    // Removes all leading spaces from the string.
    static string TrimLeft(string S1)
    {
        for (int i = 0; i < S1.length(); i++)
        {
            if (S1[i] != ' ')
            {
                return(S1.substr(i, S1.length() - i));
            }
        }
    }
    void TrimLeft()
    {
        _Value = TrimLeft(_Value);
    }
    // Removes all trailing spaces from the string.
    static string TrimRight(string S1)
    {
        for (size_t i = S1.length() - 1; i >= 0; i--)
        {
            if (S1[i] != ' ')
            {
                return(S1.substr(0, i + 1));
            }
        }
    }
    void TrimRight()
    {
        _Value = TrimRight(_Value);
    }
    // Removes both leading and trailing spaces from the string.
    static string Trim(string S1)
    {
        return (TrimLeft(TrimRight(S1)));
    }
    void Trim()
    {
        _Value = (TrimLeft(TrimRight(_Value)));
    }
    // Joins elements of a string vector into a single string, separated by the given delimiter.
    static string JoinString(vector<string> VString, string Separator)
    {
        string S1 = "";

        for (string& s : VString)
        {
            S1 = S1 + s + Separator;
        }

        return S1.substr(0, S1.length() - Separator.length());
    }
    // Splits the string into a vector of words using the given delimiter.
    static vector<string> SplitString(string S1, string Delimiter = " ")
    {
        vector<string> vString;
        size_t pos = 0;
        string sWord;

        while ((pos = S1.find(Delimiter)) != string::npos)
        {
            sWord = S1.substr(0, pos);

                vString.push_back(sWord);

            S1.erase(0, pos + Delimiter.length());

        }

        if (S1 != "")
        {
            vString.push_back(S1);
        }

        return vString;
    }
    vector<string> SplitString(string Delimiter = " ")
    {
        return SplitString(_Value, Delimiter);
    }
    // Reverses the order of words in the string.
    static string ReverseWordsInString(string S1)
    {
        vector<string> vString;
        string S2 = "";
        vString = SplitString(S1, " ");
        vector<string>::iterator iter = vString.end();

        while (iter != vString.begin())
        {
            --iter;
            S2 += *iter + " ";
        }
        S2 = S2.substr(0, S2.length() - 1);

        return S2;
    }
    void ReverseWordsInString()
    {
        _Value = ReverseWordsInString(_Value);
    }
    // Replaces all occurrences of a word with another in the string.
    static string ReplaceWordInString(string& S1, string StringToReplace, string sRepalceTo)
    {
        size_t pos = 0;

        while ((pos = S1.find(StringToReplace)) != std::string::npos)
        {
            S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
        }

        return S1;
    }
    void ReplaceWordInString(string StringToReplace, string sRepalceTo)
    {
        _Value = ReplaceWordInString(_Value, StringToReplace, sRepalceTo);
    }
    // Removes all punctuation characters from the string.
    static string RemovePunctuations(string S1)
    {
        string S2 = "";

        for (int i = 0; i < S1.length(); i++)
        {
            if (!ispunct(S1[i]))
            {
                S2 += S1[i];
            }
        }

        return S2;
    }
    void RemovePunctuations()
    {
        _Value = RemovePunctuations(_Value);
    }
};