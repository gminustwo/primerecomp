#pragma once

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
struct SLdrElitePirateMP1;
struct SLdrOmegaPirateMP1;

// Only its size, how it is made and what has to go with it are known here.
class CElitePirateDataMP1 {
public:
  explicit CElitePirateDataMP1(const SLdrElitePirateMP1& properties);
  explicit CElitePirateDataMP1(const SLdrOmegaPirateMP1& properties);

private:
  char x0_[0x40];
  CActorParametersMP1 mGrenadeLauncherActor; // the names are guesses
  CAnimationParametersMP1 mGrenadeLauncherAnimation;
  char x130_[0x158];
};
CHECK_SIZEOF(CElitePirateDataMP1, 0x288);

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CElitePirateMP1 : public CEntityMP1 {
public:
  CElitePirateMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                  const CPatternedInfoMP1& patterned, const CActorParametersMP1& actor,
                  const CElitePirateDataMP1& data);
  ~CElitePirateMP1() override;

private:
  char x20_[0xde0];
};
CHECK_SIZEOF(CElitePirateMP1, 0xe00);
