#include "MetroidPrime/Components/CParticleVolumeGOC.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Math/CCapsule.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrParticleVolume.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"

static NScriptMsg::EScriptAction skStop = {0xdb4b4f14};
static NScriptMsg::EScriptAction skResetAndStart = {0x4133d053};
static NScriptMsg::EScriptEvent skFinished = {0x3379ac6c};
static NScriptMsg::EScriptEvent skTimeUp = {0xc4b64c95};

static inline CParticleExternalData* NewExternalData() {
  return new (CMemoryPooled::AllocPooled(0x34, true, IAllocator::ECategory(15), nullptr)) CParticleExternalData();
}

static inline NTouchableUtils::SShapeTransformData ShapeTransformOf(const CEntityGOC& entity) {
  return NTouchableUtils::SShapeTransformData(entity.Placement().mTransform, entity.Placement().mScale,
                                              CVector3f(0.f, 0.f, 0.f));
}

COMPONENT_CASTS_SOURCE(CParticleVolumeGOC, 0x3fcf5a88)

COMPONENT_TYPE_SOURCE(CParticleVolumeGOC, 0x3fcf5a88)

COMPONENT_INTERFACE_SOURCE(CParticleVolumeGOC, 0x3fcf5a88)

void CParticleVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x46d7270:
    OnAction_ResetAndStop(mgr, msg);
    break;
  case 0x4133d053:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xdb4b4f14:
    OnAction_Stop(mgr, msg);
    break;
  case 0xe11f02bc:
    OnAction_Clear(mgr, msg);
    break;
  case 0xf9af49ca:
    OnAction_Start(mgr, msg);
    break;
  }
}

CParticleVolumeGOC::CParticleVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CParticleVolumeGOC::Think)
, mTransformChangedSlot(*this, &CParticleVolumeGOC::TransformChanged)
, mExternalData(NewExternalData())
, mScale(1.f, 1.f, 1.f)
, mEmitting(false)
, mShapesGiven(false)
, mCreated(false)
, mTotalVolume(0.f)
, mNumToSpawn(0.f)
, mTimeLeft(0.f)
, mCapsuleIndex(-1) {}

CParticleVolumeGOC::~CParticleVolumeGOC() {
  mShapes.clear();
  mVolumes.clear();
}

NScriptMsg::EScriptAction CParticleVolumeGOC::GetResetAndStartAction() {
  return skResetAndStart;
}

NScriptMsg::EScriptAction CParticleVolumeGOC::GetStopAction() {
  return skStop;
}

inline bool CParticleVolumeGOC::HasCapsule() const {
  const SLdrParticleVolume& properties = Properties< SLdrParticleVolume >();
  return AsReal(properties.x68_) > 0.f && AsReal(properties.x64_) > 0.f;
}

inline bool CParticleVolumeGOC::ShouldThink() const {
  return IsReallyActive() && (mEmitting || mEffect.get() != nullptr);
}

void CParticleVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CleanUpEffect();
  mThinkSlot.Disconnect();
  mTransformChangedSlot.Disconnect();
}

void CParticleVolumeGOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  if (AsReal(Properties< SLdrParticleVolume >().x74_) <= 0.f || mTimeLeft > 0.f) {
    mEmitting = true;
    if (mEffect.get() != nullptr) {
      mEffect->SetParticleEmission(true, CParticleGen::kR_Yes);
    }
    CheckForThinking();
  }
}

void CParticleVolumeGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  mEmitting = false;
  if (mEffect.get() != nullptr) {
    mEffect->SetParticleEmission(false, CParticleGen::kR_Yes);
  }
}

void CParticleVolumeGOC::OnAction_Clear(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEffect.get() != nullptr) {
    mEffect->DestroyParticles(CParticleGen::kR_Yes);
  }
}

void CParticleVolumeGOC::OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg) {
  mEmitting = false;
  mTimeLeft = AsReal(Properties< SLdrParticleVolume >().x74_);
}

void CParticleVolumeGOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  mEmitting = true;
  mTimeLeft = AsReal(Properties< SLdrParticleVolume >().x74_);
  CheckForThinking();
}

