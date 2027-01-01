#include "Kyoto/Animation/CSolverIK.hpp"

#include "Kyoto/Animation/CAnimMath.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "rstl/new.hpp"
#include "rstl/single_ptr.hpp"

static const CStringHashedCase skSolverName = string_hashed_case_l("SamusIK");

// An axis begins at twice its number: the first three share their zeros.
extern const double skAxisFixing64[18];
extern const float skAxisFixing32[18];
const double skAxisFixing64[18] = {1.0, 0.0, 0.0, 1.0,  0.0, 0.0, 1.0,  0.0, 0.0,
                                   0.0, -1.0, 0.0, 0.0, -1.0, 0.0, 0.0, -1.0, 0.0};
const float skAxisFixing32[18] = {1.f, 0.f, 0.f, 1.f,  0.f, 0.f, 1.f,  0.f, 0.f,
                                  0.f, -1.f, 0.f, 0.f, -1.f, 0.f, 0.f, -1.f, 0.f};

static const float skCloseEnough = 0.001f;

static inline CTransform4f Identity() {
  return CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
}

CTransform4d CNodeInfoIk::Correction4d(const EAxisFix* fix) {
  const double* const left = &skAxisFixing64[fix[0] * 2];
  const double* const up = &skAxisFixing64[fix[1] * 2];
  const double* const forward = &skAxisFixing64[fix[2] * 2];
  return CTransform4d(left[0], up[0], forward[0], 0.0, //
                      left[1], up[1], forward[1], 0.0, //
                      left[2], up[2], forward[2], 0.0);
}

CTransform4f CNodeInfoIk::Correction4f(const EAxisFix* fix) {
  const float* const left = &skAxisFixing32[fix[0] * 2];
  const float* const up = &skAxisFixing32[fix[1] * 2];
  const float* const forward = &skAxisFixing32[fix[2] * 2];
  return CTransform4f(left[0], up[0], forward[0], 0.f, //
                      left[1], up[1], forward[1], 0.f, //
                      left[2], up[2], forward[2], 0.f);
}

CTransform4f CNodeInfoIk::CorrectionInv4f(const EAxisFix* fix) {
  const float* const left = &skAxisFixing32[fix[0] * 2];
  const float* const up = &skAxisFixing32[fix[1] * 2];
  const float* const forward = &skAxisFixing32[fix[2] * 2];
  return CTransform4f(left[0], left[1], left[2], 0.f, //
                      up[0], up[1], up[2], 0.f,       //
                      forward[0], forward[1], forward[2], 0.f);
}

CTransform4f CNodeInfoIk::GetNodeCorrection(const CNodeIK&) const { return Correction4f(mAxisFix); }

CTransform4f CNodeInfoIk::GetNodeCorrectionInv(const CNodeIK&) const { return CorrectionInv4f(mAxisFix); }

CTransform4f CClavicleInfoIK::GetNodeCorrection(const CNodeIK& node) const {
  if (!mCorrection.valid()) {
    const CTransform4f fix = Correction4f(mAxisFix);
    const CNodeIK* const child = static_cast< const CChainIK& >(node).mChild;
    if (child == nullptr) {
      mCorrection = fix;
      return fix;
    }
    // Turned so that it points to the shoulder.
    const CTransform4f fixed = node.mAbs * fix;
    const CVector3f toChild = fixed.GetInverse() * child->mAbs.GetColumn(3);
    const CTransform4f aimed =
        fixed * CQuaternion::ShortestRotationArc(CVector3f::skForwardVector, toChild).BuildTransform4f();
    mCorrection = node.mAbs.GetInverse() * aimed;
  }
  return *mCorrection;
}

CTransform4f CClavicleInfoIK::GetNodeCorrectionInv(const CNodeIK& node) const {
  return GetNodeCorrection(node).GetInverse();
}

CNodeInfoIk::CNodeInfoIk(const CStringHashedCase& name)
: mName(name), mAbsNodeId(-1), mRelNodeId(-1), mAxisFix{kAF_Left, kAF_Up, kAF_Forward} {}

void CNodeInfoIk::SetAxisFix(const EAxisFix* fix) {
  mAxisFix[0] = fix[0];
  mAxisFix[1] = fix[1];
  mAxisFix[2] = fix[2];
}

CNodeInfoIk::~CNodeInfoIk() {}

