#include "MetroidPrime/Enemies/CPirateRagDollMP1.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CRagDollMP1.hpp"
#include "MetroidPrime/CRagdollSolverMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CSpacePirateMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaypointMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/string.hpp"

static const rstl::string skLegacyParts[] = {
    rstl::string_l("Collar"),  rstl::string_l("Neck_1"),     rstl::string_l("R_shoulder"), rstl::string_l("R_elbow"),
    rstl::string_l("R_wrist"), rstl::string_l("L_shoulder"), rstl::string_l("L_elbow"),    rstl::string_l("L_wrist"),
    rstl::string_l("R_hip"),   rstl::string_l("R_knee"),     rstl::string_l("R_ankle"),    rstl::string_l("L_hip"),
    rstl::string_l("L_knee"),  rstl::string_l("L_ankle")};
static const rstl::string skParts[] = {
    rstl::string_l("spine_04_bind"), rstl::string_l("neck_bind"),    rstl::string_l("shoulder_r_bind"),
    rstl::string_l("elbow_r_bind"),  rstl::string_l("wrist_r_bind"), rstl::string_l("shoulder_l_bind"),
    rstl::string_l("elbow_l_bind"),  rstl::string_l("wrist_l_bind"), rstl::string_l("hip_r_bind"),
    rstl::string_l("knee_r_bind"),   rstl::string_l("ankle_r_bind"), rstl::string_l("hip_l_bind"),
    rstl::string_l("knee_l_bind"),   rstl::string_l("ankle_l_bind")};
static const float skRadii[] = {0.45f, 0.52f, 0.35f, 0.1f,  0.15f, 0.35f, 0.1f,
                                0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f};

// Turns the bones from the skeleton's root to the chest, so that the chest points up.
static CQuaternion AlignSpine(CAnimDataMP1& animData, const CSegId& id, const CSegId& child, const CVector3f& up) {
  const CSegId parent = animData.Pose_GetBoneParent(id);
  if (!parent.IsValid() || parent.GetId() == 0) {
    return animData.Pose_GetSegRotation(id);
  }
  const CQuaternion rotation = AlignSpine(animData, parent, id, up);
  const CQuaternion current = CQuaternion::Multiply(rotation, animData.Pose_GetSegRotation(id));
  CVector3f fromParent = animData.Pose_GetFromParentUnrotated(child);
  if (!fromParent.IsNormalizable()) {
    return current;
  }
  fromParent = current.Transform(fromParent);
  const CQuaternion arc = CQuaternion::ShortestRotationArc(fromParent, up);
  const CQuaternion result = CQuaternion::Multiply(arc, current).BuildNormalized();
  animData.Pose_SetSegRotation(id,
                               CQuaternion::Multiply(CQuaternion(rotation.GetScalar(), -rotation.GetVector()), result));
  return result;
}

CPirateRagDollMP1::CPirateRagDollMP1(const rstl::intrusive_ptr< CCharSolver >& solver, CStateManager& mgr,
                                     CSpacePirateMP1* pirate, CObjectId thudSfx, uint flags)
