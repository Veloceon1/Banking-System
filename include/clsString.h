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
    clsString() : _Text("") {}
    clsString(string InitialText) : _Text(InitialText) {}

    void SetValue(string NewText) { _Text = NewText; }
    string GetValue() { return _Text; }
#ifdef _MSC_VER
    __declspec(property(get = GetValue, put = SetValue)) string Value;
#endif

    static short Length(string Text) { return static_cast<short>(Text.length()); }
    short Length() { return Length(_Text); }

    static short CountWords(string Text)
    {
        short WordCount = 0;
        size_t Position = 0;
        string Word;

        while ((Position = Text.find(' ')) != string::npos)
        {
            Word = Text.substr(0, Position);
            if (!Word.empty()) WordCount++;
            Text.erase(0, Position + 1);
        }

        if (!Text.empty()) WordCount++;
        return WordCount;
    }
    short CountWords() { return CountWords(_Text); }

    enum enCharacterType { LowercaseLetters = 0, UppercaseLetters = 1, AllCharacters = 3 };

    static short CountLetters(string Text, enCharacterType LetterType = enCharacterType::AllCharacters)
    {
        if (LetterType == AllCharacters) return static_cast<short>(Text.length());

        short Count = 0;
        for (unsigned char Character : Text)
        {
            if (LetterType == UppercaseLetters && isupper(Character)) Count++;
            if (LetterType == LowercaseLetters && islower(Character)) Count++;
        }
        return Count;
    }

    static short CountCharacter(string Text, char TargetCharacter, bool CaseSensitive = true)
    {
        short Count = 0;
        for (unsigned char Character : Text)
        {
            if (CaseSensitive ? Character == static_cast<unsigned char>(TargetCharacter)
                              : tolower(Character) == tolower(static_cast<unsigned char>(TargetCharacter)))
                Count++;
        }
        return Count;
    }
    short CountCharacter(char TargetCharacter, bool CaseSensitive = true)
    {
        return CountCharacter(_Text, TargetCharacter, CaseSensitive);
    }

    static bool IsVowel(char Character)
    {
        Character = static_cast<char>(tolower(static_cast<unsigned char>(Character)));
        return Character == 'a' || Character == 'e' || Character == 'i' ||
               Character == 'o' || Character == 'u';
    }

    static short CountVowels(string Text)
    {
        short Count = 0;
        for (char Character : Text) if (IsVowel(Character)) Count++;
        return Count;
    }
    short CountVowels() { return CountVowels(_Text); }

    static string CapitalizeWords(string Text)
    {
        bool IsFirstLetter = true;
        for (char& Character : Text)
        {
            if (Character != ' ' && IsFirstLetter)
                Character = static_cast<char>(toupper(static_cast<unsigned char>(Character)));
            IsFirstLetter = (Character == ' ');
        }
        return Text;
    }
    void CapitalizeWords() { _Text = CapitalizeWords(_Text); }

    static string LowercaseWordInitials(string Text)
    {
        bool IsFirstLetter = true;
        for (char& Character : Text)
        {
            if (Character != ' ' && IsFirstLetter)
                Character = static_cast<char>(tolower(static_cast<unsigned char>(Character)));
            IsFirstLetter = (Character == ' ');
        }
        return Text;
    }
    void LowercaseWordInitials() { _Text = LowercaseWordInitials(_Text); }

    static string ToUpperCase(string Text)
    {
        for (char& Character : Text)
            Character = static_cast<char>(toupper(static_cast<unsigned char>(Character)));
        return Text;
    }
    void ToUpperCase() { _Text = ToUpperCase(_Text); }

    static string ToLowerCase(string Text)
    {
        for (char& Character : Text)
            Character = static_cast<char>(tolower(static_cast<unsigned char>(Character)));
        return Text;
    }
    void ToLowerCase() { _Text = ToLowerCase(_Text); }

    static char ToggleCase(char Character)
    {
        unsigned char Value = static_cast<unsigned char>(Character);
        return static_cast<char>(isupper(Value) ? tolower(Value) : toupper(Value));
    }

    static string ToggleCase(string Text)
    {
        for (char& Character : Text) Character = ToggleCase(Character);
        return Text;
    }
    void ToggleCase() { _Text = ToggleCase(_Text); }

    static vector<string> Split(string Text, string Delimiter)
    {
        vector<string> Words;
        if (Delimiter.empty())
        {
            if (!Text.empty()) Words.push_back(Text);
            return Words;
        }

        size_t Position = 0;
        string Word;
        while ((Position = Text.find(Delimiter)) != string::npos)
        {
            Word = Text.substr(0, Position);
            if (!Word.empty()) Words.push_back(Word);
            Text.erase(0, Position + Delimiter.length());
        }
        if (!Text.empty()) Words.push_back(Text);
        return Words;
    }
    vector<string> Split(string Delimiter) { return Split(_Text, Delimiter); }

    static string Join(const vector<string>& Words, const string& Delimiter)
    {
        string Result;
        for (size_t Index = 0; Index < Words.size(); Index++)
        {
            if (Index > 0) Result += Delimiter;
            Result += Words[Index];
        }
        return Result;
    }

    static string Join(string TextArray[], short ArrayLength, string Delimiter)
    {
        string Result;
        for (short Index = 0; Index < ArrayLength; Index++)
        {
            if (Index > 0) Result += Delimiter;
            Result += TextArray[Index];
        }
        return Result;
    }

    static string TrimLeft(string Text)
    {
        size_t Position = Text.find_first_not_of(' ');
        return Position == string::npos ? "" : Text.substr(Position);
    }
    void TrimLeft() { _Text = TrimLeft(_Text); }

    static string TrimRight(string Text)
    {
        size_t Position = Text.find_last_not_of(' ');
        return Position == string::npos ? "" : Text.substr(0, Position + 1);
    }
    void TrimRight() { _Text = TrimRight(_Text); }

    static string Trim(string Text) { return TrimLeft(TrimRight(Text)); }
    void Trim() { _Text = Trim(_Text); }

    static string ReverseWordOrder(string Text)
    {
        vector<string> Words = Split(Text, " ");
        string Result;
        for (auto Iterator = Words.rbegin(); Iterator != Words.rend(); ++Iterator)
        {
            if (!Result.empty()) Result += ' ';
            Result += *Iterator;
        }
        return Result;
    }
    void ReverseWordOrder() { _Text = ReverseWordOrder(_Text); }

    static string ReplaceWord(string Text, string TargetWord, string ReplacementWord, bool CaseSensitive = true)
    {
        vector<string> Words = Split(Text, " ");
        for (string& Word : Words)
        {
            if (CaseSensitive ? Word == TargetWord : ToLowerCase(Word) == ToLowerCase(TargetWord))
                Word = ReplacementWord;
        }
        return Join(Words, " ");
    }
    string ReplaceWord(string TargetWord, string ReplacementWord)
    {
        return ReplaceWord(_Text, TargetWord, ReplacementWord);
    }

    static string RemovePunctuation(string Text)
    {
        string Result;
        for (unsigned char Character : Text)
            if (!ispunct(Character)) Result += static_cast<char>(Character);
        return Result;
    }
    void RemovePunctuation() { _Text = RemovePunctuation(_Text); }

    void PrintFirstLetterOfEachWord()
    {
        bool IsFirstLetter = true;
        cout << "\nFirst letters of this string: \n";
        for (char Character : _Text)
        {
            if (Character != ' ' && IsFirstLetter) cout << Character << endl;
            IsFirstLetter = (Character == ' ');
        }
    }

    void PrintVowels()
    {
        cout << "\nVowels in string are : ";
        for (char Character : _Text) if (IsVowel(Character)) cout << Character << "   ";
        cout << endl;
    }

    void PrintWords()
    {
        cout << "\nYour string words are : \n";
        for (const string& Word : Split(_Text, " ")) cout << Word << endl;
    }
};
