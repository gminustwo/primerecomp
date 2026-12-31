#include "Kyoto/Basics/NHexUtils.hpp"

namespace NHexUtils {

static const char skDigits[] = "0123456789ABCDEF";

uchar get_hex_digit_value_from_char(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }
  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }
  return 0xff;
}

uchar get_hex_digit_value_from_uint64(ulong value, ulong digit) { return value >> digit * 4 & 15; }

ulong find_hex_digit_count(ulong value) {
  for (ulong count = 16; count != 0; --count) {
    if (get_hex_digit_value_from_uint64(value, count - 1) != 0) {
      return count;
    }
  }
  return 1;
}

void append_hex_string_from_uint64_skip_leading_zeros(rstl::string& str, ulong value) {
  for (ulong i = find_hex_digit_count(value); i != 0; --i) {
    str += skDigits[get_hex_digit_value_from_uint64(value, i - 1)];
  }
}

void append_hex_string_from_uint64_keep_leading_zeros(rstl::string& str, ulong value) {
  for (ulong i = 16; i != 0; --i) {
    str += skDigits[get_hex_digit_value_from_uint64(value, i - 1)];
  }
}

rstl::string build_hex_string_from_uint64(const rstl::string& prefix, ulong value) {
  rstl::string str;
  str.reserve(prefix.length() + 16);
  str += prefix;
  append_hex_string_from_uint64_skip_leading_zeros(str, value);
  return str;
}

ulong find_hex_value_count_from_uint64_array(const ulong* values, ulong count) {
  for (; count != 0; --count) {
    if (values[count - 1] != 0) {
      return count;
    }
  }
  return 1;
}

rstl::string build_hex_string_from_uint64_array(const rstl::string& prefix, const ulong* values,
                                                ulong count) {
  ulong i = find_hex_value_count_from_uint64_array(values, count);
  rstl::string str;
  str.reserve(prefix.length() + i * 16);
  str += prefix;
  append_hex_string_from_uint64_skip_leading_zeros(str, values[--i]);
  while (i != 0) {
    append_hex_string_from_uint64_keep_leading_zeros(str, values[--i]);
  }
  return str;
}

bool assign_uint64_from_hex_string(ulong& value, const rstl::string& str) {
  if (str.length() == 0 || str.length() > 16) {
    return false;
  }
  value = 0;
  const ulong length = str.length();
  for (ulong i = 0; i < length; ++i) {
    const uchar digit = get_hex_digit_value_from_char(str[i]);
    if (digit > 15) {
      return false;
    }
    value = value << 4 | digit;
  }
  return true;
}

bool assign_uint64_array_from_hex_string(ulong* values, ulong count, const rstl::string& str) {
  const ulong used = (str.length() + 15) / 16;
  if (str.length() == 0 || used > count) {
    return false;
  }
  for (ulong i = used; i < count; ++i) {
    values[i] = 0;
  }
  ulong left = (str.length() - 1) % 16; // digits after this one in the same number
  ulong at = used - 1;
  values[at] = 0;
  const ulong length = str.length();
  for (ulong i = 0; i < length; ++i) {
    const uchar digit = get_hex_digit_value_from_char(str[i]);
    if (digit > 15) {
      return false;
    }
    values[at] = values[at] << 4 | digit;
    if (left != 0) {
      --left;
    } else if (at == 0) {
      break;
    } else {
      values[--at] = 0;
      left = 15;
    }
  }
  return true;
}

} // namespace NHexUtils