bool CNodeInfoIk::HasBadIds() const { return mAbsNodeId == uint(-1) || mRelNodeId == uint(-1); }

CAttachInfoIK::CAttachInfoIK(const CStringHashedCase& name)
: CNodeInfoIk(name), mAttachedStateId(-1), mAttachNodeId(-1) {}

bool CAttachInfoIK::HasBadIds() const {
  return CNodeInfoIk::HasBadIds() || mAttachedStateId == uint(-1) || mAttachNodeId == uint(-1);
}

CWristInfoIK::CWristInfoIK(const CStringHashedCase& name) : CAttachInfoIK(name) {}

CAnkleInfoIK::CAnkleInfoIK(const CStringHashedCase& name) : CAttachInfoIK(name) {}

CChainInfoIK::CChainInfoIK(const CStringHashedCase& name)
: CNodeInfoIk(name), mParentNodeId(-1), mParentNodeId2(-1) {}

CElbowInfoIK::CElbowInfoIK(const CStringHashedCase& name) : CChainInfoIK(name) {}

CKneeInfoIK::CKneeInfoIK(const CStringHashedCase& name) : CChainInfoIK(name) {}

CShoulderInfoIK::CShoulderInfoIK(const CStringHashedCase& name) : CChainInfoIK(name) {}

CHipInfoIK::CHipInfoIK(const CStringHashedCase& name) : CChainInfoIK(name) {}

CClavicleInfoIK::CClavicleInfoIK(const CStringHashedCase& name) : CChainInfoIK(name) {}

CNodeIK::CNodeIK(const CNodeInfoIk* info)
: mInfo(info)
, mParent(nullptr)
, mDirty(false)
, mHasTarget(false)
, mAnimated(false)
, mLength(0.f)
, mPosition(0.f, 0.f, 0.f)
, mTarget(0.f, 0.f, 0.f)
, mAbs(Identity())
, mRel(CCoords::sIdentity)
, mCorrected(Identity())
, mSolved(Identity()) {}

CNodeIK::~CNodeIK() { delete mInfo; }

bool CNodeIK::UpdateAnim(CSolverIK& solver, CCharPose& pose) {
  Resolve(solver, pose);
  mAbs = pose.GetAbsTransform(mInfo->mAbsNodeId);
  mRel = pose.GetRelCoords(mInfo->mRelNodeId);
  mCorrected = mAbs * mInfo->GetNodeCorrection(*this);
  mPosition = mCorrected.GetColumn(3);
  mTarget = mPosition;
  if (mParent != nullptr) {
    if (mDirty) {
      mParent->UpdateAnim(solver, pose);
    }
    mLength = (mParent->mPosition - mPosition).Magnitude();
  }
  mDirty = false;
  mAnimated = true;
  return true;
}

bool CNodeIK::SolveUp(CSolverIK& solver, CCharPose& pose) {
  EnsureUpdated(solver, pose);
  return true;
}

bool CNodeIK::SolveDown(CSolverIK& solver, CCharPose& pose) {
  EnsureUpdated(solver, pose);
  return true;
}

bool CNodeIK::SetTargetLocation(const CVector3f& target) {
  mHasTarget = true;
  mTarget = target;
  (mTarget - mPosition).Magnitude(); // never used
  return true;
}

CAttachNodeIK::CAttachNodeIK(const CNodeInfoIk* info)
: CNodeIK(info), mAttached(false), mAttachTransform(Identity()) {}

CWristIK::CWristIK(const CNodeInfoIk* info) : CAttachNodeIK(info) {}

bool CAttachNodeIK::Resolve(CSolverIK& solver, CCharPose& pose) {
  if (mHasTarget) {
    mHasTarget = false;
    if (!mParent->Resolve(solver, pose)) {
      return false;
    }
    mSolved = mAttachTransform;
    mAnimated = false;
    CCoords rel;
    CAnimMath::BuildRelTransformNoScalePropagation(rel, mParent->mSolved, CVector3f::skOneVector, mSolved);
    pose.SetRelCoords(mInfo->mRelNodeId, rel);
  } else if (mAnimated) {
    mSolved = mAbs;
    mAnimated = false;
  }
  return true;
}

