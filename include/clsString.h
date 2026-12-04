#pragma once

#include <iostream>
#include <vector>
#include <cctype>
#include <string>

using namespace std;

class clsString
{

private:
    string _Text;



public:


    clsString()
    {
        _Text = "";
    }

    clsString(string InitialText)
    {
        _Text = InitialText;
    }

    void SetValue(string NewText) {
        _Text = NewText;
    }

    string GetValue() {
        return _Text;
    }

#ifdef _MSC_VER
    __declspec(property(get = GetValue, put = SetValue)) string Value;
#endif

    static short Length(string Text)
    {
        return Text.length();
    };

    short Length()
    {
        return _Text.length();
    };

    static short CountWords(string Text)
    {
        string Delimiter = " ";
        short WordCount = 0;
        size_t DelimiterPosition = 0;
        string CurrentWord;

        while ((DelimiterPosition = Text.find(Delimiter)) != string::npos)
        {
            CurrentWord = Text.substr(0, DelimiterPosition);

            if (CurrentWord != "")
                WordCount++;

            Text.erase(0, DelimiterPosition + Delimiter.length());
        }

        if (Text != "")
            WordCount++;

        return WordCount;
    }

    short CountWords()
    {
        return CountWords(_Text);
    };

    enum enCharacterType { LowercaseLetters = 0, UppercaseLetters = 1, AllCharacters = 3 };

    static short CountLetters(string Text, enCharacterType LetterType = enCharacterType::AllCharacters)
    {


        if (LetterType == enCharacterType::AllCharacters)
        {
            return Text.length();
        }

        short LetterCount = 0;

        for (short Index = 0; Index < Text.length(); Index++)
        {

            if (LetterType == enCharacterType::UppercaseLetters && isupper(Text[Index]))
                LetterCount++;


            if (LetterType == enCharacterType::LowercaseLetters && islower(Text[Index]))
                LetterCount++;


        }

        return LetterCount;

    }


    static short CountCharacter(string Text, char TargetCharacter, bool CaseSensitive = true)
    {

        short CharacterCount = 0;

        for (short Index = 0; Index < Text.length(); Index++)
        {

            if (CaseSensitive)
            {
                if (Text[Index] == TargetCharacter)
                    CharacterCount++;
            }
            else
            {
                if (tolower(Text[Index]) == tolower(TargetCharacter))
                    CharacterCount++;
            }

        }

        return CharacterCount;
    }

    short CountCharacter(char TargetCharacter, bool CaseSensitive = true)
    {
        return CountCharacter(_Text, TargetCharacter, CaseSensitive);
    }


    static bool IsVowel(char Character)
    {
        Character = tolower(Character);

        return ((Character == 'a') || (Character == 'e') || (Character == 'i') || (Character == 'o') || (Character == 'u'));

    }

    static short CountVowels(string Text)
    {

        short VowelCount = 0;

        for (short Index = 0; Index < Text.length(); Index++)
        {

            if (IsVowel(Text[Index]))
                VowelCount++;

        }

        return VowelCount;
    }
    short CountVowels()
    {
        return CountVowels(_Text);
    }


    static string CapitalizeWords(string Text)
    {

        bool IsFirstLetter = true;

        for (short Index = 0; Index < Text.length(); Index++)
        {

            if (Text[Index] != ' ' && IsFirstLetter)
            {
                Text[Index] = toupper(Text[Index]);

            }

            IsFirstLetter = (Text[Index] == ' ' ? true : false);

        }

        return Text;
    }

    void CapitalizeWords()
    {
        _Text = CapitalizeWords(_Text);
    }

    static string LowercaseWordInitials(string Text)
    {

        bool IsFirstLetter = true;

        for (short Index = 0; Index < Text.length(); Index++)
        {

            if (Text[Index] != ' ' && IsFirstLetter)
            {
                Text[Index] = tolower(Text[Index]);

            }

            IsFirstLetter = (Text[Index] == ' ' ? true : false);

        }

        return Text;
    }

    void LowercaseWordInitials()
    {


        _Text = LowercaseWordInitials(_Text);
    }

    static string ToUpperCase(string Text)
    {
        for (short Index = 0; Index < Text.length(); Index++)
        {
            Text[Index] = toupper(Text[Index]);
        }
        return Text;
    }

    void ToUpperCase()
    {
        _Text = ToUpperCase(_Text);
    }

    static string ToLowerCase(string Text)
    {
        for (short Index = 0; Index < Text.length(); Index++)
        {
            Text[Index] = tolower(Text[Index]);
        }
        return Text;
    }

    void ToLowerCase()
    {
        _Text = ToLowerCase(_Text);
    }

    static char ToggleCase(char Character)
    {
        return isupper(Character) ? tolower(Character) : toupper(Character);
    }

    static string ToggleCase(string Text)
    {
        for (short Index = 0; Index < Text.length(); Index++)
        {
            Text[Index] = ToggleCase(Text[Index]);
        }
        return Text;
    }

