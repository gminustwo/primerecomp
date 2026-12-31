#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "rstl/list.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CFlameThrowerMP1;
class CWeaponDescription;

// A machine that throws flames from places of its model when its animation says so.
class CScriptContraptionMP1 : public CScriptActorMP1 {
public:
  CScriptContraptionMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                        const CAABox& box, const CMaterialListMP1& materials, float mass, float zMomentum,
                        const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                        const CActorParametersMP1& actor, CObjectId flameFxId, CObjectId flameFx2Id,
                        CDamageInfoMP1 damage);
  ~CScriptContraptionMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type, float dt) override;

private:
  struct SFlameThrower {
    inline SFlameThrower(TUniqueId id, const rstl::string& name) : mId(id), mName(name), x20_(false) {}

    TUniqueId mId;
    rstl::string mName; // of the place on the model
    bool x20_;
  };

  CFlameThrowerMP1* CreateFlameThrower(const rstl::string& name, CStateManager& mgr);
  // New: something for the targeting reticle to hold on to, which shots only see for a moment after a touch.
  void SetupReticleCollision(CStateManager& mgr);
  void UpdateReticleCollision(float dt, CStateManager& mgr);
  void ResetFlames(CStateManager& mgr);

  rstl::list< SFlameThrower > mFlames;
  TToken< CWeaponDescription > mFlameThrowerDesc;
  CObjectId mFlameFxId;
  CObjectId mFlameFx2Id; // the names are guesses, also of the next ones
  CDamageInfoMP1 mDamage;
  TUniqueId mReticleActor;
  float mReticleTimer;

  friend struct SScriptContraptionMP1Layout;
};
CHECK_SIZEOF(CScriptContraptionMP1, 0x500);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptContraptionMP1Layout {
  CHECK_OFFSETOF(CScriptContraptionMP1, mFlames, 0x458);
  CHECK_OFFSETOF(CScriptContraptionMP1, mFlameThrowerDesc, 0x480);
  CHECK_OFFSETOF(CScriptContraptionMP1, mDamage, 0x4b0);
  CHECK_OFFSETOF(CScriptContraptionMP1, mReticleActor, 0x4e0);
};
#pragma clang diagnostic pop