bool CAttachNodeIK::UpdateAnim(CSolverIK& solver, CCharPose& pose) {
  CNodeIK::UpdateAnim(solver, pose);
  const CAttachInfoIK& info = static_cast< const CAttachInfoIK& >(*mInfo);
  mAttached = pose.GetStateBit(info.mAttachedStateId);
  mAttachTransform = pose.GetAbsTransform(info.mAttachNodeId);
  return true;
}

bool CAttachNodeIK::SolveUp(CSolverIK& solver, CCharPose& pose) {
  EnsureUpdated(solver, pose);
  if (mAttached) {
    const CVector3f attach = mAttachTransform.GetColumn(3);
    if (!close_enough(attach, mPosition, skCloseEnough)) {
      SetTargetLocation(attach);
      mPosition = mTarget;
      if (CNodeIK* const parent = mParent) {
        parent->EnsureUpdated(solver, pose);
        const CVector3f direction = (parent->mPosition - mPosition).AsNormalized();
        parent->SetTargetLocation(mTarget + direction * mLength);
        parent->SolveUp(solver, pose);
      }
      mPosition = mTarget;
    }
  }
  return true;
}

bool CAttachNodeIK::SolveDown(CSolverIK& solver, CCharPose& pose) {
  EnsureUpdated(solver, pose);
  if (!close_enough(mTarget, mPosition, skCloseEnough)) {
    if (mAttached) {
      // It didn't come out where it is attached: once more.
      mTarget = mPosition;
      solver.AddIteration(this);
    } else {
      mPosition = mTarget;
    }
  }
  return true;
}

void CSolverIK::AddIteration(CNodeIK* node) {
  mNextIteration.reserve_back(1);
  mNextIteration.push_back(node);
}

bool CChainIK::Resolve(CSolverIK& solver, CCharPose& pose) {
  if (mHasTarget) {
    mHasTarget = false;
    const CTransform4f* parent;
    if (mParent == nullptr) {
      parent = pose.GetTransformPtr(static_cast< const CChainInfoIK& >(*mInfo).mParentNodeId);
    } else {
      if (!mParent->Resolve(solver, pose)) {
        return false;
      }
      parent = &mParent->mSolved;
    }
    const CVector3f toChild = mChild->mPosition - mPosition;
    CTransform4f moved = mCorrected;
    moved.SetTranslation(mPosition);
    // Turned so that it points to the next one.
    const CVector3f childFromHere = moved.GetInverse() * mChild->mPosition;
    const CTransform4f aimed =
        moved * CQuaternion::ShortestRotationArc(CVector3f::skForwardVector, childFromHere).BuildTransform4f();
    // The same in the world, never used.
    CQuaternion::ShortestRotationArc(mCorrected.GetColumn(2), toChild).BuildTransform4f() * moved;
    mSolved = aimed * mInfo->GetNodeCorrectionInv(*this);
    mAnimated = false;
    CCoords rel;
    CAnimMath::BuildRelTransformNoScalePropagation(rel, *parent, CVector3f::skOneVector, mSolved);
    pose.SetRelCoords(mInfo->mRelNodeId, rel);
  } else if (mAnimated) {
    mSolved = mAbs;
    mAnimated = false;
  }
  return true;
}

CChainIK::CChainIK(const CNodeInfoIk* info) : CNodeIK(info), mChild(nullptr) {}

bool CChainIK::SolveUp(CSolverIK& solver, CCharPose& pose) {
  EnsureUpdated(solver, pose);
  if (!close_enough(mTarget, mPosition, skCloseEnough)) {
    if (CNodeIK* const parent = mParent) {
      mPosition = mTarget;
      parent->EnsureUpdated(solver, pose);
      const CVector3f direction = (parent->mPosition - mPosition).AsNormalized();
      parent->SetTargetLocation(mPosition + direction * mLength);
      parent->SolveUp(solver, pose);
    } else {
      solver.AddIteration(this);
    }
  }
  return true;
}

bool CChainIK::SolveDown(CSolverIK& solver, CCharPose& pose) {
  EnsureUpdated(solver, pose);
  if (mParent == nullptr) {
    mTarget = mPosition; // it stays where it is
  } else if (close_enough(mTarget, mPosition, skCloseEnough)) {
    return true;
  }
  if (CNodeIK* const child = mChild) {
    child->EnsureUpdated(solver, pose);
    const CVector3f direction = (child->mPosition - mPosition).AsNormalized();
    child->SetTargetLocation(mPosition + direction * mChild->mLength);
    child->SolveDown(solver, pose);
  }
  return true;
}

