#include "Kyoto/Animation/CAnimTime.hpp"

const double CAnimTime::skNativeAnimRate = 600.0;
const double CAnimTime::skNativeAnimRateInv = 1.0 / 60.0 / 10.0;
const double CAnimTime::skNativeRate_60 = 60.0;
const double CAnimTime::skNativeRateInv_60 = 1.0 / 60.0;
const double CAnimTime::skAnimTimeToSeconds = 1.0 / 60.0 / 10.0; // not quite 1 / 600
const double CAnimTime::skNativePrecision = 1024.0;
const double CAnimTime::skNativePrecisionInv = 1.0 / 1024.0;
const double CAnimTime::skInternalAnimPrecision = 65536.0;
const double CAnimTime::skInternalAnimPrecisionInv = 1.0 / 65536.0;
const double CAnimTime::skMinTimeIncrement = 1.0 / 1024.0;
const double CAnimTime::skRatePrecision = 64.0;
const double CAnimTime::skRatePrecisionInv = 1.0 / 64.0;
const double CAnimTime::skNativePrecisionScale = 600.0 * 1024.0;
const double CAnimTime::skNativePrecisionScale_60 = 60.0 * 1024.0;
const double CAnimTime::skSecondsPrecision = 60000.0;
const double CAnimTime::skSecondsPrecisionInv = 1.0 / 60000.0;
const double CAnimTime::skNativeToUpdatePrecision = 10.0;
const double CAnimTime::skUpdate60PrecisionInv = 0.01;
const double CAnimTime::skUpdate50PrecisionInv = 1.0 / 120.0;
const double CAnimTime::skNativeTickInv = 0.1;
const float CAnimTime::skMaxAnimSourceFrameRate = 120.0f;
