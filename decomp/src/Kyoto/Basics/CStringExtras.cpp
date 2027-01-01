#include "Kyoto/Basics/CStringExtras.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CCharExtras.hpp"
#include "Kyoto/Basics/NHexUtils.hpp"
#include "Kyoto/CMD5.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

extern "C" {
char* strchr(const char* str, int c);
size_t strlen(const char* str);
int sprintf(char* dest, const char* format, ...);
int sscanf(const char* str, const char* format, ...);
int vsnprintf(char* dest, size_t len, const char* format, __builtin_va_list args);
}

static inline char Upper(char c) { return c >= 'a' && c <= 'z' ? c - 0x20 : c; }
static inline char Lower(char c) { return c >= 'A' && c <= 'Z' ? c + 0x20 : c; }
static inline bool EqualUpper(char a, char b) { return Upper(a) == Upper(b); }

ulong CStringExtras::FindCaseInsensitive(const rstl::string& str, char c) {
  const char upper = Upper(c);
  const ulong length = str.length();
  for (ulong i = 0; i < length; ++i) {
    if (Upper(str[i]) == upper) {
      return i;
    }
  }
  return rstl::string::npos;
}

char CStringExtras::ConvertToUpperCase(char c) { return Upper(c); }

ulong CStringExtras::FindCaseInsensitive(const rstl::string& str, const rstl::string& other) {
  const ulong length = other.length();
  if (length == 0) {
    return 0;
  }
  if (str.length() < length) {
    return rstl::string::npos;
  }
  const ulong last = str.length() - length;
  for (ulong i = 0; i <= last; ++i) {
    ulong left = length;
    const char* a = other.data();
    const char* b = str.data() + i;
    for (; left != 0 && EqualUpper(*a, *b); --left) {
      ++a;
      ++b;
    }
    if (left == 0) {
      return i;
    }
  }
  return rstl::string::npos;
}

ulong CStringExtras::RFindCaseInsensitive(const rstl::string& str, char c) {
  const char upper = Upper(c);
  for (ulong i = str.length(); i != 0; --i) {
    if (Upper(str[i - 1]) == upper) {
      return i - 1;
    }
  }
  return rstl::string::npos;
}

ulong CStringExtras::RFindCaseInsensitive(const rstl::string& str, const rstl::string& other) {
  const int length = int(other.length());
  for (long i = int(str.length()) - length + 1; i > 0;) {
    --i;
    int left = length;
    const char* a = other.data();
    const char* b = str.data() + i;
    for (; left > 0 && EqualUpper(*a, *b); --left) {
      ++a;
      ++b;
    }
    if (left == 0) {
      return i;
    }
  }
  return rstl::string::npos;
}

int CStringExtras::CompareCaseInsensitive(const rstl::string& a, const rstl::string& b) {
  const ulong length = a.length() < b.length() ? a.length() : b.length();
  for (ulong i = 0; i < length; ++i) {
    const char x = Upper(a[i]);
    const char y = Upper(b[i]);
    if (x < y) {
      return -1;
    }
    if (x > y) {
      return 1;
    }
  }
  if (a.length() < b.length()) {
    return -1;
  }
  return a.length() > b.length() ? 1 : 0;
}

static inline bool EquateUpper(const char* a, const char* b, ulong count) {
  for (; count != 0; --count) {
    if (!EqualUpper(*a++, *b++)) {
      return false;
    }
  }
  return true;
}

bool CStringExtras::EquateCaseInsensitive(const rstl::string& a, const rstl::string& b) {
  return a.length() == b.length() && EquateUpper(a.data(), b.data(), a.length());
}

bool CStringExtras::EquateSubStringCaseInsensitive(const rstl::string& a, const char* b, int len) {
  return a.length() >= ulong(len) && EquateSubStringCaseInsensitive(a.data(), b, len);
}

bool CStringExtras::EquateSubStringCaseInsensitive(const char* a, const char* b, int len) {
  return len <= 0 || EquateUpper(a, b, len);
}

