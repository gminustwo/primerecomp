#include "MetroidPrime/Components/CSurfaceGeneratorGOC.hpp"

#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSurfaceGenerator.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "MetroidPrime/Typedefs/GameSurface/IGameSurface.hpp"

static const NScriptMsg::EScriptEvent skSE_Generated = {0x76689702}; // the name is a guess

COMPONENT_CASTS_SOURCE(CSurfaceGeneratorGOC, 0x4eebaad3)

COMPONENT_TYPE_SOURCE(CSurfaceGeneratorGOC, 0x4eebaad3)

COMPONENT_INTERFACE_SOURCE(CSurfaceGeneratorGOC, 0x4eebaad3)

void CSurfaceGeneratorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0xd746646c:
    OnAction_Generate(mgr, msg);
    break;
  }
}

void CSurfaceGeneratorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsConstantGenerationSlot.Disconnect();
}

CSurfaceGeneratorGOC::CSurfaceGeneratorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterPhysicsConstantGenerationSlot(*this, &CSurfaceGeneratorGOC::AfterPhysicsConstantGeneration)
, mSurface(IGameSurface::BuildFromScriptData(InterfaceOf< SLdrIGameSurface >(Properties< SLdrSurfaceGenerator >().x8_)))
, mCount(0)
, mNext(0)
, mBounds(CAABox::skInvertedBox) {}

CSurfaceGeneratorGOC::~CSurfaceGeneratorGOC() {}

void CSurfaceGeneratorGOC::OnAction_Generate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Generate(mgr);
  }
}

void CSurfaceGeneratorGOC::AfterPhysicsConstantGeneration(CStateManager& mgr, float dt) {
  if (IsReallyActive()) {
    GenerateNext(mgr);
    if (mNext >= mCount) {
      mAfterPhysicsConstantGenerationSlot.Disconnect();
    }
  }
}

void CSurfaceGeneratorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const rstl::auto_ptr< ICollisionFilterType > type = ICollisionFilterType::BuildFromScriptData(
      InterfaceOf< SLdrICollisionFilterType >(Properties< SLdrSurfaceGenerator >().x18_));
  mFilter = type.get() != nullptr ? type->BuildFilter() : rstl::rc_ptr< ICollisionFilter >();
}

void CSurfaceGeneratorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrSurfaceGenerator >().x50_ && IsReallyActive()) {
    Generate(mgr);
  }
}

void CSurfaceGeneratorGOC::Generate(CStateManager& mgr) {
  const SLdrSurfaceGenerator& properties = Properties< SLdrSurfaceGenerator >();
  mNext = 0;
  mCount = properties.x28_ * properties.x2c_;
  if (properties.x4c_) {
    EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsConstantGenerationSlot);
  } else {
    for (int i = 0; i < mCount; ++i) {
      GenerateNext(mgr);
    }
  }
}

void CSurfaceGeneratorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (Properties< SLdrSurfaceGenerator >().x50_ && mCount == 0 && IsReallyActive()) {
    Generate(mgr);
  }
}

// The next point of the grid, a little off its place, and an event with where it is.
void CSurfaceGeneratorGOC::GenerateNext(CStateManager& mgr) {
  if (mSurface.get() == nullptr || mNext >= mCount) {
    return;
  }
  const SLdrSurfaceGenerator* properties = &Properties< SLdrSurfaceGenerator >();
  const int columns = properties->x28_;
  const int row = mNext / columns;
  const int column = mNext % columns;
  const float across = (AsReal((row & 1) != 0 ? properties->x40_ : properties->x3c_) + float(column) + 0.5f) *
                       ReciprocalEstimateF(float(columns));
  const float along = (AsReal((column & 1) != 0 ? properties->x48_ : properties->x44_) + float(row) + 0.5f) *
                      ReciprocalEstimateF(float(properties->x2c_));
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const float distance = random.RangeF(0.f, AsReal(properties->x30_));
  const float angle = random.RangeF(-CMath::skPi, CMath::skPi);
  CVector2f at(across + across - 1.f + distance * CMath::FastCosR(angle), 0.f);
  at.SetY(along + along - 1.f + distance * CMath::FastSinR(angle));
  if (at.GetX() > 1.f) {
    at.SetX(at.GetX() - 2.f);
  } else if (at.GetX() < -1.f) {
    at.SetX(at.GetX() + 2.f);
  }
  if (at.GetY() > 1.f) {
    at.SetY(at.GetY() - 2.f);
  } else if (at.GetY() < -1.f) {
    at.SetY(at.GetY() + 2.f);
  }
  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mSurface->SetupFromTransform(placement.mTransform, placement.mScale);
  const CVector3f position = mSurface->GetWorldSpacePoint(at);
  mBounds.AccumulateBounds(position);

  CTransform4f xf(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
  if (Properties< SLdrSurfaceGenerator >().x4e_) {
    xf = CTransform4f::RotateY(CRelAngle::FromRadians(random.RangeF(0.f, 2.f * CMath::skPi)));
  }
  bool generate = true;
  if (Properties< SLdrSurfaceGenerator >().x4c_) {
    const CFixedLengthRay ray(position + CVector3f(0.f, 1.f, 0.f) * AsReal(Properties< SLdrSurfaceGenerator >().x38_),
                              CUnitVector3f(0.f, -1.f, 0.f), AsReal(Properties< SLdrSurfaceGenerator >().x34_));
    NPhysicsCollision::SRayResult result;
    [[clang::no_destroy]] static const CIncludeCollisionFilter skDefaultFilter(CCollisionFilterList(0x8000));
    const ICollisionFilter* const filter = mFilter.get() != nullptr ? mFilter.get() : &skDefaultFilter;
    if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *filter, result) != NCollisionRayCast::kRR_Miss) {
      const CVector3f hit = ray.GetStart() + ray.GetDirection() * result.mDistance;
      const CVector3f forward = CVector3f::Cross(result.mNormal, CVector3f(-1.f, 0.f, 0.f));
      xf = CTransform4f::FromColumns(-CVector3f::Cross(forward, result.mNormal), result.mNormal, forward, hit)
               .AsOrthonormalized() *
           xf;
    } else if (Properties< SLdrSurfaceGenerator >().x4d_) {
      generate = false;
    } else {
      xf.SetTranslation(position);
    }
  } else {
    xf.SetTranslation(position);
  }
  if (generate) {
    QueueScriptMsgs(skSE_Generated, mgr, NScriptMsg::SOriginator(GetUniqueId(), xf));
  }
  ++mNext;
}

COMPONENT_CONSTRUCT(CSurfaceGeneratorGOC)
COMPONENT_SIZE(CSurfaceGeneratorGOC)
