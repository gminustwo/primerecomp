#pragma once

#include "GuiSys/CGuiWidget.hpp"
#include "types.h"

// A bar that fills over time. What is lost leaves a shadow for a while.
class CAuiEnergyBarT01 : public CGuiWidget {
public:
  // How the bar gets to a new value. The values' names are Prime 1's.
  enum ELagDirection { kLD_Normal, kLD_Wrapped, kLD_Instant };

  CAuiEnergyBarT01(CInputStream& in, CGuiFrame* frame);

  static CGuiWidget* Create(CInputStream& in, CGuiFrame* frame);
  static void PutTo(COutputStream& out, uint meshIndex);

  ~CAuiEnergyBarT01() override;
  void Update(float dt) override;
  EWidgetType GetWidgetType() const override;
  void Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
            const CGuiWidgetDrawParms& parms) const override;

  void SetFillShadowEmptyColors(const CColor4f& fill, const CColor4f& shadow,
                                const CColor4f& empty);
  void SetFillColor(const CColor4f& color);
  void SetTesselation(float tesselation);
  void SetMaxEnergy(float energy);
  void SetCurrEnergy(float energy, ELagDirection direction);
  float GetLaggedFraction() const;
  float GetActualFraction() const;

  inline float GetMaxEnergy() const { return mMaxEnergy; }
  inline float GetActualEnergy() const { return mSetEnergy; }
  inline float GetLaggedEnergy() const { return mFilledEnergy; }
  inline void SetFilledDrainSpeed(float speed) { mFilledSpeed = speed; }
  inline void SetShadowDrainSpeed(float speed) { mShadowSpeed = speed; }
  inline void SetShadowDrainDelay(float delay) { mShadowDrainDelay = delay; }
  inline void SetIsAlwaysResetTimer(bool reset) { mAlwaysResetDelayTimer = reset; }

private:
  uint mMeshIndex;
  CColor4f mEmptyColor;
  CColor4f mFillColor;
  CColor4f mShadowColor;
  float mTesselation;
  float mMaxEnergy;
  float mFilledSpeed;
  float mShadowSpeed;
  float mShadowDrainDelay;
  bool mAlwaysResetDelayTimer;
  bool mWrapping;
  float mSetEnergy;
  float mFilledEnergy;
  float mShadowEnergy;
  float mShadowDrainDelayTimer;
};
CHECK_SIZEOF(CAuiEnergyBarT01, 0x168);