bool CStringExtras::EquateSameSize(const rstl::string& a, const rstl::string& b) {
  const char* x = a.data();
  const char* y = b.data();
  for (ulong left = a.length(); left != 0; --left) {
    if (*x++ != *y++) {
      return false;
    }
  }
  return true;
}

rstl::string CStringExtras::ReplaceAll(const rstl::string& str, char from, char to) {
  rstl::string out = str;
  const ulong length = out.nc_end() - out.nc_begin();
  for (ulong i = 0; i != length; ++i) {
    if (out.nc_at(i) == from) {
      out.nc_at(i) = to;
    }
  }
  return out;
}

template < typename Str >
static inline Str Replace(const Str& str, const Str& from, const Str& to) {
  const ulong fromLength = from.length();
  Str out;
  out.reserve(str.length());
  ulong pos = 0;
  while (true) {
    const ulong found = str.find(from, pos);
    if (found == Str::npos) {
      break;
    }
    out.insert(out.nc_end(), typename Str::const_iterator(&str, pos),
               typename Str::const_iterator(&str, found));
    out += to;
    pos = found + fromLength;
  }
  out.insert(out.nc_end(), typename Str::const_iterator(&str, pos), str.end());
  return out;
}

rstl::string CStringExtras::ReplaceAll(const rstl::string& str, const rstl::string& from,
                                       const rstl::string& to) {
  return Replace(str, from, to);
}

rstl::u16string CStringExtras::ReplaceAll(const rstl::u16string& str, const rstl::u16string& from,
                                          const rstl::u16string& to) {
  return Replace(str, from, to);
}

rstl::wstring CStringExtras::ReplaceAll(const rstl::wstring& str, const rstl::wstring& from,
                                        const rstl::wstring& to) {
  return Replace(str, from, to);
}

static inline bool IsWordPart(char c) {
  return CCharExtras::Is(c, CCharExtras::kCF_Letter) || CCharExtras::Is(c, CCharExtras::kCF_Digit) ||
         c == '_';
}

rstl::string CStringExtras::ReplaceAll(const rstl::string& str, const rstl::string& from,
                                       const rstl::string& to, EReplaceWholeWord) {
  const ulong fromLength = from.length();
  rstl::string out;
  out.reserve(str.length());
  ulong pos = 0;
  while (true) {
    const ulong found = str.find(from, pos);
    if (found == rstl::string::npos) {
      break;
    }
    out.insert(out.nc_end(), rstl::string::const_iterator(&str, pos),
               rstl::string::const_iterator(&str, found));
    pos = found + fromLength;
    const bool before = found == 0 || !IsWordPart(str[found - 1]);
    const bool after = pos >= str.length() || !IsWordPart(str[pos]);
    out += before && after ? to : from;
  }
  out.insert(out.nc_end(), rstl::string::const_iterator(&str, pos), str.end());
  return out;
}

rstl::string CStringExtras::ConvertToUpperCase(const rstl::string& str) {
  rstl::string out = str;
  for (ulong i = 0; i < out.length(); ++i) {
    const char c = Upper(out[i]);
    out.nc_at(i) = c;
  }
  return out;
}

rstl::string CStringExtras::ConvertToLowerCase(const rstl::string& str) {
  rstl::string out = str;
  for (ulong i = 0; i < out.length(); ++i) {
    const char c = Lower(out[i]);
    out.nc_at(i) = c;
  }
  return out;
}

char CStringExtras::ConvertToLowerCase(char c) { return Lower(c); }

rstl::string CStringExtras::GetLeftSubString(const rstl::string& str, ulong count) {
  return rstl::string(str.data(), str.length() > count ? count : str.length());
}

rstl::string CStringExtras::GetMidSubString(const rstl::string& str, ulong pos, ulong count) {
  const ulong left = str.length() - pos;
  return rstl::string(str.data() + pos, left > count ? count : left);
}

rstl::string CStringExtras::GetRightSubString(const rstl::string& str, ulong count) {
  const ulong used = str.length() > count ? count : str.length();
  return rstl::string(str.data() + str.length() - used, count);
}

// Writes a number backward, ending at end, and returns where it starts.
template < typename Ch, typename T >
static inline Ch* WriteDigits(Ch* end, T value) {
  *end = 0;
  do {
    *--end = Ch('0' + value % 10);
    value /= 10;
  } while (value != 0);
  return end;
}