    void ToggleCase()
    {
        _Text = ToggleCase(_Text);
    }


    static vector<string> Split(string Text, string Delimiter)
    {

        vector<string> Words;

        short DelimiterPosition = 0;
        string CurrentWord;

        while ((DelimiterPosition = Text.find(Delimiter)) != std::string::npos)
        {
            CurrentWord = Text.substr(0, DelimiterPosition);
            if (CurrentWord != "")
            {
                Words.push_back(CurrentWord);
            }

            Text.erase(0, DelimiterPosition + Delimiter.length());
        }

        if (Text != "")
        {
            Words.push_back(Text);
        }

        return Words;

    }

    vector<string> Split(string Delimiter)
    {
        return Split(_Text, Delimiter);
    }


    static string Join(const vector<string>& Words, const string& Delimiter)
    {
        string Result;

        for (size_t Index = 0; Index < Words.size(); Index++)
        {
            if (Index > 0)
                Result += Delimiter;

            Result += Words[Index];
        }

        return Result;
    }

    static string Join(string TextArray[], short ArrayLength, string Delimiter)
    {

        string Result = "";

        for (short Index = 0; Index < ArrayLength; Index++)
        {
            Result = Result + TextArray[Index] + Delimiter;
        }

        return Result.substr(0, Result.length() - Delimiter.length());

    }

    static string TrimLeft(string Text)
    {


        for (short Index = 0; Index < Text.length(); Index++)
        {
            if (Text[Index] != ' ')
            {
                return Text.substr(Index, Text.length() - Index);
            }
        }
        return "";
    }
    void TrimLeft()
    {
        _Text = TrimLeft(_Text);
    }

    static string TrimRight(string Text)
    {


        for (short Index = Text.length() - 1; Index >= 0; Index--)
        {
            if (Text[Index] != ' ')
            {
                return Text.substr(0, Index + 1);
            }
        }
        return "";
    }
    void TrimRight()
    {
        _Text = TrimRight(_Text);
    }

    static string Trim(string Text)
    {
        return (TrimLeft(TrimRight(Text)));

    }
    void Trim()
    {
        _Text = Trim(_Text);
    }

    static string ReverseWordOrder(string Text)
    {

        vector<string> Words;
        string Result = "";

        Words = Split(Text, " ");

        vector<string>::iterator WordIterator = Words.end();

        while (WordIterator != Words.begin())
        {

            --WordIterator;

            Result += *WordIterator + " ";

        }

        Result = Result.substr(0, Result.length() - 1);

        return Result;
    }
    void ReverseWordOrder()
    {
        _Text = ReverseWordOrder(_Text);
    }

    static string ReplaceWord(string Text, string TargetWord, string ReplacementWord, bool CaseSensitive = true)
    {

        vector<string> Words = Split(Text, " ");

        for (string& CurrentWord : Words)
        {

            if (CaseSensitive)
            {
                if (CurrentWord == TargetWord)
                {
                    CurrentWord = ReplacementWord;
                }

            }
            else
            {
                if (ToLowerCase(CurrentWord) == ToLowerCase(TargetWord))
                {
                    CurrentWord = ReplacementWord;
                }

            }

        }

        return Join(Words, " ");
    }
    string ReplaceWord(string TargetWord, string ReplacementWord)
    {
        return ReplaceWord(_Text, TargetWord, ReplacementWord);
    }

    static string RemovePunctuation(string Text)
    {

        string Result = "";

        for (short Index = 0; Index < Text.length(); Index++)
        {
            if (!ispunct(Text[Index]))
            {
                Result += Text[Index];
            }
        }

        return Result;

    }
    void RemovePunctuation()
    {
        _Text = RemovePunctuation(_Text);
    }

    void PrintFirstLetterOfEachWord()
    {
        bool IsFirstLetter = true;
        cout << "\nFirst letters of this string: \n";
        for (size_t Index = 0; Index < _Text.length(); Index++)
        {
            if (_Text[Index] != ' ' && IsFirstLetter)
            {
                cout << _Text[Index] << endl;
            }
            IsFirstLetter = (_Text[Index] == ' ');
        }
    }
    void PrintVowels()
    {
        cout << "\nVowels in string are : ";
        for (size_t Index = 0; Index < _Text.length(); Index++)
        {
            if (IsVowel(_Text[Index]))
                cout << _Text[Index] << "   ";
        }
        cout << endl;
    }
    void PrintWords()
    {
        string Text = _Text;
        string Delimiter = " ";
        size_t DelimiterPosition = 0;
        string CurrentWord;

        cout << "\nYour string words are : \n";

        while ((DelimiterPosition = Text.find(Delimiter)) != string::npos)
        {
            CurrentWord = Text.substr(0, DelimiterPosition);

            if (CurrentWord != "")
                cout << CurrentWord << endl;

            Text.erase(0, DelimiterPosition + Delimiter.length());
        }

        if (Text != "")
            cout << Text << endl;
    }

};