CElbowIK::CElbowIK(const CNodeInfoIk* info) : CChainIK(info) {}

CShoulderIK::CShoulderIK(const CNodeInfoIk* info) : CChainIK(info) {}

CClavicleIK::CClavicleIK(const CNodeInfoIk* info) : CChainIK(info) {}

CAnkleIK::CAnkleIK(const CNodeInfoIk* info) : CAttachNodeIK(info) {}

bool CAnkleIK::UpdateAnim(CSolverIK& solver, CCharPose& pose) { return CAttachNodeIK::UpdateAnim(solver, pose); }

CKneeIK::CKneeIK(const CNodeInfoIk* info) : CChainIK(info) {}

CHipIK::CHipIK(const CNodeInfoIk* info) : CChainIK(info) {}

CSolverIK::CSolverIK() : CCharSolver(skSolverName) {}

CSolverIK::~CSolverIK() {
  for (int i = 0; i < mNodes.size(); ++i) {
    if (CNodeIK* const node = mNodes[i]) {
      mNodes[i] = nullptr;
      delete node;
    }
  }
}

bool CSolverIK::Process(CChar& chr) {
  CCharPose& pose = *chr.Pose();
  Solve(pose);
  if (pose.HasUpdateFlags(CCharPose::kUF_Absolute)) {
    pose.ClearUpdateFlags(CCharPose::kUF_Absolute);
    NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, pose.Ext().mAbsOps, pose.GetSpace(CCharPose::kS_Absolute),
                             pose.GetSpace(CCharPose::kS_Relative));
  }
  return true;
}

bool CSolverIK::Solve(CCharPose& pose) {
  if (!IsEnabled()) {
    return true;
  }
  for (CNodeIK* node : mNodes) {
    node->mDirty = true;
    node->mHasTarget = false;
  }
  mSolving.clear();
  mSolving.reserve(mEnds.size());
  for (CNodeIK* node : mEnds) {
    mSolving.push_back(node);
  }
  // From the ends to the bodies, what didn't fit back to the ends, three times at most.
  for (int i = 3; i != 0; --i) {
    for (CNodeIK* node : mSolving) {
      node->SolveUp(*this, pose);
    }
    if (mNextIteration.empty()) {
      break;
    }
    mSolving.clear();
    mSolving.reserve(mNextIteration.size());
    for (CNodeIK* node : mNextIteration) {
      mSolving.push_back(node);
    }
    mNextIteration.clear();
    for (CNodeIK* node : mSolving) {
      node->SolveDown(*this, pose);
    }
    if (mNextIteration.empty()) {
      break;
    }
    mSolving.clear();
    mSolving.reserve(mNextIteration.size());
    for (CNodeIK* node : mNextIteration) {
      mSolving.push_back(node);
    }
    mNextIteration.clear();
  }
  for (CNodeIK* node : mNodes) {
    node->Resolve(*this, pose);
  }
  return true;
}

static const CNodeInfoIk::EAxisFix skRightSide[3] = {CNodeInfoIk::kAF_Back, CNodeInfoIk::kAF_Down,
                                                     CNodeInfoIk::kAF_Right};
static const CNodeInfoIk::EAxisFix skLeftSide[3] = {CNodeInfoIk::kAF_Back, CNodeInfoIk::kAF_Up,
                                                    CNodeInfoIk::kAF_Left};

static inline void FindNode(CNodeInfoIk& node, const CCharInfo::SAbsContext& abs, const CCharInfo::SAnimContext& rel) {
  node.mAbsNodeId = abs.mNodes->GetNodeIdByName(node.GetName());
  node.mRelNodeId = rel.mNodes->GetNodeIdByName(node.GetName());
}

static inline void FindAttachment(CAttachInfoIK& node, const CCharInfo::SAbsContext& abs, const char* state,
                                  const char* attach) {
  node.mAttachedStateId = abs.mNodes->GetNodeIdByName(string_hashed_case_l(state));
  node.mAttachNodeId = abs.mNodes->GetNodeIdByName(string_hashed_case_l(attach));
}

static inline void FindParent(CChainInfoIK& node, const CCharInfo::SAbsContext& abs, const CStringHashedCase& name) {
  node.mParentNodeId = abs.mNodes->GetNodeIdByName(name);
  node.mParentNodeId2 = abs.mNodes->GetNodeIdByName(name);
}

