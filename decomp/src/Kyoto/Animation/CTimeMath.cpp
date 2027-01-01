#include "Kyoto/Animation/CTimeMath.hpp"

#include "Kyoto/Animation/CTime32.hpp"

const float CTimeMath::skNativeRate32 = 60.f;
const float CTimeMath::skNativePrecisionIntInv32 = 1.f / 1024.f;
const float CTimeMath::skNativePrecisionScale32 = 61440.f;
const float CTimeMath::skNativePrecisionInt32 = 1024.f;
const float CTimeMath::skNativeRateInv32 = 1.f / 60.f;
const double CTimeMath::skNativeRate64 = 60.0;
const double CTimeMath::skNativePrecisionIntInv64 = 1.0 / 1024.0;
const double CTimeMath::skNativePrecisionScale64 = 61440.0;
const double CTimeMath::skNativePrecisionInt64 = 1024.0;
const double CTimeMath::skNativeRateInv64 = 1.0 / 60.0;
const float CTimeMath::skEventStreamPrecisionIntInv32 = 0.125f;
const float CTimeMath::skEventStreamPrecisionInt32 = 8.f;
const float CTimeMath::skMaxAnimRateNative = 2.f;
const float CTimeMath::skMinAnimRateNative = 0.25f;
const float CTimeMath::skMinAnimRateNativeInv = 4.f;
const float CTimeMath::skMaxAnimRateNativeInv = 0.5f;

constexpr CTime32 CTime32::sInvalid(kTT_Invalid, 0.f);
constexpr CTime32 CTime32::sInfinite(kTT_Infinite, 3.4028235e38f);

constexpr CTime64 CTime64::sInvalid(kTT_Invalid, 0.0);
constexpr CTime64 CTime64::sInfinite(kTT_Infinite, 3.4028234663852886e38);
