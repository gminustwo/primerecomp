#pragma once

#include "rstl/initializer_list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CMD5;

// Helpers for text. Case is a matter of ASCII letters only, and the finds return npos when there is
// nothing to find.
class CStringExtras {
public:
  enum EReplaceWholeWord { kRWW_Yes };

  static char ConvertToUpperCase(char c);
  static char ConvertToLowerCase(char c);
  static rstl::string ConvertToUpperCase(const rstl::string& str);
  static rstl::string ConvertToLowerCase(const rstl::string& str);

  static ulong FindCaseInsensitive(const rstl::string& str, char c);
  static ulong FindCaseInsensitive(const rstl::string& str, const rstl::string& other);
  static ulong RFindCaseInsensitive(const rstl::string& str, char c);
  static ulong RFindCaseInsensitive(const rstl::string& str, const rstl::string& other);
  static int CompareCaseInsensitive(const rstl::string& a, const rstl::string& b);
  static bool EquateCaseInsensitive(const rstl::string& a, const rstl::string& b);
  static bool EquateSubStringCaseInsensitive(const rstl::string& a, const char* b, int len);
  static bool EquateSubStringCaseInsensitive(const char* a, const char* b, int len);
  static bool EquateSameSize(const rstl::string& a, const rstl::string& b);
  static bool BeginsWith(const rstl::string& str, const rstl::string& start);
  static bool BeginsWithCaseInsensitive(const rstl::string& str, const rstl::string& start);
  static bool EndsWith(const rstl::string& str, const rstl::string& end);
  static bool EndsWithCaseInsensitive(const rstl::string& str, const rstl::string& end);
  // Against a pattern: ? is any character, * any number of them, \ makes either mean itself.
  static bool MatchString(const rstl::string& str, const rstl::string& pattern);
  static bool HasWhitespace(const rstl::string& str);

  static rstl::string ReplaceAll(const rstl::string& str, char from, char to);
  static rstl::string ReplaceAll(const rstl::string& str, const rstl::string& from,
                                 const rstl::string& to);
  static rstl::u16string ReplaceAll(const rstl::u16string& str, const rstl::u16string& from,
                                    const rstl::u16string& to);
  static rstl::wstring ReplaceAll(const rstl::wstring& str, const rstl::wstring& from,
                                  const rstl::wstring& to);
  // Only where no letter, digit or _ comes before or after.
  static rstl::string ReplaceAll(const rstl::string& str, const rstl::string& from,
                                 const rstl::string& to, EReplaceWholeWord);

  static rstl::string GetLeftSubString(const rstl::string& str, ulong count);
  static rstl::string GetMidSubString(const rstl::string& str, ulong pos, ulong count);
  static rstl::string GetRightSubString(const rstl::string& str, ulong count);
  // What is between the first and the last c, or everything.
  static rstl::string GetEnclosed(const rstl::string& str, char c);
  static rstl::string PadLeft(const rstl::string& str, ulong length, char c);
  static rstl::string TrimLeftRight(const rstl::string& str);
  static rstl::string TrimLeftRight(const rstl::string& str, const rstl::string& chars);
  // The text in quotes, with escapes resolved; the whole string if it isn't quoted.
  static rstl::string TrimQuotes(const rstl::string& str, char quote, char escape);
  static rstl::string AllocateIdenticalString(const rstl::string& str);
  // expected is how many parts to make room for, 0 to count them first.
  static rstl::vector< rstl::string > TokenizeString(const rstl::string& str, const char* separators,
                                                     int expected);
  static rstl::string ConcatenateStrings(const std::initializer_list< rstl::string >& strings);
  template < typename It, typename Str >
  static const Str ConcatenateStrings(const It& first, const It& last);

  static rstl::string CreateFromInteger(int value);
  static rstl::string CreateFromUInt32(uint value);
  static rstl::string CreateFromInt64(long value);
  static rstl::wstring WCreateFromInteger(int value);
  static rstl::wstring WCreateFromUInt32(uint value);
  static rstl::wstring WCreateFromInt64(long value);
  static rstl::string CreateFromReal(float value, int decimals);
  static rstl::string CreateFromReal64(double value, int decimals);
  static rstl::string CreateHexFromUInt64(ulong value, bool prefix);
  static rstl::string CreateHexFromUInt64Array(const ulong* values, ulong count, bool prefix);
  static rstl::string CreateHexFromUInt64Array(const std::initializer_list< ulong >& values,
                                               bool prefix);
  static rstl::string CreateHexFromMD5(const CMD5& digest, bool prefix);

  // Anything but 0, f and false is true.
  static bool ConvertToBool(const rstl::string& str);
  static rstl::optional_object< bool > ConvertToBoolSafe(const rstl::string& str);
  static float ConvertToReal(const rstl::string& str);
  static double ConvertToReal64(const rstl::string& str);
  static rstl::optional_object< float > ConvertToRealSafe(const rstl::string& str);
  static int ConvertToInteger(const rstl::string& str);
  static rstl::optional_object< int > ConvertToIntegerSafe(const rstl::string& str);
  static ulong ConvertToUint64(const rstl::string& str);
  static long ConvertToInt64(const rstl::string& str);
  static long ConvertToHexInt64(const rstl::string& str);
  static ulong ConvertToHexUint64(const rstl::string& str);
  static bool ConvertToHexUint64Array(ulong* values, ulong count, const rstl::string& str);

  static rstl::string ConvertToANSI(const rstl::wstring& str);
  static rstl::string ConvertToANSI(const rstl::u16string& str);
  static rstl::u16string ConvertToU16String(const rstl::string& str);
  static rstl::u16string ConvertToU16String(const char* str);
  static rstl::wstring ConvertToWideString(const rstl::string& str);
  static rstl::wstring ConvertToWideString(const char* str);
  // Characters of up to 3 bytes; from the first longer one on there is only a ?.
  static rstl::string ConvertUTF8ToANSI(const rstl::string& str);
  static rstl::wstring ConvertUTF8ToWideString(const rstl::string& str);
  static rstl::string ConvertANSIToUTF8(const rstl::string& str);
  static rstl::string ConvertWideStringToUTF8(const rstl::wstring& str);

  static void SPrintf(const char* format, const __builtin_va_list& args, rstl::string& out);
  static rstl::string SPrintf(const char* format, ...);

  // Past a text that ends in 0.
  static CInputStream& SkipString(CInputStream& in);
  // The next line that isn't empty or a comment, leaving pos and text after it.
  static rstl::string ReadLine(const char*& text, ulong& pos, ulong length, char comment);
};

template < typename It, typename Str >
const Str CStringExtras::ConcatenateStrings(const It& first, const It& last) {
  const long count = last - first;
  if (count == 0) {
    return Str();
  }
  if (count == 1) {
    return *first;
  }
  ulong length = 0;
  for (It it = first; it != last; ++it) {
    length += it->length();
  }
  Str str;
  str.reserve(length);
  for (It it = first; it != last; ++it) {
    str += *it;
  }
  return str;
}
