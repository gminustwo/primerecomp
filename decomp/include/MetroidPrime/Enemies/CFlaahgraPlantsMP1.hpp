#pragma once
#include "Collision/COBBox.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"

class CGenDescription;

// The poisonous plants that grow where Flaahgra strikes the ground.
class CFlaahgraPlantsMP1 : public CActorMP1 {
public:
  CFlaahgraPlantsMP1(CStateManager& mgr, const CEntityInfoMP1& info, TToken< CGenDescription > desc,
                     const CActorParametersMP1& actParms, TUniqueId owner, const CTransform4f& xf,
                     const CDamageInfoMP1& damage, const CVector3f& extents);
  ~CFlaahgraPlantsMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Touch(CActorMP1& act, CStateManager& mgr) override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  rstl::auto_ptr< CElementGen > mElementGen;
  TUniqueId mOwnerId;
  CDamageInfoMP1 mDamageInfo;
  rstl::optional_object< CAABox > mAABox;
  float mLastDt;
  COBBox mOBBox;
  TUniqueId mCollisionActor;
};
CHECK_SIZEOF(CFlaahgraPlantsMP1, 0x300);
