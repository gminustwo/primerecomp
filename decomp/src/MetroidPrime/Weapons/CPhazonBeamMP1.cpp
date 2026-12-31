#include "MetroidPrime/Weapons/CPhazonBeamMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Weapons/CGunWeaponMP1.hpp"
#include "MetroidPrime/Weapons/NGunUtilsMP1.hpp"
#include "rstl/ncrc_ptr.hpp"

static const CObjectId* const skFireSounds[] = {&NMP1AudioSounds::SFXcra_a_phazfire_00_oneshot,
                                                &NMP1AudioSounds::SFXsam_a_cbmfire_00_oneshot};

CPhazonBeamMP1::CPhazonBeamMP1(const CStateManager& mgr, const CObjectId& ancsId, EWeaponType type,
                               IMP1EntityBaseGOC& owner, EMaterialTypesMP1 playerMaterial, const CVector3f& scale)
: CGunWeaponMP1(mgr, ancsId, type, owner, playerMaterial, scale)
, mPhazon2nd1(NParticleUtilsMP1::build_gen_description_by_name("Phazon2nd_1"))
, mWipe(0.f)
, mWipeNode(-1)
, mBeamLoaded(false)
, mWipeIn(false)
, mTimeSinceShot(0.33334f) {}

CPhazonBeamMP1::~CPhazonBeamMP1() {}

void CPhazonBeamMP1::ReInitVariables(CStateManager&, const rstl::ncrc_ptr< CSceneProxy >&) {
  mPhazon2ndGen.reset();
  mBeamLoaded = false;
  mWipeIn = true;
  mEnabledSecondaryEffect = kSFT_None;
}

bool CPhazonBeamMP1::IsFiring(const CStateManager&) const { return mTimeSinceShot < 0.16667f; }

void CPhazonBeamMP1::PostRenderGunFx(const CStateManager& mgr, const CTransform4f& xf) {
  if (mPhazon2ndGen.get() != nullptr) {
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mPhazon2ndGen, 1.f);
  }
  CGunWeaponMP1::PostRenderGunFx(mgr, xf);
}

void CPhazonBeamMP1::UpdateGunFx(bool shotSmoke, float dt, CStateManager& mgr, const CTransform4f& xf,
                                 const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mPhazon2ndGen.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_orientation_and_translation(*mPhazon2ndGen, mXf * xf);
    mPhazon2ndGen->Update(dt, NParticle::TUpdateFlags(1));
  }
  CGunWeaponMP1::UpdateGunFx(shotSmoke, dt, mgr, xf, scene);
}

void CPhazonBeamMP1::DrawMuzzleFx(const CStateManager& mgr) const {
  if (IsFiring(mgr)) {
    CGunWeaponMP1::DrawMuzzleFx(mgr);
  }
}

void CPhazonBeamMP1::Draw(const CStateManager& mgr, const CTransform4f& xf, const CModelFlagsMPT& flags,
                          TDrawFlags drawFlags) const {
  const CPlayerStateMP1::EPlayerVisorMP1 visor = GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr);
  if (visor == CPlayerStateMP1::kPV_Combat || visor == CPlayerStateMP1::kPV_Scan) {
    drawFlags = TDrawFlags(uchar(drawFlags.GetBits() | 2)); // with its silhouette
  }
  CGunWeaponMP1::Draw(mgr, xf, flags, drawFlags);
}

void CPhazonBeamMP1::Fire(float dt, bool underwater, float chargeFactor1, float chargeFactor2,
                          CPlayerStateMP1::EChargeStage chargeState, const CTransform4f& xf, CStateManager& mgr,
                          CEntityMP1& entity, TUniqueId homingTarget, float) {
  if (chargeState == CPlayerStateMP1::kCS_Normal) {
    ActivateCharge(mgr, false, false);
    const uint count = mTimeSinceShot > 0.33334f ? 5 : 2;
    for (uint i = 0; i < count; ++i) {
      CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, chargeFactor2, CPlayerStateMP1::kCS_Normal, xf, mgr, entity,
                          homingTarget, 0.f);
    }
    mTimeSinceShot = 0.f;
  } else {
    CGunWeaponMP1::Fire(dt, underwater, chargeFactor1, chargeFactor2, chargeState, xf, mgr, entity, homingTarget, 0.f);
  }
  NGunUtilsMP1::PlaySfx(*skFireSounds[chargeState], *entity.GetOwnerGOC(), underwater, false, 0x4a);
}