: CRagDollMP1(solver, -pirate->GetGravityConstant(), -pirate->GetFloatingGravityConstant(), 8.f, flags)
, mSpacePirate(pirate)
, mThudSfx(thudSfx)
, mSfxTimer(0.f)
, mLastSfxPos(0.f, 0.f, 0.f)
, mTorsoImpulse(0.f, 0.f, 0.f)
, mInitSfx(true)
, mOnlyVertical(false)
, mChestPos(0.f, 0.f, 0.f)
, mRightHipPos(0.f, 0.f, 0.f)
, mLeftHipPos(0.f, 0.f, 0.f) {
  pirate->RemoveMaterial(kMT_Solid, kMT_AIBlock, kMT_GroundCollider, mgr);
  pirate->HealthInfo(mgr)->SetHP(-1.f);
  SetNumParticles(14);
  SetNumLengthConstraints(47);
  SetNumJointConstraints(4);
  const float scale = pirate->ModelData()->GetScale().GetX();
  CAnimDataMP1& animData = *pirate->ModelData()->AnimationData();
  CChar& chr = *animData.GetChar();
  animData.BuildPose();
  const CVector3f center = pirate->GetBoundingBox().GetCenterPoint();
  const rstl::string* const parts = animData.Pose_IsLegacy() ? skLegacyParts : skParts;
  const CTransform4f modelToWorld = chr.GetModelToWorld();
  for (int i = 0; i < 14; ++i) {
    const CSegId id = animData.GetLocatorSegId(parts[i]);
    const CVector3f pos = modelToWorld * chr.GetAbsTransform(id.GetId()).GetTranslation();
    AddParticle(id, center, pos, scale * skRadii[i]);
  }
  SatisfyWorldConstraintsOnConstruction(mgr);
  AddLengthConstraint(0, 1);
  AddLengthConstraint(0, 2);
  AddLengthConstraint(0, 8);
  AddLengthConstraint(0, 11);
  AddLengthConstraint(0, 5);
  AddLengthConstraint(2, 3);
  AddLengthConstraint(3, 4);
  AddLengthConstraint(5, 6);
  AddLengthConstraint(6, 7);
  AddLengthConstraint(2, 5);
  AddLengthConstraint(2, 8);
  AddLengthConstraint(2, 11);
  AddLengthConstraint(5, 8);
  AddLengthConstraint(5, 11);
  AddLengthConstraint(8, 11);
  AddLengthConstraint(8, 9);
  AddLengthConstraint(9, 10);
  AddLengthConstraint(11, 12);
  AddLengthConstraint(12, 13);
  AddMinLengthConstraint(1, 8, GetConstraintLength(2));
  AddMinLengthConstraint(1, 11, GetConstraintLength(3));
  AddMinLengthConstraint(1, 2, GetConstraintLength(1) * 0.9f);
  AddMinLengthConstraint(1, 5, GetConstraintLength(4) * 0.9f);
  AddMinLengthConstraint(1, 4, GetConstraintLength(0) * 2.5f);
  AddMinLengthConstraint(1, 7, GetConstraintLength(0) * 2.5f);
  AddMinLengthConstraint(4, 2, GetConstraintLength(5));
  AddMinLengthConstraint(7, 5, GetConstraintLength(7));
  AddMinLengthConstraint(3, 5, GetConstraintLength(5) * 0.5f + GetConstraintLength(9));
  AddMinLengthConstraint(6, 2, GetConstraintLength(7) * 0.5f + GetConstraintLength(9));
  AddMinLengthConstraint(4, 5, GetConstraintLength(5) * 0.5f + GetConstraintLength(9));
  AddMinLengthConstraint(7, 2, GetConstraintLength(7) * 0.5f + GetConstraintLength(9));
  AddMinLengthConstraint(4, 7, GetConstraintLength(9));
  AddMinLengthConstraint(4, 8, GetConstraintLength(14));
  AddMinLengthConstraint(7, 11, GetConstraintLength(14));
  AddMinLengthConstraint(10, 8, GetConstraintLength(15));
  AddMinLengthConstraint(13, 11, GetConstraintLength(17));
  AddMinLengthConstraint(9, 2, GetConstraintLength(15) * 0.707f + GetConstraintLength(10));
  AddMinLengthConstraint(12, 5, GetConstraintLength(17) * 0.707f + GetConstraintLength(13));
  AddMinLengthConstraint(9, 11, GetConstraintLength(15));
  AddMinLengthConstraint(12, 8, GetConstraintLength(17));
  AddMinLengthConstraint(10, 0, GetConstraintLength(2) + GetConstraintLength(15));
  AddMinLengthConstraint(13, 0, GetConstraintLength(3) + GetConstraintLength(17));
  AddMinLengthConstraint(10, 13, GetConstraintLength(14));
  AddMinLengthConstraint(9, 12, GetConstraintLength(14));
  AddMinLengthConstraint(10, 12, GetConstraintLength(14));
  AddMinLengthConstraint(13, 9, GetConstraintLength(14));
  AddMaxLengthConstraint(10, 13, GetConstraintLength(14) * 5.f);
  AddJointConstraint(8, 2, 5, 8, 9, 10);
  AddJointConstraint(11, 2, 5, 11, 12, 13);
  AddJointConstraint(2, 11, 5, 2, 3, 4);
  AddJointConstraint(5, 2, 8, 5, 6, 7);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (SConnectionList::const_iterator it = mSpacePirate->GetConnectionList().begin();
       it != mSpacePirate->GetConnectionList().end(); ++it) {
    if (mSpacePirate->IsMP1Connection(mgr, *it, kSS_Modify, kSM_Follow, true)) {
      const TUniqueId id = logic.GetIdForScript(it->GetTarget());
      if (const CScriptWaypointMP1* const waypoint = TCastToPtr< CScriptWaypointMP1 >(logic.ObjectById(id))) {
        mWaypoints.push_back(id);
        mWaypointParticles.push_back(waypoint->GetAnimation());
        if (mWaypoints.capacity() - mWaypoints.size() <= 0) {
          break;
        }
      }
    }
  }
}

