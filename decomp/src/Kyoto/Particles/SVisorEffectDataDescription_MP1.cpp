#include "Kyoto/Particles/SVisorEffectDataDescription_MP1.hpp"

SVisorEffectDataDescription_MP1::SVisorEffectDataDescription_MP1()
: mOuterTint(nullptr), mInnerTint(nullptr), mTint(nullptr), mBloomScale(nullptr) {}

void SVisorEffectDataDescription_MP1::Delete() {
  mOuterTint.reset(nullptr);
  mInnerTint.reset(nullptr);
  mTint.reset(nullptr);
  mBloomScale.reset(nullptr);
}

void SVisorEffectDataDescription_MP1::FinalizeRef(CBuildContext& ctx) {
  if (mOuterTint.get() != nullptr) {
    mOuterTint->FinalizeRef(ctx);
  }
  if (mInnerTint.get() != nullptr) {
    mInnerTint->FinalizeRef(ctx);
  }
  if (mTint.get() != nullptr) {
    mTint->FinalizeRef(ctx);
  }
  if (mBloomScale.get() != nullptr) {
    mBloomScale->FinalizeRef(ctx);
  }
}

void SVisorEffectDataDescription_MP1::Compile() {
  mIsUsed = mOuterTint.get() != nullptr || mInnerTint.get() != nullptr || mTint.get() != nullptr ||
            mBloomScale.get() != nullptr || mSplatSize1.valid() || mSplatSize2.valid() ||
            mDuration.valid();
}