void CPhazonBeamMP1::Update(IMP1EntityBaseGOC& owner, float dt, CStateManager& mgr) {
  CGunWeaponMP1::Update(owner, dt, mgr);
  mTimeSinceShot += dt;
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = logic.AreaGameLogic(logic.GetPlayer()->GetAreaId());
  if (area.get() != nullptr) {
    area->SetSecondaryWorldLightFade(4.f, mTimeSinceShot > 0.16667f ? 1.f : 0.9f);
  }
  if (IsLoaded()) {
    if (mWipeNode != -1 && mSolidModelData->HasAnimation()) {
      if (CChar* const chr = mSolidModelData->AnimationData()->GetChar()) {
        const float step = dt * 0.75f;
        mWipe = mWipeIn ? CMath::FastMin(1.f, step + mWipe) : CMath::FastMax(0.f, mWipe - step);
        chr->SetReal32Value(mWipeNode, mWipe);
      }
    }
    return;
  }
  if (CGunWeaponMP1::IsLoaded() && !mBeamLoaded) {
    mBeamLoaded = mPhazon2nd1.TryToCache();
    if (mBeamLoaded) {
      CreateBeam(owner.EntityGOC()->GetArea()->GetSceneProxy(), mgr, owner);
      if (CChar* const chr = mSolidModelData->AnimationData()->GetChar()) {
        mWipeNode = chr->GetNodeId(rstl::string_l("DisintegrationAmount"), NAnim::kAS_Any);
      }
      mWipeIn = true;
    }
  }
}

void CPhazonBeamMP1::CreateBeam(const rstl::ncrc_ptr< CSceneProxy >& scene, CStateManager& mgr,
                                IMP1EntityBaseGOC& owner) {
  mPhazon2ndGen.reset(NParticleUtilsMP1::elementgen_build(
      scene, TLockedToken< CGenDescription >(mPhazon2nd1),
      NParticleUtilsMP1::build_params(mgr, *owner.EntityGOC()->GetArea(), "PhazonBeamMP1", mParticleData.mData)));
  if (mPhazon2ndGen.get() != nullptr) {
    NParticleUtilsMP1::elementgen_set_global_scale(*mPhazon2ndGen, mScale);
    mPhazon2ndGen->SetParticleEmission(true, CParticleGen::kR_Yes);
  }
}

void CPhazonBeamMP1::UpdateBeam(float dt, const CTransform4f&, const CTransform4f& localXf, CStateManager& mgr) {
  if (mPhazon2ndGen.get() != nullptr) {
    mPhazon2ndGen->EnableSystem(true);
  }
  UpdateMuzzleFx(dt, mScale, localXf, IsFiring(mgr));
}

void CPhazonBeamMP1::StopBeam(CStateManager&, bool) {
  if (mPhazon2ndGen.get() != nullptr) {
    mPhazon2ndGen->EnableSystem(false);
  }
}

void CPhazonBeamMP1::Load(CStateManager& mgr, EDefaultAnim anim) {
  CGunWeaponMP1::Load(mgr, anim);
  mPhazon2nd1.Lock();
}

void CPhazonBeamMP1::Unload(CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene) {
  CGunWeaponMP1::Unload(mgr, scene);
  mPhazon2nd1.UnlockAndForget();
  ReInitVariables(mgr, scene);
}

bool CPhazonBeamMP1::IsLoaded() const { return CGunWeaponMP1::IsLoaded() && mBeamLoaded; }

void CPhazonBeamMP1::DeleteBeam(CStateManager&) {}

void CPhazonBeamMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId, CStateManager& mgr) {
  if (msg == kSM_Deleted) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = logic.AreaGameLogic(logic.GetPlayer()->GetAreaId());
    if (area.get() != nullptr) {
      area->SetSecondaryWorldLightFade(4.f, 1.f);
    }
  }
}
