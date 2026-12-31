#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "types.h"

// An actor that is only particles.
class CEffectMP1 : public CActorMP1 {
public:
  CEffectMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf);
  ~CEffectMP1() override {}

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;

protected:
  NEffectUtils::SExternalDataHelper mParticleData;

  friend struct SEffectMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SEffectMP1Layout {
  CHECK_OFFSETOF(CEffectMP1, mParticleData, 0x1e8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CEffectMP1, 0x240);