static inline void Connect(CNodeIK& child, CChainIK& parent) {
  parent.mChild = &child;
  child.mParent = &parent;
}

CSolverIK* CSolverIK::Build(const CCharInfo& info) {
  const CCharInfo::SAbsContext& abs = info.GetAbsContext();
  if (static_cast< signed char >(abs.x3c_) < 0) {
    return nullptr;
  }
  const CCharInfo::SAnimContext& rel = info.GetAnimContext();
  rstl::single_ptr< CSolverIK > solver(new CSolverIK());

  // The right arm. Without it there is no solver, and what was made of it is lost.
  CWristInfoIK* const wristInfoR = NEW CWristInfoIK(string_hashed_case_l("wrist_r_bind"));
  FindNode(*wristInfoR, abs, rel);
  FindAttachment(*wristInfoR, abs, "wrist_r_attached", "wrist_r_bind.alt.handlebar_attach_r_bind");
  if (wristInfoR->HasBadIds()) {
    return nullptr;
  }
  CWristIK* const wristR = NEW CWristIK(wristInfoR);
  solver->AddNode(wristR);
  solver->mEnds.reserve_back(1);
  solver->mEnds.push_back(wristR);

  CElbowInfoIK* const elbowInfoR = NEW CElbowInfoIK(string_hashed_case_l("elbow_r_bind"));
  FindNode(*elbowInfoR, abs, rel);
  if (elbowInfoR->HasBadIds()) {
    return nullptr;
  }
  elbowInfoR->SetAxisFix(skRightSide);
  CElbowIK* const elbowR = NEW CElbowIK(elbowInfoR);
  Connect(*wristR, *elbowR);
  solver->AddNode(elbowR);

  CShoulderInfoIK* const shoulderInfoR = NEW CShoulderInfoIK(string_hashed_case_l("shoulder_r_bind"));
  FindNode(*shoulderInfoR, abs, rel);
  if (shoulderInfoR->HasBadIds()) {
    return nullptr;
  }
  shoulderInfoR->SetAxisFix(skRightSide);
  CShoulderIK* const shoulderR = NEW CShoulderIK(shoulderInfoR);
  Connect(*elbowR, *shoulderR);
  solver->AddNode(shoulderR);

  CClavicleInfoIK* const clavicleInfoR = NEW CClavicleInfoIK(string_hashed_case_l("clavicle_r_bind"));
  FindNode(*clavicleInfoR, abs, rel);
  CClavicleIK* clavicleR;
  {
    const CStringHashedCase parent = string_hashed_case_l("spine_04_bind");
    FindParent(*clavicleInfoR, abs, parent);
    if (clavicleInfoR->HasBadIds()) {
      return nullptr;
    }
    clavicleInfoR->SetAxisFix(skRightSide);
    clavicleR = NEW CClavicleIK(clavicleInfoR);
    Connect(*shoulderR, *clavicleR);
  }
  solver->AddNode(clavicleR);

  // The left arm. From here on nothing is checked.
  CWristInfoIK* const wristInfoL = NEW CWristInfoIK(string_hashed_case_l("wrist_l_bind"));
  FindNode(*wristInfoL, abs, rel);
  FindAttachment(*wristInfoL, abs, "wrist_l_attached", "wrist_l_bind.alt.handlebar_attach_l_bind");
  CWristIK* const wristL = NEW CWristIK(wristInfoL);
  solver->AddNode(wristL);
  solver->mEnds.reserve_back(1);
  solver->mEnds.push_back(wristL);

  CElbowInfoIK* const elbowInfoL = NEW CElbowInfoIK(string_hashed_case_l("elbow_l_bind"));
  FindNode(*elbowInfoL, abs, rel);
  elbowInfoL->SetAxisFix(skLeftSide);
  CElbowIK* const elbowL = NEW CElbowIK(elbowInfoL);
  Connect(*wristL, *elbowL);
  solver->AddNode(elbowL);

  CShoulderInfoIK* const shoulderInfoL = NEW CShoulderInfoIK(string_hashed_case_l("shoulder_l_bind"));
  FindNode(*shoulderInfoL, abs, rel);
  shoulderInfoL->SetAxisFix(skLeftSide);
  CShoulderIK* const shoulderL = NEW CShoulderIK(shoulderInfoL);
  Connect(*elbowL, *shoulderL);
  solver->AddNode(shoulderL);

  CClavicleInfoIK* const clavicleInfoL = NEW CClavicleInfoIK(string_hashed_case_l("clavicle_l_bind"));
  FindNode(*clavicleInfoL, abs, rel);
  CClavicleIK* clavicleL;
  {
    const CStringHashedCase parent = string_hashed_case_l("spine_04_bind");
    FindParent(*clavicleInfoL, abs, parent);
    clavicleInfoL->SetAxisFix(skLeftSide);
    clavicleL = NEW CClavicleIK(clavicleInfoL);
    Connect(*shoulderL, *clavicleL);
  }
  solver->AddNode(clavicleL);

  // The right leg.
  CAnkleInfoIK* const ankleInfoR = NEW CAnkleInfoIK(string_hashed_case_l("ankle_r_bind"));
  FindNode(*ankleInfoR, abs, rel);
  FindAttachment(*ankleInfoR, abs, "foot_r_attached", "ankle_r_bind.alt.foot_rest_r_bind");
  CAnkleIK* const ankleR = NEW CAnkleIK(ankleInfoR);
  solver->AddNode(ankleR);
  solver->mEnds.reserve_back(1);
  solver->mEnds.push_back(ankleR);

  CKneeInfoIK* const kneeInfoR = NEW CKneeInfoIK(string_hashed_case_l("knee_r_bind"));
  FindNode(*kneeInfoR, abs, rel);
  kneeInfoR->SetAxisFix(skRightSide);
  CKneeIK* const kneeR = NEW CKneeIK(kneeInfoR);
  Connect(*ankleR, *kneeR);
  solver->AddNode(kneeR);

  CHipInfoIK* const hipInfoR = NEW CHipInfoIK(string_hashed_case_l("hip_r_bind"));
  FindNode(*hipInfoR, abs, rel);
  CHipIK* hipR;
  {
    const CStringHashedCase parent = string_hashed_case_l("pelvis_bind");
    FindParent(*hipInfoR, abs, parent);
    hipInfoR->SetAxisFix(skRightSide);
    hipR = NEW CHipIK(hipInfoR);
    Connect(*kneeR, *hipR);
  }
  solver->AddNode(hipR);

  // The left leg.
  CAnkleInfoIK* const ankleInfoL = NEW CAnkleInfoIK(string_hashed_case_l("ankle_l_bind"));
  FindNode(*ankleInfoL, abs, rel);
  FindAttachment(*ankleInfoL, abs, "foot_l_attached", "ankle_l_bind.alt.foot_rest_l_bind");
  CAnkleIK* const ankleL = NEW CAnkleIK(ankleInfoL);
  solver->AddNode(ankleL);
  solver->mEnds.reserve_back(1);
  solver->mEnds.push_back(ankleL);

  CKneeInfoIK* const kneeInfoL = NEW CKneeInfoIK(string_hashed_case_l("knee_l_bind"));
  FindNode(*kneeInfoL, abs, rel);
  kneeInfoL->SetAxisFix(skLeftSide);
  CKneeIK* const kneeL = NEW CKneeIK(kneeInfoL);
  Connect(*ankleL, *kneeL);
  solver->AddNode(kneeL);

  CHipInfoIK* const hipInfoL = NEW CHipInfoIK(string_hashed_case_l("hip_l_bind"));
  FindNode(*hipInfoL, abs, rel);
  CHipIK* hipL;
  {
    const CStringHashedCase parent = string_hashed_case_l("pelvis_bind");
    FindParent(*hipInfoL, abs, parent);
    hipInfoL->SetAxisFix(skLeftSide);
    hipL = NEW CHipIK(hipInfoL);
    Connect(*kneeL, *hipL);
  }
  solver->AddNode(hipL);
  return solver.release();
}

void CSolverIK::Enable(bool enable) { SetIsEnabled(enable); }

bool CSolverIK::Resolve(CCharPose& pose) {
  for (CNodeIK* node : mNodes) {
    node->Resolve(*this, pose);
  }
  return true;
}

CNodeIK* CSolverIK::GetNodeByAbsNodeId(uint id) const {
  for (int i = 0; i < mNodes.size(); ++i) {
    CNodeIK* const node = mNodes[i];
    if (node->mInfo->mAbsNodeId == id) {
      return node;
    }
  }
  return nullptr;
}
