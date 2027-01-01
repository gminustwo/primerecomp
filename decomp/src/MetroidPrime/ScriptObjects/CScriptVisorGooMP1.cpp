#include "MetroidPrime/ScriptObjects/CScriptVisorGooMP1.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CHUDBillboardEffectMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

// The game copies even temporary ones.
template < typename T >
static inline void SetToken(rstl::optional_object< TToken< T > >& to, const TToken< T >& from) {
  to = from;
}

CScriptVisorGooMP1::CScriptVisorGooMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                       CObjectId particle, CObjectId electric, float minRange,
                                       float maxRange, float chanceMinRange, float chanceMaxRange,
                                       const CColor4f& color, CObjectId sfx, bool noViewCheck)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(), CActorParametersMP1(), kInvalidUniqueId)
, mParticle(static_cast< CGenDescription* >(nullptr))
, mSfx(sfx)
, mParticleId(particle)
, mElectricId(CObjectId::Invalid())
, mMinRange(minRange)
, mMaxRange(rstl::max_val(maxRange, minRange + 0.01f))
, mChanceMinRange(chanceMinRange)
, mChanceMaxRange(chanceMaxRange)
, mColor(color)
, mViewCheck(!noViewCheck) {
  const CObjectId& area = GetOwnerGOC()->EntityGOC()->GetAreaAssetId();
  if (particle != gkInvalidAssetId) {
    mParticle = NParticleUtilsMP1::build_unlocked_gen_description(particle, area);
  }
  if (electric != gkInvalidAssetId) {
    if (gpResourceFactory->GetTypeById(electric) == CElectricDescription::ResType()) {
      SetToken(mElectric,
               NParticleUtilsMP1::electric_build_unlocked_description(electric, area));
    } else {
      SetToken< CParticleElectric2Description >(
          mElectric2,
          TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(
              CObjectTag(CParticleElectric2::StaticResType(), electric, area, nullptr))));
    }
  }
}

CScriptVisorGooMP1::~CScriptVisorGooMP1() {}

void CScriptVisorGooMP1::Think(float, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }

  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mParticleId != CObjectId::Invalid()) {
    if (!mParticle.HasLoaded() || (IsElectricValid() && !IsElectricLoaded())) {
      return;
    }
  } else if (!IsElectricLoaded()) {
    return;
  }

  if (CanAddVisorGooSplat(mgr, GetTranslation())) {
    const CVector3f toGoo = GetTranslation() - logic.GetPlayer()->GetEyePosition();
    const float t = (mMaxRange - toGoo.Magnitude()) / (mMaxRange - mMinRange);
    const float chance = t * mChanceMinRange + (1.f - t) * mChanceMaxRange;
    if (Area()->Random().Float() * 100.f <= chance) {
      CVisorEffectManagerMP1* const effects = logic.GetVisorEffectManager();
      if (!effects->HasActiveManagedEffect(CVisorEffectManagerMP1::kME_Projectile)) {
        const TUniqueId effect = CHUDBillboardEffectMP1::CreateHUDBillboardEffect(
            mgr,
            mParticleId != CObjectId::Invalid() ? rstl::optional_object< TToken< CGenDescription > >(mParticle)
                                                : rstl::optional_object< TToken< CGenDescription > >(),
            mElectric, mElectric2, mColor, CHUDBillboardEffectMP1::kST_Unknown1);
        effects->SetManagedEffect(CVisorEffectManagerMP1::kME_Projectile, effect, mgr);
      }
      effects->AddEffectParticle(CVisorEffectManagerMP1::kME_Projectile, mgr);
      NMP1AudioUtils::CSfxManager::SfxStart(mSfx, *GetOwnerGOC(), 0x7f, 0x40, true, 0x7f, false,
                                            0);
    }
  }
  logic.DeleteObjectRequest(GetUniqueId());
}

bool CScriptVisorGooMP1::IsElectricValid() const { return mElectric.valid() || mElectric2.valid(); }

bool CScriptVisorGooMP1::IsElectricLoaded() const {
  if (mElectric.valid()) {
    return mElectric->HasLoaded();
  }
  if (mElectric2.valid()) {
    return mElectric2->HasLoaded();
  }
  return false;
}

bool CScriptVisorGooMP1::CanAddVisorGooSplat(const CStateManager& mgr, const CVector3f& pos) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1* player = logic.GetPlayer();
  if (player->GetCameraState() != CPlayerMP1::kCS_FirstPerson) {
    return false;
  }

  const CVector3f toGoo = pos - player->GetEyePosition();
  const float distance = toGoo.Magnitude();
  if (!(distance >= mMinRange && distance <= mMaxRange)) {
    return false;
  }

  if (mViewCheck) {
    const CVector3f forward =
        logic.GetCameraManager()->GetCurrentCameraTransform(mgr).GetColumn(2).AsNormalized();
    const float angle = CMath::Rad2Rev(CMath::FastArcCosR(CMath::Clamp(
                            -1.f, CVector3f::Dot(toGoo.AsNormalized(), forward), 1.f))) *
                        360.f;
    float maxAngle = 45.f;
    if (distance < 4.f) {
      maxAngle = rstl::min_val(90.f, 4.f / distance * 45.f);
    }
    return angle <= maxAngle;
  }
  return true;
}

void CScriptVisorGooMP1::Touch(CActorMP1& other, CStateManager& mgr) {}

rstl::optional_object< CAABox > CScriptVisorGooMP1::GetTouchBounds() const {
  return rstl::optional_object< CAABox >();
}

void CScriptVisorGooMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                         CStateManager& mgr) {
  if (msg == kSM_Activate) {
    if (mParticleId != gkInvalidAssetId) {
      mParticle.Lock();
    }
    if (mElectric.valid()) {
      mElectric->Lock();
    }
    if (mElectric2.valid()) {
      mElectric2->Lock();
    }
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}

void CScriptVisorGooMP1::Render(const CStateManager& mgr) const {}

void CScriptVisorGooMP1::AddToRenderer(const CFrustumPlanes& planes,
                                       const CStateManager& mgr) const {}

void* CScriptVisorGooMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptVisorGooMP1) {
    return const_cast< CScriptVisorGooMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}
