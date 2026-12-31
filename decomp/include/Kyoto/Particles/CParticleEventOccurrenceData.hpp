#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// How many times something happens at once: a number, an element or a variable of the effect.
class CParticleEventOccurrenceData {
public:
  CParticleEventOccurrenceData();
  CParticleEventOccurrenceData(CBuildContext& ctx, CInputStream& in);
  CParticleEventOccurrenceData(CParticleEventOccurrenceData&& other);
  ~CParticleEventOccurrenceData();

  void Init(CBuildContext& ctx, CInputStream& in);
  void Compile(CBuildContext& ctx);
  void FinalizeRef(CBuildContext& ctx);
  void ClearCompile();
  int GetNumInstances(const NEvaluator::CVarContext& ctx) const;

private:
  enum EKind : uchar { kK_Number, kK_Element, kK_Variable }; // the names are guesses

  int mCount;
  CElementTypeInt mElement;
  NEvaluator::SAddVarAddress mAddress;
  EKind mKind;
};
CHECK_SIZEOF(CParticleEventOccurrenceData, 0x18);
