#include "Soundex.h"
#include "gmock/gmock.h"

class SoundexEncoding : public testing::Test {
public:
  Soundex soundex;

protected:
  void CheckExpected(const std::string &inp, const std::string &out) {
    EXPECT_THAT(soundex.encode(inp), out);
  }
};

TEST_F(SoundexEncoding, RetainsSoleLetterOfOneLetterWord) {
  CheckExpected("A", "A000");
}

TEST_F(SoundexEncoding, PadsWithZerosToEnsureThreeDigits) {
  CheckExpected("A", "A000");
}

TEST_F(SoundexEncoding, ReplacesConsonantsWithAppropriateDigits) {
  CheckExpected("Ab", "A100");
  CheckExpected("Ac", "A200");
  CheckExpected("Ad", "A300");
  CheckExpected("Ax", "A200");
}

TEST_F(SoundexEncoding, IgnoresNonAlphabetics) { CheckExpected("A#", "A000"); }

TEST_F(SoundexEncoding, ReplacesMultipleConsonantsWithDigits) {
  CheckExpected("Acdl", "A234");
}