template < typename Ch, typename T >
static inline Ch* WriteSigned(Ch* end, T value) {
  end = WriteDigits(end, value < 0 ? -value : value);
  if (value < 0) {
    *--end = '-';
  }
  return end;
}

rstl::string CStringExtras::CreateFromInteger(int value) {
  if (value == 0) {
    return rstl::string_l("0");
  }
  char buf[12];
  return rstl::string(WriteSigned(buf + 11, value));
}

rstl::string CStringExtras::CreateFromUInt32(uint value) {
  if (value == 0) {
    return rstl::string_l("0");
  }
  char buf[12];
  return rstl::string(WriteDigits(buf + 11, value));
}

rstl::wstring CStringExtras::WCreateFromInteger(int value) {
  if (value == 0) {
    return rstl::wstring_l(L"0");
  }
  wchar_t buf[12];
  return rstl::wstring(WriteSigned(buf + 11, value));
}

rstl::string CStringExtras::CreateFromInt64(long value) {
  if (value == 0) {
    return rstl::string_l("0");
  }
  char buf[24];
  return rstl::string(WriteSigned(buf + 23, value));
}

rstl::wstring CStringExtras::WCreateFromInt64(long value) {
  if (value == 0) {
    return rstl::wstring_l(L"0");
  }
  wchar_t buf[24];
  return rstl::wstring(WriteSigned(buf + 23, value));
}

rstl::wstring CStringExtras::WCreateFromUInt32(uint value) {
  if (value == 0) {
    return rstl::wstring_l(L"0");
  }
  wchar_t buf[12];
  return rstl::wstring(WriteDigits(buf + 11, value));
}

static inline rstl::string Literal(const char* text, ulong length) {
  return rstl::string(rstl::string::explicit_literal_t(), text, length);
}
static inline rstl::string HexPrefix(bool prefix) {
  return Literal(prefix ? "0x" : "", prefix ? 2 : 0);
}

rstl::string CStringExtras::CreateHexFromUInt64(ulong value, bool prefix) {
  return NHexUtils::build_hex_string_from_uint64(HexPrefix(prefix), value);
}

rstl::string CStringExtras::CreateHexFromUInt64Array(const ulong* values, ulong count, bool prefix) {
  return NHexUtils::build_hex_string_from_uint64_array(HexPrefix(prefix), values, count);
}

rstl::string CStringExtras::CreateHexFromUInt64Array(const std::initializer_list< ulong >& values,
                                                     bool prefix) {
  return NHexUtils::build_hex_string_from_uint64_array(HexPrefix(prefix), values.begin(),
                                                       values.size());
}

rstl::string CStringExtras::CreateHexFromMD5(const CMD5& digest, bool prefix) {
  char buf[2 + 32 + 1];
  char* out = buf;
  if (prefix) {
    *out++ = '0';
    *out++ = 'x';
  }
  for (int i = 0; i < 16; ++i) {
    const uchar byte = digest.GetDigest()[i];
    out[1] = "0123456789ABCDEF"[byte & 15];
    out[0] = "0123456789ABCDEF"[byte >> 4];
    out += 2;
  }
  *out = '\0';
  return rstl::string(buf);
}

bool CStringExtras::ConvertToBool(const rstl::string& str) {
  return !(str == rstl::string_l("0") || EquateCaseInsensitive(str, rstl::string_l("F")) ||
           EquateCaseInsensitive(str, rstl::string_l("false")));
}

rstl::optional_object< bool > CStringExtras::ConvertToBoolSafe(const rstl::string& str) {
  if (EquateCaseInsensitive(str, rstl::string_l("true")) ||
      EquateCaseInsensitive(str, rstl::string_l("T")) || str == rstl::string_l("1")) {
    return true;
  }
  if (EquateCaseInsensitive(str, rstl::string_l("false")) ||
      EquateCaseInsensitive(str, rstl::string_l("F")) || str == rstl::string_l("0")) {
    return false;
  }
  return rstl::optional_object< bool >();
}

