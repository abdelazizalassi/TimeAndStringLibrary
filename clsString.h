#pragma once
#include<iostream>
#include<vector>
using namespace std;

class clsString {
private:
	string _value;
	char _letter;
public:

	static bool isVowel(char letter) {
		char array[] = { 'a','e','i','o','u' };
		for (int i = 0; i < 5; i++) {
			if (letter == array[i]) {
				return true;
			}
		}
		return false;
	}

	clsString(string value) {
		_value = value;
	}
	clsString() {
		_value = " ";
		_letter = ' ';
	}
	clsString(char letter) {
		_letter = letter;
	}
	static short countCapitalLetters(string text) {
		int counter = 0;
		for (int i = 0; i <= text.length(); i++) {
			if (isupper(text[i])) {
				counter++;
			}
		}
		return counter;
	}
	short countCapitalLetters() {
		return countCapitalLetters(_value);
	}

	static short countLetters(string text) {
		short counter = 0;
		for (int i = 0; i < text.length(); i++) {
			if (text[i] != ' ') {
				counter++;
			}
		}
		return counter;
	}
	short countLetters() {
		return countLetters(_value);
	}

	static short countSmallLetters(string text) {
		int counter = 0;
		for (int i = 0; i <= text.length(); i++) {
			if (islower(text[i])) {
				counter++;
			}
		}
		return counter;
	}
	short countSmallLetters() {
		return countSmallLetters(_value);
	}

	static short countSpecifecLatter(char letter, string text) {
		int counter = 0;
		for (int i = 0; i < text.length(); i++) {
			if (letter == text[i]) {
				counter++;
			}
		}
		return counter;
	}
	short countSpecifecLatter(char letter) {
		return countSpecifecLatter(letter);
	}

	static short countVowels(string text) {
		short counter = 0;
		for (int i = 0; i < text.length(); i++) {
			if (isVowel(text[i])) {
				counter++;
			}
		}
		return counter++;
	}
	short countVowels() {
		return countVowels(_value);
	}

	static short countWords(string text) {
		short postion = 0;
		string word = "";
		string speace = " ";
		short counter = 0;
		while ((postion = text.find(speace)) != string::npos) {
			word = text.substr(0, postion + speace.length());

			if (word != " ") {
				counter++;
			}
			text.erase(0, postion + speace.length());
		}
		return counter;
	}
	short countWords() {
		return countWords(_value);
	}

	string getValue() {
		return _value;
	}

	static string invertAllLetterCase(string text) {
		string newText = "";
		for (int i = 0; i < text.length(); i++) {
			if (islower(text[i])) {
				newText += (char)toupper(text[i]);
			}
			else
			{
				newText += (char)tolower(text[i]);
			}
		}
		return newText;
	}
	void invertAllLetterCase() {
		_value = invertAllLetterCase(_value);
	}

	static char invertLetterCase(char letter) {
		return isupper(letter) ? (char)tolower(letter) : (char)toupper(letter);
	}
	void invertLetterCase() {
		_letter = invertLetterCase(_letter);
	}

	static string joinString(vector<string>& vWords) {
		string text = "";
		for (string s : vWords) {
			text += s + " ";
		}
		return text;
	}

	static int lengthString(string text) {
		return text.length();
	}
	int lengthString() {
		return lengthString(_value);
	}

	static string loweerAllString(string text) {
		for (int i = 0; i < text.length(); i++) {
			text[i] = (char)tolower(text[i]);
		}
		return text;
	}
	void loweerAllString() {
		_value = loweerAllString(_value);
	}

	static string lowerFirstLetterOfEachWord(string text) {

		bool isFirstWordSpace = true;
		for (int i = 0; i < text.length(); i++) {
			if (isFirstWordSpace) {
				text[i] = (char)tolower(text[i]);
			}

			text[i] == ' ' ? isFirstWordSpace = true : isFirstWordSpace = false;
		}
		return text;
	}
	void lowerFirstLetterOfEachWord() {
		_value = lowerFirstLetterOfEachWord(_value);
	}

	static string removePunctions(string text) {
		string text2 = "";
		for (int i = 0; i < text.length(); i++) {
			if (!ispunct(text[i])) {
				text2 += text[i];
			}
		}
		return text2;
	}
	void removePunctions() {
		_value = removePunctions(_value);
	}

	static string replaceWordInText(string text, string wordReplace, string wordReplaceTo) {

		int postionReplace = text.find(wordReplace);

		while (postionReplace != string::npos) {
			text.replace(postionReplace, wordReplace.length(), wordReplaceTo);
			postionReplace = text.find(wordReplace);
		}
		return text;
	}
	void replaceWordInText(string wordReplace, string wordReplaceTo) {
		_value = replaceWordInText(_value, wordReplace, wordReplaceTo);
	}

	static string revearseWordInString(string text) {
		string newtext = "";
		for (int i = text.length() - 1; i >= 0; i--) {
			if (text[i] == ' ') {
				newtext += text.substr(i, text.length() - i);
				text.erase(i, text.length() - i);
			}
		}
		if (text != " ") {
			newtext += " " + text;
		}
		return newtext;
	}
	void revearseWordInString() {
		_value = revearseWordInString(_value);
	}

	void setValue(string value) {
		_value = value;
	}

	static vector<string>vSplitString(string text, string delimeterType) {
		vector<string>vWords;
		short postionSplit = 0;
		string word = "";
		string newText = " ";

		while ((postionSplit = text.find(delimeterType)) != string::npos) {
			word = text.substr(0, postionSplit);

			if (word != " ") {
				vWords.push_back(word);
			}
			text.erase(0, postionSplit + delimeterType.length());
		}
		if (text != " ") {
			vWords.push_back(text);
		}
		return vWords;
	}

	static string trimLeft(string text) {
		string text2 = "";
		for (int i = 0; i < text.length(); i++) {
			if (text[i] != ' ') {
				return text.substr(i, text.length() - i);
			}
		}
		return "";
	}
	void trimLeft() {
		_value = trimLeft(_value);
	}

	static string trimRight(string text) {
		for (int i = text.length() - 1; i >= 0; i--) {
			if (text[i] != ' ') {
				return text.substr(0, i + 1);
			}
		}
		return "";
	}
	void trimRight() {
		_value = trimRight(_value);
	}

	static string  trim(string text) {
		return trimLeft(trimRight(text));
	}
	void trim() {
		_value = trim(_value);
	}

	static string upperAllString(string text) {
		string text2;
		for (int i = 0; i < text.length(); i++) {
			text2 += (char)toupper(text[i]);
		}
		return text2;
	}
	void upperAllString() {
		_value = upperAllString(_value);
	}

	static string upperFirstLetterEachWord(string text) {
		bool isFirstLetter = true;
		for (int i = 0; i < text.length(); i++) {
			if (isFirstLetter) {
				text[i] = (char)towupper(text[i]);
			}
			text[i] == ' ' ? isFirstLetter = true : isFirstLetter = false;
		}
		return text;
	}
	void upperFirstLetterEachWord() {
		_value = upperFirstLetterEachWord(_value);
	}
	__declspec(property(get = getValue, put = setValue))string value;
};