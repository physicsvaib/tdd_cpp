#ifndef SOUNDEX_H
#define SOUNDEX_H

#include <string>
#include <unordered_map>

class Soundex {

public:
  static const size_t MAX_CODE_LENGTH{4};

  std::string encode(const std::string &word) const {
    auto encoded = head(word) + encodedDigits(tail(word));
    return zeroPad(encoded);
  }

private:
  std::string tail(std::string word) const { return word.substr(1); }

  std::string zeroPad(const std::string &word) const {
    int numOfZeros = MAX_CODE_LENGTH - word.length();

    auto paddedWord = word + std::string(numOfZeros, '0');
    return paddedWord;
  }

  std::string encodedDigit(char letter) const {

    std::unordered_map<char, std::string> encodings{
        {'b', "1"}, {'f', "1"}, {'p', "1"}, {'v', "1"}, {'c', "2"}, {'g', "2"},
        {'j', "2"}, {'k', "2"}, {'q', "2"}, {'s', "2"}, {'x', "2"}, {'z', "2"},
        {'d', "3"}, {'t', "3"}, {'l', "4"}, {'m', "5"}, {'n', "5"}, {'r', "6"}};

    auto res = encodings.find(letter);
    return res == encodings.end() ? "" : res->second;
  }

  std::string encodedDigits(const std::string &word) const {
    std::string encoding = "";

    for (auto letter : word) {
      encoding += encodedDigit(letter);
    }

    return encoding;
  }

  std::string head(const std::string &word) const { return word.substr(0, 1); }
};

#endif
