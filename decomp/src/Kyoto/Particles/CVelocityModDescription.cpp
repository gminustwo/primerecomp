#include "Kyoto/Particles/CVelocityModDescription.hpp"

#include "Kyoto/Particles/CParticleVelocity.hpp"

CVelocityModDescription::CVelocityModDescription()
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_VelocityModDescription)
, x18_(0)
, mModifiers{}
, mSpaces{}
, mCount(0)
, mIsEnabled(false)
, x48_1_(false) {}

CVelocityModDescription::~CVelocityModDescription() { Clear(); }

void CVelocityModDescription::Clear() {
  IElement::Clear();
  for (int i = 0; i < kMaxModifiers; ++i) {
    delete mModifiers[i];
    mModifiers[i] = nullptr;
    mSpaces[i] = 0;
  }
}

void CVelocityModDescription::GatherInputs() {
  AddInputs(rstl::memory_array< IElement* const >(mModifiers, mCount));
  IElement::GatherInputs();
}

bool CVelocityModDescription::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, mModifiers, mCount);
}

void CVelocityModDescription::FinalizeRef(CBuildContext& ctx) {
  if (mIsEnabled) {
    IElement::FinalizeRef(ctx);
  }
}

void CVelocityModDescription::Fixup() {
  if (!mIsEnabled) {
    return;
  }
  mCount = 0;
  for (int i = 0; i < kMaxModifiers; ++i) {
    if (mModifiers[i] != nullptr) {
      mModifiers[mCount] = mModifiers[i];
      mSpaces[mCount] = mSpaces[i];
      ++mCount;
    }
  }
  for (int i = mCount; i < kMaxModifiers; ++i) {
    mModifiers[i] = nullptr;
    mSpaces[i] = 0;
  }
}

CParticleVelocity* CVelocityModDescription::BuildInfo(CBuildContext& ctx) const {
  return mIsEnabled ? CParticleVelocity::Compile(*this, ctx) : nullptr;
}