template < typename T >
static inline rstl::string FormatReal(T value, int decimals) {
  char format[32];
  char buf[128];
  if (decimals > 12) {
    decimals = 12;
  }
  if (decimals < 0) {
    decimals = 0;
  }
  sprintf(format, "%%.%df", decimals);
  sprintf(buf, format, value);
  return rstl::string(buf);
}

rstl::string CStringExtras::CreateFromReal(float value, int decimals) {
  return FormatReal(value, decimals);
}

rstl::string CStringExtras::CreateFromReal64(double value, int decimals) {
  return FormatReal(value, decimals);
}

double CStringExtras::ConvertToReal64(const rstl::string& str) {
  double value = 0.0;
  sscanf(TrimLeftRight(str).c_str(), "%lf", &value);
  return value;
}

rstl::string CStringExtras::TrimLeftRight(const rstl::string& str) {
  return TrimLeftRight(str, Literal(" \t\n\r\"", 5));
}

float CStringExtras::ConvertToReal(const rstl::string& str) {
  float value = 0.f;
  sscanf(TrimLeftRight(str).c_str(), "%f", &value);
  return value;
}

rstl::optional_object< float > CStringExtras::ConvertToRealSafe(const rstl::string& str) {
  float value = 0.f;
  if (sscanf(TrimLeftRight(str).c_str(), "%f", &value) == 1) {
    return value;
  }
  return rstl::optional_object< float >();
}

// Leaves value alone when there is nothing but spaces. A sign has to be the first character.
static inline bool ParseInteger(const rstl::string& str, int& value) {
  ulong first = 0;
  ulong last = str.length();
  while (first != last && str[first] == ' ') {
    ++first;
  }
  while (first != last && str[last - 1] == ' ') {
    --last;
  }
  if (first == last) {
    return false;
  }
  value = 0;
  for (int scale = 1; first != last; scale *= 10) {
    const char c = str[last - 1];
    if (c >= '0' && c <= '9') {
      value += (c - '0') * scale;
      --last;
    } else if (c == '-' || c == '+') {
      ++first;
      if (c == '-') {
        value = -value;
      }
      return first == last;
    } else {
      return false;
    }
  }
  return true;
}

int CStringExtras::ConvertToInteger(const rstl::string& str) {
  int value; // whatever it was when there is no number: the game doesn't set it either
  ParseInteger(str, value);
  return value;
}

rstl::optional_object< int > CStringExtras::ConvertToIntegerSafe(const rstl::string& str) {
  int value = 0;
  if (ParseInteger(str, value)) {
    return value;
  }
  return rstl::optional_object< int >();
}

static inline ulong ParseDecimal(const char* text, ulong length) {
  ulong value = 0;
  for (; length != 0 && *text >= '0' && *text <= '9'; --length) {
    value = value * 10 + *text++ - '0';
  }
  return value;
}

ulong CStringExtras::ConvertToUint64(const rstl::string& str) {
  if (str[0] == '-') {
    return -ParseDecimal(str.data() + 1, str.length() - 1);
  }
  return ParseDecimal(str.data(), str.length());
}

long CStringExtras::ConvertToInt64(const rstl::string& str) {
  const bool negative = str[0] == '-';
  const ulong value = ParseDecimal(str.data() + negative, str.length() - negative);
  return negative ? -value : value;
}

long CStringExtras::ConvertToHexInt64(const rstl::string& str) {
  const bool negative = str[0] == '-';
  const rstl::string digits = negative ? str.substr_shared(1, rstl::string::npos) : str;
  const long value = ConvertToHexUint64(digits);
  return negative ? -value : value;
}

ulong CStringExtras::ConvertToHexUint64(const rstl::string& str) {
  ulong value = 0;
  return NHexUtils::assign_uint64_from_hex_string(value, str) ? value : 0;
}

bool CStringExtras::ConvertToHexUint64Array(ulong* values, ulong count, const rstl::string& str) {
  return NHexUtils::assign_uint64_array_from_hex_string(values, count, str);
}

