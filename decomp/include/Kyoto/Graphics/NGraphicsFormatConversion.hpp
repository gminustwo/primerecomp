#pragma once

#include "rstl/optional_object.hpp"
#include "types.h"

class CVector3f;

// Numbers in the formats a graphics card reads. Those of 11 and 10 bits have no sign.
namespace NGraphicsFormatConversion {
uchar convert_float32_to_r8_unorm(float value);
ushort convert_float32_to_r16_unorm(float value);
float convert_r8_unorm_to_float32(uchar value);

float get_float16_max_range();
float get_float11_max_range();
float get_float10_max_range();

// The nearest there is: a number too small becomes 0, one too large for 11 or 10 bits the largest.
uint convert_float32_to_float16(float value);
uint convert_float32_to_float11(float value);
uint convert_float32_to_float10(float value);
// Nothing if it's out of range.
rstl::optional_object< ushort > try_convert_float32_to_float16(float value);
rstl::optional_object< ushort > try_convert_float32_to_float11(float value);
rstl::optional_object< ushort > try_convert_float32_to_float10(float value);

// Nothing if it's infinite or no number.
rstl::optional_object< float > try_convert_float10_to_float32(uint value);
rstl::optional_object< float > try_convert_float11_to_float32(uint value);
rstl::optional_object< float > try_convert_float16_to_float32(uint value);
float convert_float16_to_float32(uint value);
float convert_float10_to_float32(uint value);
float convert_float11_to_float32(uint value);

// Three numbers in 32 bits, the last with 10.
rstl::optional_object< CVector3f, false > try_convert_float11_11_10_to_vector3f(uint value);
CVector3f convert_float11_11_10_to_vector3f(uint value);
uint convert_vector3f_to_float11_11_10(const CVector3f& value);

// How far the next number of 16 bits is.
float get_maximum_float16_quantization_error_from_float32(float value);
} // namespace NGraphicsFormatConversion
