#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Enemies/CMetroidPrimeMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CHealthInfoMP1;
class CMetroidPrimeDataMP1;
class CTransform4f;
class CVector3f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CMetroidPrimeRelayMP1 : public CEntityMP1 {
public:
  CMetroidPrimeRelayMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale,
                        const CMetroidPrimeDataMP1& data, float f1, float f2, float f3, int i1, bool b, int i2,
                        const CHealthInfoMP1& health1, const CHealthInfoMP1& health2, const rstl::string& name, int i3,
                        int i4,
                        const rstl::reserved_vector< CMetroidPrimeMP1::CMetroidPrimeAttackWeights, 4 >& weights);
  ~CMetroidPrimeRelayMP1() override;

private:
  char x20_[0x1580];
};
CHECK_SIZEOF(CMetroidPrimeRelayMP1, 0x15a0);