template < typename Str >
static inline rstl::string NarrowString(const Str& str) {
  rstl::string out;
  if (str.length() != 0) {
    out.reserve(str.length());
    for (ulong i = 0; i < str.length(); ++i) {
      const char c = char(str[i]);
      if (c != '\0') {
        out += c;
      }
    }
  }
  return out;
}

template < typename Str >
static inline Str WidenString(const char* str) {
  Str out;
  const int length = int(strlen(str));
  if (length != 0) {
    out.reserve(length);
    for (int i = 0; i < length; ++i) {
      out += uchar(str[i]);
    }
  }
  return out;
}

rstl::string CStringExtras::ConvertToANSI(const rstl::wstring& str) { return NarrowString(str); }

rstl::string CStringExtras::ConvertToANSI(const rstl::u16string& str) { return NarrowString(str); }

rstl::u16string CStringExtras::ConvertToU16String(const rstl::string& str) {
  return ConvertToU16String(str.c_str());
}

rstl::u16string CStringExtras::ConvertToU16String(const char* str) {
  return WidenString< rstl::u16string >(str);
}

rstl::wstring CStringExtras::ConvertToWideString(const rstl::string& str) {
  return ConvertToWideString(str.c_str());
}

rstl::wstring CStringExtras::ConvertToWideString(const char* str) {
  return WidenString< rstl::wstring >(str);
}

static inline ulong CountUTF8(const char* str) {
  ulong count = 0;
  for (; *str != '\0'; ++str) {
    if ((*str & 0xc0) != 0x80) {
      ++count;
    }
  }
  return count;
}

template < typename Ch >
static inline void DecodeUTF8(Ch* out, const char* str) {
  uint code = 0;
  for (; *str != '\0'; ++str) {
    const uint c = uchar(*str);
    if ((c & 0xc0) == 0x80) {
      code = code << 6 | (c & 0x3f);
      continue;
    }
    if ((c & 0x80) != 0 && (c & 0xe0) != 0xc0 && (c & 0xf0) != 0xe0) {
      code = '?'; // takes the place of the character before it
      break;
    }
    if (code != 0) {
      *out++ = Ch(code);
    }
    code = (c & 0x80) == 0 ? c : (c & 0xe0) == 0xc0 ? c & 0x1f : c & 0xf;
  }
  if (code != 0) {
    *out = Ch(code);
  }
}

rstl::string CStringExtras::ConvertUTF8ToANSI(const rstl::string& str) {
  const ulong count = CountUTF8(str.c_str());
  if (count == str.length()) {
    return str;
  }
  rstl::string out;
  out.resize(count, ' ');
  DecodeUTF8(out.nc_data(), str.c_str());
  return out;
}

rstl::wstring CStringExtras::ConvertUTF8ToWideString(const rstl::string& str) {
  const ulong count = CountUTF8(str.c_str());
  rstl::wstring out;
  if (count != 0) {
    out.resize(count, L' ');
    DecodeUTF8(out.nc_data(), str.c_str());
  }
  return out;
}

rstl::string CStringExtras::ConvertANSIToUTF8(const rstl::string& str) {
  ulong count = 0;
  for (const char* c = str.c_str(); *c != '\0'; ++c) {
    count += uchar(*c) < 0x80 ? 1 : 2;
  }
  if (count == str.length()) {
    return str;
  }
  rstl::string out;
  out.resize(count, ' ');
  char* dest = out.nc_data();
  for (ulong i = 0; i < str.length(); ++i) {
    const uchar c = str[i];
    if (c < 0x80) {
      *dest++ = c;
    } else {
      *dest++ = 0xc0 | c >> 6;
      *dest++ = 0x80 | (c & 0x3f);
    }
  }
  return out;
}

rstl::string CStringExtras::ConvertWideStringToUTF8(const rstl::wstring& str) {
  ulong count = 0;
  for (const wchar_t* c = str.c_str(); *c != 0; ++c) {
    count += uint(*c) < 0x80 ? 1 : uint(*c) < 0x800 ? 2 : 3;
  }
  rstl::string out;
  out.resize(count, ' ');
  char* dest = out.nc_data();
  for (ulong i = 0; i < str.length(); ++i) {
    const uint c = str[i];
    if (c < 0x80) {
      *dest++ = c;
    } else if (c < 0x800) {
      *dest++ = 0xc0 | c >> 6;
      *dest++ = 0x80 | (c & 0x3f);
    } else {
      *dest++ = 0xe0 | c >> 12;
      *dest++ = 0x80 | (c >> 6 & 0x3f);
      *dest++ = 0x80 | (c & 0x3f);
    }
  }
  return out;
}