CPirateRagDollMP1::~CPirateRagDollMP1() {}

void CPirateRagDollMP1::Prime(CStateManager& mgr, const CTransform4f& xf, CModelDataMP1& modelData) {
  const CAABox& bounds = mSpacePirate->GetBaseBoundingBox();
  const CVector3f& min = bounds.GetMinPoint();
  const CVector3f& max = bounds.GetMaxPoint();
  mSpacePirate->SetBoundingBox(
      mgr, CAABox(min, CVector3f(max.GetX(), min.GetY() + (max.GetY() - min.GetY()) * 0.5f, max.GetZ())));
  CRagDollMP1::Prime(mgr, xf, modelData);
}

void CPirateRagDollMP1::Update(CStateManager& mgr, float dt, float waterTop) {
  if (IsOver() && !WillContinueSmallMovements()) {
    return;
  }
  if (mSpacePirate->mAttachedActor != kInvalidUniqueId) {
    float delta = mParticles[2].GetPosition().GetY() - mParticles[5].GetPosition().GetY();
    if (delta * delta > 0.0625f) {
      const CVector3f adjustment(-0.f, (delta + (delta > 0.f ? -0.25f : 0.25f)) * 0.1f, 0.f);
      mParticles[2].Position() -= adjustment;
      mParticles[5].Position() += adjustment;
    }
    delta = mParticles[0].GetPosition().GetY() +
            (mParticles[8].GetPosition().GetY() + mParticles[11].GetPosition().GetY()) * -0.5f;
    if (delta * delta > 0.0625f) {
      CVector3f adjustment(-0.f, (delta + (delta > 0.f ? -0.25f : 0.25f)) * 0.1f, 0.f);
      mParticles[0].Position() -= adjustment;
      adjustment.SetY(adjustment.GetY() * 0.5f);
      mParticles[8].Position() += adjustment;
      mParticles[11].Position() += adjustment;
    }
  }
  CVector3f oldCenter =
      0.25f * mParticles[8].GetPosition() + 0.25f * mParticles[11].GetPosition() + 0.5f * mParticles[0].GetPosition();
  oldCenter.SetY(CMath::FastMin(mParticles[8].GetPosition().GetY() - mParticles[8].GetRadius(),
                                mParticles[11].GetPosition().GetY() - mParticles[11].GetRadius()));
  oldCenter.SetY(CMath::FastMin(mParticles[0].GetPosition().GetY() - mParticles[0].GetRadius(), oldCenter.GetY()));
  if (oldCenter.GetY() < waterTop + 0.5f) {
    mTorsoImpulse *= 1000.f;
  }
  if (!mOnlyVertical) {
    const CVector3f acceleration = 0.333f * mTorsoImpulse * (1.f / mSpacePirate->GetMass(mgr));
    mParticles[11].Velocity() += acceleration;
    mParticles[8].Velocity() += acceleration;
    mParticles[0].Velocity() += acceleration;
  } else {
    struct SHeld {
      int mParticle;
      CVector3f mPos;
    };
    const float mass = mSpacePirate->GetMass(mgr);
    const SHeld held[] = {{0, mChestPos}, {11, mLeftHipPos}, {8, mRightHipPos}};
    const float invMass = 1.f / (mass * (1.f / 3.f));
    for (int i = 0; i < 3; ++i) {
      CRagDollParticle& particle = mParticles[held[i].mParticle];
      const CVector3f delta(particle.GetPosition().GetX() - held[i].mPos.GetX(), 0.f,
                            particle.GetPosition().GetZ() - held[i].mPos.GetZ());
      particle.Velocity() -= invMass * (100.f * delta);
    }
  }
  mTorsoImpulse = CVector3f(0.f, 0.f, 0.f);
  CRagDollMP1::Update(mgr, dt, waterTop);
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (int i = 0; i < mWaypoints.size(); ++i) {
    if (const CScriptWaypointMP1* const waypoint =
            static_cast< const CScriptWaypointMP1* >(logic.GetObjectById(mWaypoints[i]))) {
      if (waypoint->GetActive()) {
        mParticles[mWaypointParticles[i]].Position() = waypoint->GetTranslation();
      }
    }
  }
  CVector3f newCenter =
      0.25f * mParticles[8].GetPosition() + 0.25f * mParticles[11].GetPosition() + 0.5f * mParticles[0].GetPosition();
  newCenter.SetY(CMath::FastMin(mParticles[8].GetPosition().GetY() - mParticles[8].GetRadius(),
                                mParticles[11].GetPosition().GetY() - mParticles[11].GetRadius()));
  newCenter.SetY(CMath::FastMin(mParticles[0].GetPosition().GetY() - mParticles[0].GetRadius(), newCenter.GetY()));
  const CVector3f velocity = (1.f / dt) * (newCenter - oldCenter);
  mSpacePirate->SetTransform(CTransform4f::skIdentity);
  mSpacePirate->SetTranslation(newCenter);
  mSpacePirate->SetVelocityWR(mgr, velocity);
  mSfxTimer -= dt;
  if (mImpactVel > 2.5f && mSfxTimer < 0.f) {
    const CVector3f delta = mSpacePirate->GetTranslation() - mLastSfxPos;
    if (mInitSfx || delta.MagSquared() > 0.1f) {
      const float volume = CMath::FastMin(25.f * mImpactVel, 127.f);
      NMP1AudioUtils::CSfxManager::AddEmitter(mThudSfx, *mSpacePirate->GetOwnerGOC(),
                                              mSpacePirate->GetAudioEmitterTransform(), CVector3f::skZeroVector,
                                              uchar(int(volume)), true, false, 0x7f, 0);
      mSfxTimer = 0.222f * mSpacePirate->Area()->Random().Float() + 0.222f;
      mInitSfx = false;
      mLastSfxPos = mSpacePirate->GetTranslation();
    }
  }
}