void CParticleVolumeGOC::Think(CStateManager& mgr, float dt) {
  if (IsReallyActive() && HasEffectAsset()) {
    if (mEmitting) {
      if (mEffect.get() == nullptr) {
        if (!mCreated) {
          const CModelLightingData lighting =
              NLightLoaders::build_model_lighting_data(Properties< SLdrParticleVolume >().mModelLightingData);
          mEffect.reset(NEffectUtils::construct_effect(Properties< SLdrParticleVolume >().x8_, mgr, *this,
                                                       mExternalData, &lighting, NRenderGOC::ERenderTargetScene(0)));
          NEffectUtils::update_effect_transform(*mEffect, EntityGOC()->Placement().mTransform,
                                                CVector3f(1.f, 1.f, 1.f));
          mCreated = true;
        }
        if (mEffect.get() == nullptr) {
          mEmitting = false;
          mCreated = false;
        }
      }
      if (mEffect.get() != nullptr) {
        const SLdrParticleVolume& properties = Properties< SLdrParticleVolume >();
        const float rate = CMath::FastMax(0.0001f, x1a4_.valid() ? *x1a4_ : properties.x6c_);
        const float time = CMath::FastMax(0.033333335f, properties.x70_);
        mNumToSpawn += rate * mTotalVolume / time * dt;
        const int number = int(mNumToSpawn);
        if (number > 0) {
          SpawnParticlesInVolume(mgr, number);
        }
        mNumToSpawn -= float(number);
        if (AsReal(Properties< SLdrParticleVolume >().x74_) > 0.f) {
          mTimeLeft -= dt;
          if (mTimeLeft <= 0.f) {
            mEmitting = false;
            mEffect->SetParticleEmission(false, CParticleGen::kR_Yes);
            QueueScriptMsgs(skTimeUp, mgr, OriginatorOf(*this));
          }
        }
      }
    }
    if (mEffect.get() != nullptr) {
      mEffect->Update(double(dt), NEffectUtils::get_update_flags(mgr));
      if (mEffect.get() != nullptr && mEffect->IsSystemDeletable() && !mEmitting) {
        CleanUpEffect();
        QueueScriptMsgs(skFinished, mgr, OriginatorOf(*this));
      }
    }
  }
  CheckForThinking();
}

void CParticleVolumeGOC::TransformChanged(const CEntityGOC& entity) {
  if (!close_enough(mScale, entity.Placement().mScale, 0.0001f)) {
    CalculateShapeVolumes();
  }
  mScale = entity.Placement().mScale;
}

void CParticleVolumeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  BuildShapesFromScriptData();
  EntityGOC()->TransformSignal().Connect(mTransformChangedSlot);
  CalculateShapeVolumes();
  if (Properties< SLdrParticleVolume >().x78_) {
    mEmitting = true;
  }
}

void CParticleVolumeGOC::BuildShapesFromScriptData() {
  if (mShapesGiven) {
    return;
  }
  mShapes.clear();
  mShapes.reserve(Properties< SLdrParticleVolume >().x18_.size());
  for (const auto& data : Properties< SLdrParticleVolume >().x18_) {
    const rstl::rc_ptr< SLdrIPrimitiveShapeData > properties = data;
    rstl::auto_ptr< IPrimitiveShapeData > shape = IPrimitiveShapeData::BuildFromScriptData(properties);
    mShapes.push_back(shape.owns() ? rstl::ncrc_ptr< IPrimitiveShapeData >(shape.release())
                                   : rstl::ncrc_ptr< IPrimitiveShapeData >());
  }
  mCapsule.clear();
  mCapsuleData = rstl::ncrc_ptr< CCapsuleShapeData >();
  const SLdrParticleVolume& properties = Properties< SLdrParticleVolume >();
  const float radius = AsReal(properties.x64_);
  if (!(radius > 0.f)) {
    return;
  }
  const float length = AsReal(properties.x68_);
  if (!(length > 0.f)) {
    return;
  }
  mCapsule = CCapsuleShape(CVector3f(0.f, length * -0.5f, 0.f), CVector3f(0.f, length * 0.5f, 0.f),
                           CTransform4f::Translate(properties.x40_), radius, IPrimitiveShape::kOS_Local);
  mCapsuleData = rstl::ncrc_ptr< CCapsuleShapeData >(NEW CCapsuleShapeData(*mCapsule));
}

void CParticleVolumeGOC::CalculateShapeVolumes() {
  const bool hasCapsule = HasCapsule();
  mTotalVolume = 0.f;
  mVolumes.clear();
  mVolumes.reserve(mShapes.size() + int(hasCapsule));
  for (const auto& held : mShapes) {
    const rstl::ncrc_ptr< IPrimitiveShapeData > shape = held;
    if (shape.get() != nullptr) {
      const float volume = NTouchableUtils::CalculateShapeVolume(shape, ShapeTransformOf(*EntityGOC()));
      mVolumes.push_back(volume);
      mTotalVolume += volume;
    }
  }
  if (hasCapsule) {
    const CCapsule capsule =
        NTouchableUtils::TransformedCCapsuleFromCapsuleShapeData(*mCapsuleData, ShapeTransformOf(*EntityGOC()));
    const float volume = capsule.GetRadius() * (capsule.GetPointA() - capsule.GetPointB()).Magnitude() *
                         capsule.GetRadius() * 3.1415927f;
    mVolumes.push_back(volume);
    mTotalVolume += volume;
    mCapsuleIndex = mVolumes.size() - 1;
  } else {
    mCapsuleIndex = -1;
  }
}

void CParticleVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  CheckForThinking();
}

void CParticleVolumeGOC::CheckForThinking() {
  mThinkSlot.SetActive(ShouldThink());
}

void CParticleVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() && Properties< SLdrParticleVolume >().x79_ && mEffect.get() != nullptr) {
    CleanUpEffect();
  }
  CheckForThinking();
}

void CParticleVolumeGOC::CleanUpEffect() {
  if (mEffect.get() != nullptr) {
    mEffect->DestroyEffect();
    mEffect.reset();
  }
  mEmitting = false;
  mCreated = false;
}

void CParticleVolumeGOC::SetPrimitiveShapeList(const TPrimitiveShapeList& shapes) {
  mShapes = shapes;
  mShapesGiven = true;
  CalculateShapeVolumes();
}

bool CParticleVolumeGOC::HasEffectAsset() const {
  return Properties< SLdrParticleVolume >().x8_ != gkInvalidAssetId;
}

// In one of the shapes: the larger it is, the more likely.
inline bool CParticleVolumeGOC::FindRandomPoint(CRandom16& random, CVector3f& point) const {
  float volume = random.RangeF(0.f, mTotalVolume);
  int index = 0;
  while (true) {
    if (index == mVolumes.size()) {
      return false;
    }
    if (!(mVolumes[index] < volume)) {
      break;
    }
    volume -= mVolumes[index];
    ++index;
  }
  if (mCapsuleIndex == index && mCapsuleIndex != -1) {
    const CCapsule capsule =
        NTouchableUtils::TransformedCCapsuleFromCapsuleShapeData(*mCapsuleData, ShapeTransformOf(*EntityGOC()));
    CVector3f axis = capsule.GetPointB() - capsule.GetPointA();
    const float length = axis.NormalizeWithMagnitude();
    const CVector3f other = __builtin_fabsf(CVector3f::Dot(axis, CVector3f(0.f, 1.f, 0.f))) >= 0.99f
                                ? CVector3f(1.f, 0.f, 0.f)
                                : CVector3f(0.f, 1.f, 0.f);
    CVector3f right = CVector3f::Cross(axis, other);
    right.Normalize();
    CVector3f up = CVector3f::Cross(right, axis);
    up.Normalize();
    const float distance = capsule.GetRadius() * CMath::SqrtF(random.RangeF(0.f, 1.f));
    const float angle = random.RangeF(0.f, 6.2831855f);
    const float along = random.RangeF(0.f, length);
    const float sine = CMath::FastSinR(angle);
    const float cosine = CMath::FastCosR(angle);
    point = capsule.GetPointA() + (right * cosine + up * sine) * distance + axis * along;
    return true;
  }
  const float shapeVolume = mVolumes[index];
  point = CVector3f(0.f, 0.f, 0.f);
  int i = 0;
  for (const auto& held : mShapes) {
    const rstl::ncrc_ptr< IPrimitiveShapeData > shape = held;
    if (shapeVolume > 0.f && index == i && shape.get() != nullptr) {
      point = NTouchableUtils::GetRandomPointInShapeWithNormalizedDistribution(
          random, shape, ShapeTransformOf(*EntityGOC()), shapeVolume);
    }
    ++i;
  }
  return true;
}

void CParticleVolumeGOC::SpawnParticlesInVolume(CStateManager& mgr, int count) {
  if (count <= 0) {
    return;
  }
  CRandom16 random(EntityGOC()->GetArea()->Random().Next());
  rstl::vector< CVector3f > positions;
  positions.resize_uninitialized(count);
  for (int i = 0; i != count; ++i) {
    if (!FindRandomPoint(random, positions[i])) {
      return;
    }
  }
  if (mEffect.get() != nullptr && mEffect->GetDescription()->mType == NParticle::EParticleTypes(0)) {
    static_cast< CElementGen* >(mEffect.get())->_CreateNewParticleAtPositionsIncludingChildren(count, positions.data());
  }
}

COMPONENT_CONSTRUCT(CParticleVolumeGOC)
COMPONENT_SIZE(CParticleVolumeGOC)
