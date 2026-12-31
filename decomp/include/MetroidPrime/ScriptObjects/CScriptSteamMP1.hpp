#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Steam on the visor of a player who is in a box. New: the steam is a particle effect that comes from the
// linked objects; its settings' names are unknown.
class CScriptSteamMP1 : public CScriptTriggerMP1 {
public:
  CScriptSteamMP1(const CEntityInfoMP1& info, const CVector3f& pos, const CAABox& bounds,
                  const CDamageInfoMP1& damage, const CVector3f& forceField, uint triggerFlags,
                  const CColor4f& color, const CObjectId& particle, const CMayaSpline& spline1, float f1, float f2,
                  NScriptMsg::EScriptLink sources, const CObjectId& texture, float strength, float fadeInTime,
                  float fadeOutTime, float maxDistance, const CMayaSpline& spline2, float f3, float f4, float f5,
                  bool b1, bool b2);
  ~CScriptSteamMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  CVector3f GetAveragedSteamSourcePos(const CStateManager& mgr, uint sourceCount) const;
  CVector3f GetSteamDirectionCameraSpace(const CStateManager& mgr, const CVector3f& pos) const;

  inline const rstl::optional_object< TLockedToken< CGenDescription > >& GetParticle() const { return mParticle; }

private:
  CColor4f mColor;
  CObjectId mParticleId;
  CMayaSpline x290_; // by the distance from the eyes, as the next one
  float x2c8_;
  float x2cc_;
  CMayaSpline x2d0_;
  float x308_;
  float x30c_;
  float x310_;
  NScriptMsg::EScriptLink mSources;
  bool x318_;
  bool x319_;
  // From here on the GameCube game's settings, not used any more.
  CObjectId mTexture;
  float mStrength;
  float mAlphaInDur;
  float mAlphaOutDur;
  float mMaxDist;
  float mOOMaxDist;

  rstl::optional_object< TLockedToken< CGenDescription > > mParticle;
};
CHECK_SIZEOF(CScriptSteamMP1, 0x380);
