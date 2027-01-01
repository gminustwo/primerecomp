#include "GuiSys/CAuiEnergyBarT01.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiFrameSceneNodeProxy.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

CGuiWidget* CAuiEnergyBarT01::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CAuiEnergyBarT01(in, frame);
}

void CAuiEnergyBarT01::PutTo(COutputStream& out, uint meshIndex) { out.WriteUint32(meshIndex); }

CAuiEnergyBarT01::CAuiEnergyBarT01(CInputStream& in, CGuiFrame* frame)
: CGuiWidget(in, frame)
, mMeshIndex(in.ReadUint32())
, mEmptyColor(1.f, 1.f, 1.f, 1.f)
, mFillColor(1.f, 1.f, 1.f, 1.f)
, mShadowColor(1.f, 1.f, 1.f, 1.f)
, mTesselation(1.f)
, mMaxEnergy(0.f)
, mFilledSpeed(1000.f)
, mShadowSpeed(1000.f)
, mShadowDrainDelay(0.f)
, mAlwaysResetDelayTimer(false)
, mWrapping(false)
, mSetEnergy(0.f)
, mFilledEnergy(0.f)
, mShadowEnergy(0.f)
, mShadowDrainDelayTimer(0.f) {}

CAuiEnergyBarT01::~CAuiEnergyBarT01() {}

void CAuiEnergyBarT01::Update(float dt) {
  if (mShadowDrainDelayTimer > 0.f) {
    mShadowDrainDelayTimer = CMath::FastMax(mShadowDrainDelayTimer - dt, 0.f);
  }

  if (mFilledEnergy < mSetEnergy) {
    if (mWrapping) {
      mFilledEnergy -= dt * mFilledSpeed;
      if (mFilledEnergy < 0.f) {
        mFilledEnergy = rstl::max_val(mFilledEnergy + mMaxEnergy, mSetEnergy);
        mWrapping = false;
        mShadowEnergy = mMaxEnergy;
      }
    } else {
      mFilledEnergy = rstl::min_val(mFilledEnergy + dt * mFilledSpeed, mSetEnergy);
    }
  } else if (mFilledEnergy > mSetEnergy) {
    if (mWrapping) {
      mFilledEnergy += dt * mFilledSpeed;
      if (mFilledEnergy > mMaxEnergy) {
        mFilledEnergy = rstl::min_val(mFilledEnergy - mMaxEnergy, mSetEnergy);
        mWrapping = false;
        mShadowEnergy = mFilledEnergy;
      }
    } else {
      mFilledEnergy = rstl::max_val(mFilledEnergy - dt * mFilledSpeed, mSetEnergy);
    }
  }

  if (mShadowEnergy < mFilledEnergy) {
    mShadowEnergy = mFilledEnergy;
  } else if (mShadowEnergy > mFilledEnergy && mShadowDrainDelayTimer == 0.f) {
    mShadowEnergy = rstl::max_val(mShadowEnergy - dt * mShadowSpeed, mFilledEnergy);
  }

  CGuiWidget::Update(dt);
}

void CAuiEnergyBarT01::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                            const CGuiWidgetDrawParms& parms) const {
  if (frame.GetSceneNodeProxy() == nullptr || !GetIsVisible() || mMaxEnergy <= 0.f) {
    return;
  }
  const CColor4f color = GetDrawColor(parms);
  const float filled = mFilledEnergy / mMaxEnergy;
  const float shadow = mShadowEnergy / mMaxEnergy;
  frame.GetSceneNodeProxy()->QueueRenderEnergyBar_Unsorted(
      state, mMeshIndex, GetWorldTransform(), filled, shadow,
      CColor4f::Modulate(color, mFillColor), CColor4f::Modulate(color, mShadowColor),
      CColor4f::Modulate(color, mEmptyColor), GetIsBackfaceCullingOn(),
      SDepthModeState(kDM_Test), SBlendModeState(kBM_Additive));
}

void CAuiEnergyBarT01::SetFillShadowEmptyColors(const CColor4f& fill, const CColor4f& shadow,
                                                const CColor4f& empty) {
  mFillColor = fill;
  mShadowColor = shadow;
  mEmptyColor = empty;
}

void CAuiEnergyBarT01::SetFillColor(const CColor4f& color) { mFillColor = color; }

void CAuiEnergyBarT01::SetTesselation(float tesselation) { mTesselation = tesselation; }

void CAuiEnergyBarT01::SetMaxEnergy(float energy) {
  mMaxEnergy = energy;
  mSetEnergy = rstl::min_val(mMaxEnergy, mSetEnergy);
  mFilledEnergy = rstl::min_val(mMaxEnergy, mFilledEnergy);
  mShadowEnergy = rstl::min_val(mMaxEnergy, mShadowEnergy);
}

void CAuiEnergyBarT01::SetCurrEnergy(float energy, ELagDirection direction) {
  const float clamped = CMath::Clamp(0.f, energy, mMaxEnergy);
  if (clamped == mSetEnergy) {
    return;
  }
  if (mAlwaysResetDelayTimer || mFilledEnergy == mShadowEnergy) {
    mShadowDrainDelayTimer = mShadowDrainDelay;
  }
  mWrapping = direction == kLD_Wrapped;
  mSetEnergy = clamped;
  if (direction == kLD_Instant) {
    mFilledEnergy = clamped;
  }
}

float CAuiEnergyBarT01::GetLaggedFraction() const {
  return mMaxEnergy != 0.f ? mFilledEnergy / mMaxEnergy : 0.f;
}

float CAuiEnergyBarT01::GetActualFraction() const {
  return mMaxEnergy != 0.f ? mSetEnergy / mMaxEnergy : 0.f;
}

CGuiWidget::EWidgetType CAuiEnergyBarT01::GetWidgetType() const { return kWT_EnergyBar; }
