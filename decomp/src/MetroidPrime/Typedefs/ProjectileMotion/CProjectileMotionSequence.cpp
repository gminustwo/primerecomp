#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionSequence.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

CProjectileMotionSequence::CProjectileMotionSequence(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties), mCurrent(-1) {}

CProjectileMotionSequence::~CProjectileMotionSequence() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionSequence, 0x7b6d66c4)
TYPEDEF_CLASS_BUILDS(ProjectileMotionSequence, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionSequence::GetCommonMotionData() const {
  if (mCurrent >= 0 && mCurrent < GetData().mMotions.size()) {
    return mMotions[mCurrent]->GetCommonMotionData();
  }
  static const SLdrProjectileMotionCommonData sNone;
  return sNone;
}

void CProjectileMotionSequence::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  mMotions.reserve(GetData().mMotions.size());
  for (const rstl::rc_ptr< SLdrIProjectileMotion > data : GetData().mMotions) {
    const rstl::auto_ptr< IProjectileMotion > motion = IProjectileMotion::BuildFromScriptData(data);
    mMotions.push_back(rstl::rc_ptr< IProjectileMotion >(motion.owns() ? motion.release() : nullptr));
  }
  AdvanceMotionTypeInSequence(projectile, mgr);
}

void CProjectileMotionSequence::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  if (IsDone(mgr, projectile)) {
    return;
  }
  mMotions[mCurrent]->Think(projectile, dt, mgr);
  if (mMotions[mCurrent]->IsDone(mgr, projectile)) {
    AdvanceMotionTypeInSequence(projectile, mgr);
  }
}

void CProjectileMotionSequence::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {
  if (mCurrent < mMotions.size()) {
    mMotions[mCurrent]->UpdateEffect(mgr, projectile, dt);
  }
}

bool CProjectileMotionSequence::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return mCurrent >= GetData().mMotions.size();
}

bool CProjectileMotionSequence::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                CDynamicActorCollisionGOC& collision,
                                                const CCollisionInfoList& list) const {
  if (mCurrent < mMotions.size()) {
    return mMotions[mCurrent]->IsBounceAllowed(mgr, projectile, collision, list);
  }
  return false;
}

bool CProjectileMotionSequence::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                         CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  if (mCurrent < mMotions.size()) {
    return mMotions[mCurrent]->DoBounce(mgr, projectile, collision, list);
  }
  return false;
}

void CProjectileMotionSequence::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {
  if (GetData().mAdvanceOnBounce) {
    AdvanceMotionTypeInSequence(projectile, mgr);
  }
}

bool CProjectileMotionSequence::IsReflectAllowed() const {
  if (mCurrent < mMotions.size()) {
    return mMotions[mCurrent]->IsReflectAllowed();
  }
  return false;
}

void CProjectileMotionSequence::RequestSecondaryMotion() {
  if (mCurrent < mMotions.size()) {
    mMotions[mCurrent]->RequestSecondaryMotion();
  }
}

void CProjectileMotionSequence::AdvanceMotionTypeInSequence(IProjectileGOC& projectile, CStateManager& mgr) {
  ++mCurrent;
  if (!IsDone(mgr, projectile)) {
    mMotions[mCurrent]->Init(projectile, mgr);
  }
}
