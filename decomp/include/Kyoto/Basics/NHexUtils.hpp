#pragma once

#include "rstl/string.hpp"
#include "types.h"

// Numbers of 64 bits and more as hexadecimal text. An array's first number is its lowest.
namespace NHexUtils {
// 0xff for anything that isn't a digit.
uchar get_hex_digit_value_from_char(char c);
// Digit 0 is the lowest.
uchar get_hex_digit_value_from_uint64(ulong value, ulong digit);
// Without leading zeros, but at least 1.
ulong find_hex_digit_count(ulong value);
ulong find_hex_value_count_from_uint64_array(const ulong* values, ulong count);

void append_hex_string_from_uint64_skip_leading_zeros(rstl::string& str, ulong value);
void append_hex_string_from_uint64_keep_leading_zeros(rstl::string& str, ulong value);
rstl::string build_hex_string_from_uint64(const rstl::string& prefix, ulong value);
rstl::string build_hex_string_from_uint64_array(const rstl::string& prefix, const ulong* values,
                                                ulong count);

// False when there is something else in the text or it is too long. The result is spoiled then.
bool assign_uint64_from_hex_string(ulong& value, const rstl::string& str);
bool assign_uint64_array_from_hex_string(ulong* values, ulong count, const rstl::string& str);
} // namespace NHexUtils
