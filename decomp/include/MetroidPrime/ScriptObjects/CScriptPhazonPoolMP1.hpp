#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "rstl/list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CElementGen;
class CModelDataMP1;
class CModelFlagsMPT;
class CObjectId;

class CScriptPhazonPoolMP1 : public CScriptTriggerMP1 {
public:
  enum EPhazonType { kPT_Unknown0 }; // its values are not known yet

  CScriptPhazonPoolMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale,
                       const CObjectId& model1, const CObjectId& model2, const CObjectId& particle1,
                       const CObjectId& particle2, EPhazonType type, const CDamageInfoMP1& damageInfo,
                       const CVector3f& orientedForce, uint triggerFlags, float amount, float inhabitantDrain,
                       float respawnTime, bool drainAndDie, float drainDelay);
  ~CScriptPhazonPoolMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

private:
  enum EState { kS_Off, kS_Appearing, kS_Active, kS_Waiting };
  typedef rstl::list< rstl::pair< TUniqueId, bool > > TPoolInhabitants;

  void RenderGroundConforming(const CStateManager& mgr, const CTransform4f& xf, CModelFlagsMPT flags) const;
  void RenderNormal(const CStateManager& mgr, const CTransform4f& xf, CModelFlagsMPT flags) const;
  void ResetParams(CStateManager& mgr);
  void UpdatePoolInhabitants(CStateManager& mgr);
  void EnablePoolFx(bool enable);
  void RemoveInhabitants(CStateManager& mgr);

  // Its size where it is now, without the part of the alpha for its appearance.
  inline CVector3f GetCurrentScale() const { return (mState == kS_Appearing ? mAlpha : 1.f) * mScale; }

  NEffectUtils::SExternalDataHelper mExternalData;
  TPoolInhabitants mPoolInhabitants;
  rstl::single_ptr< CModelDataMP1 > mBoundsModel; // the outer one in the GameCube game
  rstl::single_ptr< CModelDataMP1 > mModel;
  rstl::single_ptr< CElementGen > mElementGen1;
  rstl::single_ptr< CElementGen > mElementGen2; // while it appears
  CAABox mModelBounds;
  CVector3f mScale;
  float mFullAmount;
  float mAmount;
  float mAlpha;
  float mRotY;
  float mRotZ;
  float mRotSpeedY;
  float mRotSpeedZ;
  float mAlphaSpeed;
  float mInhabitantDrain;
  float mDrainDelay;
  float mDrainTimer;
  float mRespawnTime;
  float mDrainers; // since the last frame
  float mRespawnTimer;
  float mAppearTimer;
  EPhazonType mType;
  EState mState;
  bool mDrainAndDie : 1;
  bool mClosed : 1;
  rstl::optional_object< CToken > mHeightTexture; // of the ground, when the room has one

  friend struct SScriptPhazonPoolMP1Layout;
};
struct SScriptPhazonPoolMP1Layout {
  CHECK_OFFSETOF(CScriptPhazonPoolMP1, mExternalData, 0x270);
  CHECK_OFFSETOF(CScriptPhazonPoolMP1, mPoolInhabitants, 0x2a8);
  CHECK_OFFSETOF(CScriptPhazonPoolMP1, mBoundsModel, 0x2d0);
  CHECK_OFFSETOF(CScriptPhazonPoolMP1, mModelBounds, 0x2f0);
  CHECK_OFFSETOF(CScriptPhazonPoolMP1, mType, 0x350);
  CHECK_OFFSETOF(CScriptPhazonPoolMP1, mHeightTexture, 0x35c);
};
CHECK_SIZEOF(CScriptPhazonPoolMP1, 0x380);