bool CStringExtras::MatchString(const rstl::string& str, const rstl::string& pattern) {
  const char* const first = pattern.c_str();
  const char* p = first;
  const char* s = str.c_str();
  // Where to go on after a mismatch: the pattern after the last *, which takes in more text.
  bool star = false;
  const char* retryP = first;
  const char* retryS = s;
  for (int steps = 0; steps < 1024; ++steps) {
    if (*p == '*') {
      do {
        ++p;
      } while (*p == '*');
      star = true;
      retryP = p;
      retryS = s;
    }
    if (*p == '\0') {
      if (*s == '\0') {
        return true;
      }
      // Text is left over, which is fine when the pattern ends in a * (and any ?s).
      const char* end = p - 1;
      while (end > first && *end == '?') {
        --end;
      }
      if (*end == '*' && end > first && end[-1] != '\\') {
        return true;
      }
      p = retryP;
      if (!star) {
        return false;
      }
    } else if (*s == '\0') {
      while (*p == '*') {
        ++p;
      }
      return *p == '\0';
    }

    char c = *p;
    bool escaped = false;
    if (c == '\\' && (p[1] == '?' || p[1] == '*')) {
      c = *++p;
      escaped = true;
    }
    if (c == *s || (c == '?' && !escaped)) {
      if (c != '\0') {
        ++p;
      }
      if (*s != '\0') {
        ++s;
      }
    } else if (star) {
      p = retryP;
      s = ++retryS;
    } else {
      return false;
    }
  }
  return false;
}

rstl::vector< rstl::string > CStringExtras::TokenizeString(const rstl::string& str,
                                                           const char* separators, int expected) {
  rstl::vector< rstl::string > parts;
  if (expected > 0) {
    parts.reserve(expected);
  } else {
    const ulong length = str.length();
    ulong count = 1;
    for (ulong i = 0; i < length; ++i) {
      if (strchr(separators, str[i]) != nullptr) {
        ++count;
      }
    }
    parts.reserve(count);
  }

  const ulong length = str.length();
  for (ulong first = 0; first < length;) {
    while (first != length && strchr(separators, str[first]) != nullptr) {
      ++first;
    }
    if (first == length) {
      break;
    }
    ulong last = first + 1;
    while (last < length && strchr(separators, str[last]) == nullptr) {
      ++last;
    }
    parts.push_back(str.substr(first, last - first));
    first = last + 1;
  }
  return parts;
}

rstl::string CStringExtras::GetEnclosed(const rstl::string& str, char c) {
  const ulong first = str.find(c);
  if (first == rstl::string::npos) {
    return str;
  }
  const ulong last = str.rfind(c);
  if (first == last) {
    return str;
  }
  return str.substr(first + 1, last - first - 1);
}

rstl::string CStringExtras::PadLeft(const rstl::string& str, ulong length, char c) {
  if (str.length() > length) {
    return str;
  }
  if (str.length() == length) {
    return AllocateIdenticalString(str);
  }
  const rstl::string padding(length - str.length(), c);
  rstl::string out = padding;
  out += str;
  return out;
}

rstl::string CStringExtras::AllocateIdenticalString(const rstl::string& str) {
  if (str.empty()) {
    return rstl::string();
  }
  return str.substr(0ul, str.length());
}

bool CStringExtras::HasWhitespace(const rstl::string& str) {
  const ulong length = str.length();
  for (ulong i = 0; i < length; ++i) {
    if (CCharExtras::Is(str[i], CCharExtras::kCF_Space)) {
      return true;
    }
  }
  return false;
}

