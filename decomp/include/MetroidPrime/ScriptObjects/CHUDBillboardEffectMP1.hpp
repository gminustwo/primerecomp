#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CEffectMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CElectricDescription;
class CGenDescription;
class CParticleElectric2Description;

// An effect right in front of the visor.
class CHUDBillboardEffectMP1 : public CEffectMP1 {
public:
  enum EScaleType { kST_Unknown0, kST_Unknown1 }; // 1: in units of the visor's size

  CHUDBillboardEffectMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                         const rstl::optional_object< TToken< CGenDescription > >& particle,
                         const rstl::optional_object< TToken< CElectricDescription > >& electric,
                         const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2,
                         const CColor4f& color, const CVector3f& scale, const CVector3f& translation,
                         EScaleType scaleType);
  ~CHUDBillboardEffectMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

  // A new one in the current area, or one more particle for the electric effect that is on already.
  static TUniqueId CreateHUDBillboardEffect(
      CStateManager& mgr, const rstl::optional_object< TToken< CGenDescription > >& particle,
      const rstl::optional_object< TToken< CElectricDescription > >& electric,
      const rstl::optional_object< TToken< CParticleElectric2Description > >& electric2, const CColor4f& color,
      EScaleType scaleType);
  static CVector3f GetHUDVisorScale(const CStateManager& mgr);
  static float GetHUDVisorOffset(const CStateManager& mgr);
  static float GetGeneratorScalar(); // fewer particles when there are many effects
  void RemoveFromVisorEffectManager(CStateManager& mgr);

  // The game inlines these; the names of the last two are guesses.
  inline CParticleGen* GetParticleGen() const { return mGenerator.get(); }
  inline bool IsElementGen() const { return mIsElementGen; }
  inline void SetRunIndefinitely(bool run) { mRunIndefinitely = run; }
  inline bool IsCostly() const { return mIsCostly; }
  inline void SetManagedEffectType(int type) { mManagedEffectType = type; }

private:
  static int sNumSystemsActive;
  static int sNumIndSystemsActive; // the ones that bend what is behind them

  rstl::single_ptr< CParticleGen > mGenerator;
  CVector3f mTranslation;
  CVector3f mLocalScale;
  bool mRenderAsParticleGen : 1;
  bool mEnableRender : 1;
  bool mIsElementGen : 1;
  bool mRunIndefinitely : 1;
  bool mIsCostly : 1; // guess: the picture's resolution goes down for it
  float mTimeoutTimer;
  CModelFlagsMPT mModelFlags;
  int mManagedEffectType; // CVisorEffectManagerMP1::EManagedEffectType

  friend struct SHUDBillboardEffectMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SHUDBillboardEffectMP1Layout {
  CHECK_OFFSETOF(CHUDBillboardEffectMP1, mGenerator, 0x220);
  CHECK_OFFSETOF(CHUDBillboardEffectMP1, mLocalScale, 0x234);
  CHECK_OFFSETOF(CHUDBillboardEffectMP1, mTimeoutTimer, 0x244);
  CHECK_OFFSETOF(CHUDBillboardEffectMP1, mModelFlags, 0x248);
  CHECK_OFFSETOF(CHUDBillboardEffectMP1, mManagedEffectType, 0x268);
};
#pragma clang diagnostic pop
