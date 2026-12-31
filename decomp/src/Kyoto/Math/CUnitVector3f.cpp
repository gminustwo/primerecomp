#include "Kyoto/Math/CUnitVector3f.hpp"

CUnitVector3f::CUnitVector3f(const CVector3f& v) : CVector3f(v.AsNormalizedOrZero()) {}