rstl::string CStringExtras::TrimLeftRight(const rstl::string& str, const rstl::string& chars) {
  ulong first = 0;
  while (first < str.length() && chars.find(str[first]) != rstl::string::npos) {
    ++first;
  }
  ulong last = str.length();
  while (last > first && chars.find(str[last - 1]) != rstl::string::npos) {
    --last;
  }
  return str.substr(first, last - first);
}

rstl::string CStringExtras::TrimQuotes(const rstl::string& str, char quote, char escape) {
  rstl::string out;
  out.reserve(str.length());
  enum { kBefore, kInside, kEscape } state = kBefore;
  const ulong length = str.length();
  for (ulong i = 0; i < length; ++i) {
    const char c = str[i];
    switch (state) {
    case kBefore:
      if (CCharExtras::Is(c, CCharExtras::kCF_Space)) {
        break;
      }
      if (c != quote) {
        return str;
      }
      state = kInside;
      break;
    case kInside:
      if (c == escape) {
        state = kEscape;
      } else if (c == quote) {
        return out;
      } else {
        out += c;
      }
      break;
    case kEscape:
      // Nothing goes back to kInside: a text with an escape never ends and comes back whole.
      switch (c) {
      case 'b':
        out += '\b';
        break;
      case 'f':
        out += '\f';
        break;
      case 'n':
        out += '\n';
        break;
      case 't':
        out += '\t';
        break;
      default:
        out += c;
        break;
      }
      break;
    }
  }
  return str;
}

rstl::string
CStringExtras::ConcatenateStrings(const std::initializer_list< rstl::string >& strings) {
  return ConcatenateStrings< const rstl::string*, rstl::string >(strings.begin(), strings.end());
}

void CStringExtras::SPrintf(const char* format, const __builtin_va_list& args, rstl::string& out) {
#if defined(__x86_64__)  // (an array there: no assignment)
  __builtin_va_list copy;
  __builtin_va_copy(copy, const_cast< __builtin_va_list& >(args));
#else
  __builtin_va_list copy = args;
#endif
  if (CMemory::HasAllocator()) {
    const int length = vsnprintf(nullptr, 0, format, copy);
    out.clear();
    if (length >= 0) {
      out.assign(uint(length), '\0');
#if defined(__x86_64__)
      __builtin_va_end(copy);
      __builtin_va_copy(copy, const_cast< __builtin_va_list& >(args));
#else
      copy = args;
#endif
      vsnprintf(out.nc_data(), uint(length) + 1, format, copy);
    }
  } else {
    out = rstl::string_l(CBasics::StringizeV(format, copy));
  }
}

rstl::string CStringExtras::SPrintf(const char* format, ...) {
  rstl::string out;
  __builtin_va_list args;
  __builtin_va_start(args, format);
  SPrintf(format, args, out);
  __builtin_va_end(args);
  return out;
}

CInputStream& CStringExtras::SkipString(CInputStream& in) {
  while (in.ReadInt8() != '\0') {
  }
  return in;
}

bool CStringExtras::BeginsWith(const rstl::string& str, const rstl::string& start) {
  return str.length() >= start.length() && str.compare(0, start.length(), start) == 0;
}

bool CStringExtras::BeginsWithCaseInsensitive(const rstl::string& str, const rstl::string& start) {
  return str.length() >= start.length() && EquateUpper(str.data(), start.data(), start.length());
}

bool CStringExtras::EndsWith(const rstl::string& str, const rstl::string& end) {
  return str.length() >= end.length() &&
         str.compare(str.length() - end.length(), rstl::string::npos, end) == 0;
}

bool CStringExtras::EndsWithCaseInsensitive(const rstl::string& str, const rstl::string& end) {
  return str.length() >= end.length() &&
         EquateUpper(str.data() + str.length() - end.length(), end.data(), end.length());
}

rstl::string CStringExtras::ReadLine(const char*& text, ulong& pos, ulong length, char comment) {
  rstl::string line;
  line.reserve(8);
  do {
    line = "";
    while (pos < length && *text != '\0' && *text != '\n' && *text != '\r') {
      line += *text;
      ++text;
      ++pos;
    }
    while (pos < length && (*text == '\n' || *text == '\r')) {
      ++text;
      ++pos;
    }
  } while (line.length() != 0 && line[0] == comment);
  return line;
}
