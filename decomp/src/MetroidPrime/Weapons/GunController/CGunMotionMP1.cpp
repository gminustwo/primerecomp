#include "MetroidPrime/Weapons/GunController/CGunMotionMP1.hpp"

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"

static const int skFidgetState = 0x57dbe1a6; // guess

CGunMotionMP1::CGunMotionMP1(CStateManager& mgr, IMP1EntityBaseGOC& owner, const CObjectId& ancsId,
                             const CVector3f& scale)
: mModelData(mgr, owner,
             CAnimResMPT(ancsId, CScale3f(scale), rstl::string_l(""), rstl::string_l("commonBasePosition"), false),
             CAnimDataMP1::kTM_Unknown2, CModelLightingDataMP1::Default())
, mGunController(mModelData)
, mAnimPlaying(false)
, x141_(false) {}

void CGunMotionMP1::LoadAnimations() {}

CGunMotionMP1::~CGunMotionMP1() {}

bool CGunMotionMP1::PlayPasAnim(SamusGun::EAnimationState state, CStateManager& mgr, CEntityMP1& entity, float angle,
                                bool bigStrike) {
  const CPASDatabase& pas = *static_cast< const CPASDatabase* >(mModelData.AnimationData()->GetRequiredActiveParamDataBase());
  int anim = -1;
  bool loop = true;
  switch (int(state)) {
  case SamusGun::kAS_Wander:
    anim = pas.FindBestAnimation(CPASAnimParmData(state), entity.Area()->Random(), -1).second;
    x141_ = true;
    break;
  case SamusGun::kAS_Idle:
    anim = pas.FindBestAnimation(CPASAnimParmData(state, CPASAnimParm::FromEnum(0)), entity.Area()->Random(), -1).second;
    x141_ = true;
    break;
  case SamusGun::kAS_Struck:
    anim = pas.FindBestAnimation(CPASAnimParmData(state, CPASAnimParm::FromInt32(0), CPASAnimParm::FromReal32(angle),
                                                  CPASAnimParm::FromBool(bigStrike), CPASAnimParm::FromBool(false)),
                                 entity.Area()->Random(), -1)
               .second;
    loop = false;
    x141_ = false;
    break;
  case SamusGun::kAS_FreeLook:
    mGunController.EnterFreeLook(mgr, 0, entity, -1);
    x141_ = true;
    break;
  case SamusGun::kAS_ComboFire:
    mGunController.EnterComboFire(mgr, 0, entity);
    x141_ = true;
    break;
  case skFidgetState:
    x141_ = false;
    break;
  default:
    break;
  }
  if (anim != -1) {
    mAnimPlaying = true;
    mModelData.AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(anim, CAnimPlaybackParmsMP1::ELoop(loop), false));
  }
  return loop;
}

void CGunMotionMP1::Update(float dt, CStateManager& mgr, CEntityMP1& entity) {
  mModelData.AdvanceAnimation(dt, mgr, *entity.Area());
  if (!x141_ && !mModelData.IsAnimating()) {
    x141_ = true;
  }
  if (mGunController.Update(dt, mgr, entity)) {
    mAnimPlaying = false;
  }
}

void CGunMotionMP1::Draw(const CStateManager& mgr, const CTransform4f& xf) const {
  mModelData.Render(*GameLogicMP1(mgr).RenderCommandState(), mgr, xf, CModelFlagsMPT::Normal(), nullptr);
}

void CGunMotionMP1::ReturnToDefault(CStateManager& mgr, CEntityMP1& entity, bool setState) {
  mGunController.ReturnToDefault(mgr, entity, 0.f, setState);
}

void CGunMotionMP1::SetCurrentAreaId(CStateManager& mgr, TAreaId area) { mModelData.SetCurrentAreaId(mgr, area); }

int CGunMotionMP1::GetFreeLookSetId() const { return mGunController.GetFreeLookSetId(); }

void CGunMotionMP1::BasePosition(bool bigStrikeReset) {
  CAnimDataMP1& anim = *mModelData.AnimationData();
  const CPASSearchResult first = anim.FindFirstPASAnimation(
      CPASAnimParmData(SamusGun::kAS_LegacyAnim, CPASAnimParm::FromEnum(bigStrikeReset ? 11 : 9)), 100.f);
  anim.SetAnimation(CAnimPlaybackParmsMP1(first.second, CAnimPlaybackParmsMP1::kL_No, false));
  x141_ = !bigStrikeReset;
}

void CGunMotionMP1::EnterFidget(CStateManager& mgr, SamusGun::EFidgetType type, int animSet, CEntityMP1& entity) {
  mAnimPlaying = true;
  mGunController.EnterFidget(mgr, type, 0, animSet, entity);
}
