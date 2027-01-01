#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Evaluates one variable and puts the result in its place.
class CAdditionalEval {
public:
  enum EAddOp {
    kAO_CopySharedPtrData, // of a transform system; the name is a guess
    kAO_DefinedVar
  };

  virtual ~CAdditionalEval() = default;
  virtual bool Evaluate(const NEvaluator::CVarContext& ctx, int frame, float* vars) = 0; // guess

  inline IElement* GetElement() const { return mElement; }

protected:
  inline CAdditionalEval(IElement* element, int place, EAddOp op)
  : mPlace(place), mElement(element), mOp(op) {}

  int mPlace; // the names of the members are guesses
  IElement* mElement;
  EAddOp mOp;
};
CHECK_SIZEOF(CAdditionalEval, 0x20);

// All variables of one context: some get their value at the start only, the others with each step.
class CAddVarSystem : public IElement {
public:
  CAddVarSystem(int initCount, int updateCount, CAdditionalEval* evals, int varCount);
  ~CAddVarSystem() override;

  void GatherInputs() override;
  bool ClearCompile() override;

  void Init(const NEvaluator::CVarContext& ctx, float* vars) const;
  void _Init_Particle(const NEvaluator::CVarContext& ctx, int frame, float* vars) const;
  void _Init_Component(const NEvaluator::CVarContext& ctx, int frame, float* vars) const;
  void _Init_SubParticle(const NEvaluator::CVarContext& ctx, int frame, float* vars) const;
  void Update(const NEvaluator::CVarContext& ctx, float* vars) const;
  void _Update_Particle(const NEvaluator::CVarContext& ctx, int frame, float* vars) const;
  void _Update_Component(const NEvaluator::CVarContext& ctx, int frame, float* vars) const;
  void _Update_SubParticle(const NEvaluator::CVarContext& ctx, int frame, float* vars) const;
  void HACK_ForceUpdateSysAndEmitter(const NEvaluator::CVarContext& ctx, float* vars) const;

  inline int GetVarCount() const { return mVarCount; }
  inline bool HasUpdates() const { return mUpdateCount != 0; } // guess

private:
  CAdditionalEval* mInitEvals; // the updates' follow
  CAdditionalEval* mUpdateEvals;
  short mInitCount;
  short mUpdateCount;
  int mVarCount; // in floats
};
CHECK_SIZEOF(CAddVarSystem, 0x30);
