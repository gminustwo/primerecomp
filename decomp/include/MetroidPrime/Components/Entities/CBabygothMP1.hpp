#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
struct SLdrBabygothMP1;

// Only its size and how it is made are known here.
class CBabygothDataMP1 {
public:
  explicit CBabygothDataMP1(const SLdrBabygothMP1& properties);

private:
  char x0_[0x2c8];
};
CHECK_SIZEOF(CBabygothDataMP1, 0x2c8);

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CBabygothMP1 : public CEntityMP1 {
public:
  CBabygothMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
               const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor,
               const CBabygothDataMP1& data);
  ~CBabygothMP1() override;

private:
  char x20_[0x10e0];
};
CHECK_SIZEOF(CBabygothMP1, 0x1100);