static inline CQuaternion GetParentRotation(CAnimDataMP1& animData, const CSegId& bone) {
  const CSegId parent = animData.Pose_GetBoneParent(bone);
  CTransform4f xf = CTransform4f::skIdentity;
  animData.Pose_GetBuiltTransform(parent, xf);
  return CQuaternion::FromMatrix(xf);
}

void CPirateRagDollMP1::PreRender(const CVector3f& pos, CModelDataMP1& modelData) {
  if (IsOver() && !WillContinueSmallMovements()) {
    CRagDollMP1::PreRender(pos, modelData);
    return;
  }
  CAnimDataMP1& animData = *modelData.AnimationData();
  if (CRagdollSolverMP1* const solver = static_cast< CRagdollSolverMP1* >(mSolver.get())) {
    CChar& chr = *animData.GetChar();
    for (int i = 0; i < mParticles.size(); ++i) {
      solver->GetInst()->SetParticlePosWorld(i, mParticles[i].GetPosition());
    }
    chr.Pose()->SetUpdateFlags(CCharPose::kUF_Absolute);
    animData.BuildPose();
    CRagDollMP1::PreRender(pos, modelData);
    return;
  }

  const float scale = modelData.GetScale().GetX();
  const CSegId rootId = animData.GetLocatorSegId(CAnimDataMP1::skSkeletonRootStringHashedCase);
  const CVector3f rootOffset =
      (1.f / scale) * (0.5f * (mParticles[8].GetPosition() + mParticles[11].GetPosition()) - pos);
  animData.Pose_SetFromParentUnrotated(rootId, rootOffset);
  CVector3f right = mParticles[5].GetPosition() - mParticles[2].GetPosition();
  const CVector3f up =
      (mParticles[0].GetPosition() - 0.5f * (mParticles[8].GetPosition() + mParticles[11].GetPosition()))
          .AsNormalized();
  const CVector3f forward = CVector3f::Cross(right, up).AsNormalized();
  right = CVector3f::Cross(up, forward);
  const CMatrix3f matrix = CMatrix3f::FromColumns(right, up, forward);
  const CQuaternion rootRotation = CQuaternion::FromMatrix(matrix);
  animData.Pose_SetSegRotation(rootId, rootRotation);
  AlignSpineToChest(animData, up);
  animData.BuildPose();

  CQuaternion jointRotation = CQuaternion::sNoRotation;
  CQuaternion rotation = CQuaternion::sNoRotation;
  if (mSpacePirate->mAttachedActor == kInvalidUniqueId) {
    const CSegId parent = animData.Pose_GetBoneParent(mParticles[1].GetBone());
    CTransform4f xf = CTransform4f::skIdentity;
    animData.Pose_GetBuiltTransform(parent, xf);
    rotation = CQuaternion::FromMatrix(xf);
    const CQuaternion current = CQuaternion::Multiply(rotation, animData.Pose_GetSegRotation(mParticles[1].GetBone()));
    CVector3f fromParent = animData.Pose_GetFromParentUnrotated(mParticles[1].GetBone());
    fromParent = current.Transform(fromParent);
    const CVector3f neck = mParticles[1].GetPosition() - mParticles[0].GetPosition();
    const CQuaternion arc = CQuaternion::ShortestRotationArc(fromParent, neck);
    const CQuaternion result = CQuaternion::Multiply(arc, current).BuildNormalized();
    animData.Pose_SetSegRotation(
        mParticles[1].GetBone(),
        CQuaternion::Multiply(CQuaternion(rotation.GetScalar(), -rotation.GetVector()), result));
  }
  rotation = GetParentRotation(animData, mParticles[2].GetBone());
  jointRotation = BoneAlign(animData, 2, 3, rotation);
  BoneAlign(animData, 3, 4, jointRotation);
  rotation = GetParentRotation(animData, mParticles[5].GetBone());
  jointRotation = BoneAlign(animData, 5, 6, rotation);
  BoneAlign(animData, 6, 7, jointRotation);
  rotation = GetParentRotation(animData, mParticles[8].GetBone());
  jointRotation = BoneAlign(animData, 8, 9, rotation);
  BoneAlign(animData, 9, 10, jointRotation);
  rotation = GetParentRotation(animData, mParticles[11].GetBone());
  jointRotation = BoneAlign(animData, 11, 12, rotation);
  BoneAlign(animData, 12, 13, jointRotation);
  const CQuaternion ankle = CQuaternion::PitchRotation(CRelAngle::FromDegrees(70.f));
  animData.Pose_SetSegRotation(mParticles[10].GetBone(), ankle);
  animData.Pose_SetSegRotation(mParticles[13].GetBone(), ankle);
  CRagDollMP1::PreRender(pos, modelData);
}

void CPirateRagDollMP1::AlignSpineToChest(CAnimDataMP1& animData, const CVector3f& up) {
  const CSegId chest = mParticles[0].GetBone();
  AlignSpine(animData, animData.Pose_GetBoneParent(chest), chest, up);
}

void CPirateRagDollMP1::RS14_SetConstrainMovementToVerticalAxis(bool constrain) {
  mOnlyVertical = constrain;
  if (constrain) {
    mChestPos = mParticles[0].GetPosition();
    mLeftHipPos = mParticles[11].GetPosition();
    mRightHipPos = mParticles[8].GetPosition();
  }
}
