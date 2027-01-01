#include "Kyoto/Animation/NRagdoll.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Animation/CAnimMath.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CFlyingPirateRagdoll.hpp"
#include "MetroidPrime/CSpacePirateRagdoll.hpp"

namespace NRagdoll {

SNodeInfo::SNodeInfo()
: mName(nullptr), mIndex(-1), xc_(false), mParent(nullptr), mChildren(), mHash(0), x44_(0x7fffffff)
, mRelNode(0x7fffffff), mAbsNode(0x7fffffff) {}

bool SNodeInfo::AddChild(SNodeInfo* child) {
  for (SNodeInfo*& slot : mChildren) {
    if (slot == nullptr) {
      slot = child;
      return true;
    }
  }
  return false;
}

SBoneNode::SBoneNode()
: mInfo(nullptr), mAbs(CTransform4f::skIdentity), mRel(CCoords::sIdentity), mRelPrime(CCoords::sIdentity) {}

bool SBoneNode::InitRelPrime(const CChar& chr) {
  if (mInfo->mRelNode == -1 && mInfo->mParent != nullptr && mInfo->mParent->mRelNode != -1) {
    const CCoords* const parent = chr.GetPose().GetCoordsPtr(mInfo->mParent->mRelNode);
    const CTransform4f* const parentAbs = chr.GetPose().GetTransformPtr(mInfo->mParent->mAbsNode);
    const CTransform4f* const abs = chr.GetPose().GetTransformPtr(mInfo->mAbsNode);
    SolveRelativeExt(*parentAbs, *abs, mRelPrime, parent->mScale);
    return true;
  }
  return false;
}

void SBoneNode::SolveRelativeExt(const CTransform4f& parent, const CTransform4f& xf, CCoords& out,
                                 const CVector3f& parentScale) {
  const CTransform4f inverse = parent.GetInverse();
  const CVector3f translation = inverse * xf.GetTranslation();
  const CMatrix3f m = inverse.BuildMatrix3f() * xf.BuildMatrix3f();
  const float x = parentScale.GetX();
  const float y = parentScale.GetY();
  const float z = parentScale.GetZ();
  const CMatrix3f matrix(m.Get(0, 0) * x, m.Get(0, 1) * x, m.Get(0, 2) * x, m.Get(1, 0) * y, m.Get(1, 1) * y,
                         m.Get(1, 2) * y, m.Get(2, 0) * z, m.Get(2, 1) * z, m.Get(2, 2) * z);
  CMatrix3f rotation;
  CVector3f scale;
  CMatrix3f::ExtractScale(matrix, &rotation, &scale);
  out = CCoords(CQuaternion::FromMatrix(rotation), scale, translation);
}

bool SBoneNode::LoadAbsRel(const CChar& chr) {
  if (mInfo->mAbsNode != -1) {
    mAbs = chr.GetAbsTransform(mInfo->mAbsNode);
  }
  mRel = mInfo->mRelNode == -1 ? mRelPrime : chr.GetRelCoords(mInfo->mRelNode);
  return true;
}

bool SBoneNode::Prime(const CChar& chr) {
  if (mInfo->mAbsNode != -1) {
    mAbs = chr.GetAbsTransform(mInfo->mAbsNode);
  }
  if (mInfo->mRelNode != -1) {
    mRel = mRelPrime = chr.GetRelCoords(mInfo->mRelNode);
  } else if (mInfo->mParent == nullptr) {
    mRel = mRelPrime = CCoords::Convert(mAbs);
  } else {
    return false;
  }
  return true;
}

void SBoneNode::SlerpRel(const CChar& chr, float t) {
  mRel.mRotation = CQuaternion::Slerp(chr.GetPose().GetCoordsPtr(mInfo->mRelNode)->mRotation, mRel.mRotation, t);
}

bool SBoneNode::Commit(CChar& chr) {
  if (mInfo->mRelNode != -1) {
    chr.Pose()->SetRelCoords(mInfo->mRelNode, mRel);
  }
  return true;
}

bool SBoneNode::CommitAbs(CChar& chr) {
  if (mInfo->mAbsNode != -1) {
    *const_cast< CTransform4f* >(chr.Pose()->GetTransformPtr(mInfo->mAbsNode)) = mAbs;
  }
  return true;
}

bool SBoneNode::Confirm(const CChar&) { return true; }

void SBoneNode::StoreRelCoords(const CCoords& coords) { mRel = coords; }

void SBoneNode::SolveRelative(const CTransform4f& xf, CCoords& out) const {
  SolveRelativeExt(mAbs, xf, out, mRel.mScale);
}

void SBoneNode::SetAbsTransform(const CTransform4f& xf) {
  mAbs = xf;
  if (mInfo->mParent != nullptr) {
    Parent().SolveRelative(mAbs, mRel);
  } else {
    mRel = CCoords::Convert(mAbs);
  }
}

// The coordinates as a matrix, without the parent's scale.
static inline CTransform4f BuildUnscaled(const CCoords& coords, const CVector3f& parentScale) {
  const float sx = coords.mScale.GetX();
  const float sy = coords.mScale.GetY();
  const float sz = coords.mScale.GetZ();
  const float ix = FastReciprocalF(parentScale.GetX());
  const float iy = FastReciprocalF(parentScale.GetY());
  const float iz = FastReciprocalF(parentScale.GetZ());
  const float w = coords.mRotation.GetScalar();
  const float x = coords.mRotation.AxisX();
  const float y = coords.mRotation.AxisY();
  const float z = coords.mRotation.AxisZ();
  const float x2 = x + x;
  const float y2 = y + y;
  const float z2 = z + z;
  const float yy = 1.f - y * y2;
  const float xx = 1.f - x * x2;
  const float zz = z * z2;
  const float wz = w * z2;
  const CVector3f& t = coords.mTranslation;
  return CTransform4f((yy - zz) * (sx * ix), (x2 * y - wz) * (sy * ix), (x2 * z + w * y2) * (sz * ix), t.GetX(),
                      (x2 * y + wz) * (sx * iy), (xx - zz) * (sy * iy), (y2 * z - w * x2) * (sz * iy), t.GetY(),
                      (x2 * z - w * y2) * (sx * iz), (w * x2 + y2 * z) * (sy * iz), (xx - y * y2) * (sz * iz),
                      t.GetZ());
}

void SBoneNode::SolveAbsTransformFromRel() {
  if (mInfo->mParent == nullptr) {
    mAbs = mRel.BuildTransform();
    return;
  }
  const SBoneNode& parent = Parent();
  mAbs = parent.mAbs * BuildUnscaled(mRel, mInfo->mParent->mRelNode == -1 ? parent.mAbs.ExtractAxisScale()
                                                                         : parent.mRel.mScale);
}

void SBoneNode::StoreAbsTransform(const CTransform4f& xf) { mAbs = xf; }

SSkelInfo::SSkelInfo(int count) : mNodes(nullptr), mCount(count) {
  if (int(count * sizeof(SNodeInfo)) > 0) {
    mNodes = static_cast< SNodeInfo* >(
        CMemoryPooled::AllocPooled(uint(count * sizeof(SNodeInfo)), false, IAllocator::ECategory(10), nullptr));
  }
  for (int i = 0; i < count; ++i) {
    new (&mNodes[i]) SNodeInfo();
  }
}

bool SSkelInfo::AddNodeFromNameSet(const CChar& chr, const CStringHashedCase* names, int index, int parent) {
  return InternalAddNode(chr, &names[index], index, parent);
}

bool SSkelInfo::InternalAddNode(const CChar& chr, const CStringHashedCase* name, int index, int parent) {
  mNodes[index].mName = name;
  mNodes[index].mIndex = index;
  if (parent >= 0) {
    mNodes[index].mParent = &mNodes[parent];
    if (!mNodes[parent].AddChild(&mNodes[index])) {
      return false;
    }
  }
  mNodes[index].mHash = name->GetHash();
  SNodeInfo& node = mNodes[index];
  int found = 0;
  found += (node.x44_ = chr.GetNodeIdByHash(node.mHash, NAnim::EAttrSpace(0))) != -1;
  found += (node.mRelNode = chr.GetNodeIdByHash(node.mHash, NAnim::EAttrSpace(2))) != -1;
  found += (node.mAbsNode = chr.GetNodeIdByHash(node.mHash, NAnim::EAttrSpace(3))) != -1;
  return found != 0;
}

bool SSkelInfo::InitNodes(const CChar&, rstl::vector< SBoneNode >& bones) {
  bones.resize(mCount);
  for (int i = 0; i < mCount; ++i) {
    bones[i].mInfo = &mNodes[i];
  }
  return true;
}

SRagdollInfo::SRagdollInfo(int count, const CStringHashedCase* names, int particles, const int* particleNodes,
                           const int* nodeParticles)
: mSkeleton(count), mRefCount(0), mCount(count), mNames(names), mParticleCount(particles), mParticleNodes(particleNodes)
, mNodeParticles(nodeParticles) {}

SRagdollInfo::~SRagdollInfo() {}

void SRagdollInfo::intrusive_dec_ref(SRagdollInfo* info) {
  if (__atomic_fetch_sub(&info->mRefCount, 1, __ATOMIC_ACQ_REL) == 1 && info != nullptr) {
    delete info;
  }
}

SRagdollInst::SRagdollInst(const CChar& chr, const rstl::intrusive_ptr< SRagdollInfo >& info)
: mRefCount(0), mChar(&chr), mInfo(info), mParticlesChanged(true), mModelToWorld(CTransform4f::skIdentity) {
  mParticles.resize(info->mParticleCount);
  mLocalParticles.resize(info->mParticleCount);
}

SRagdollInst::~SRagdollInst() {}

SModule::~SModule() {}

void SRagdollInst::intrusive_dec_ref(SRagdollInst* inst) {
  if (__atomic_fetch_sub(&inst->mRefCount, 1, __ATOMIC_ACQ_REL) == 1 && inst != nullptr) {
    inst->~SRagdollInst();
    CMemoryPooled::FreePooled(inst);
  }
}

SRagdollInst* SRagdollInst::New(const CChar& chr, const rstl::intrusive_ptr< SRagdollInfo >& info) {
  void* const memory = CMemoryPooled::AllocPooled(sizeof(SRagdollInst), true, IAllocator::ECategory(10), nullptr);
  SRagdollInst* const inst = new (memory) SRagdollInst(chr, info);
  inst->Init(chr);
  return inst;
}

bool SRagdollInst::Init(const CChar& chr) {
  mInfo->mSkeleton.InitNodes(chr, mBones);
  return true;
}

bool SRagdollInst::InitModules(const CChar&) { return mRoot.Init(*this); }

bool SRootModule::Init(SRagdollInst& inst) {
  if (mRootNode < 0 || mHipNode < 0 || x8_ < 0 || xc_ < 0) {
    return false;
  }
  mSpine = &inst.mSpine;
  if (!mSpine->Init(inst)) {
    return false;
  }
  mLeftLeg = &inst.x3d8_;
  if (!mLeftLeg->Init(inst)) {
    return false;
  }
  mRightLeg = &inst.x478_;
  return mRightLeg->Init(inst);
}

bool SRagdollInst::SetParticlePosWorld(int particle, const CVector3f& pos) {
  mParticles[particle] = pos;
  mParticlesChanged = true;
  return true;
}

void SRagdollInst::SolveLocalPos(const CChar& chr) {
  mModelToWorld = chr.GetModelToWorld();
  const CTransform4f inverse = mModelToWorld.GetInverse();
  for (int i = 0; i < int(mParticles.size()); ++i) {
    mLocalParticles[i] = inverse * mParticles[i];
  }
}

bool SRagdollInst::ResolveUpAbsFromRelPrime(const SNodeInfo* node, const SNodeInfo* top) {
  if (node != top) {
    if (node->mParent != top) {
      ResolveUpAbsFromRelPrime(node->mParent, top);
    }
    SBoneNode& bone = mBones[node->mIndex];
    bone.ResetToPrime();
    bone.SolveAbsTransformFromRel();
  }
  return true;
}

bool SRagdollInst::Prime(const CChar& chr) {
  if (mParticlesChanged) {
    SolveLocalPos(chr);
  }
  for (int i = 0; i < int(mBones.size()); ++i) {
    if (!mBones[i].Prime(chr)) {
      return false;
    }
  }
  return mRoot.Prime(chr, *this);
}

// A frame with x from a to b and z across x and the way from their middle to that of c and d.
static inline CTransform4f BuildFrame(const CVector3f& a, const CVector3f& b, const CVector3f& c, const CVector3f& d) {
  const CVector3f middle = (a + b) * 0.5f;
  const CVector3f x = (b - a).AsNormalized();
  const CVector3f z = CVector3f::Cross(x, (c + d) * 0.5f - middle).AsNormalized();
  const CVector3f y = CVector3f::Cross(z, x).AsNormalized();
  return CTransform4f::FromColumns(x, y, z, middle);
}

bool SRootModule::Prime(const CChar& chr, SRagdollInst& inst) {
  const CTransform4f frame =
      BuildFrame(inst.mBones[x18_].mAbs.GetTranslation(), inst.mBones[x1c_].mAbs.GetTranslation(),
                 inst.mBones[x10_].mAbs.GetTranslation(), inst.mBones[x14_].mAbs.GetTranslation());
  const CTransform4f hip = inst.mBones[mHipNode].mAbs;
  mPrime = frame.GetInverse() * hip;
  return mSpine->Prime(chr, inst) && mLeftLeg->Prime(chr, inst) && mRightLeg->Prime(chr, inst);
}

bool SRagdollInst::Solve(CChar& chr) {
  if (mParticlesChanged) {
    SolveLocalPos(chr);
  }
  if (!mRoot.Solve(chr, *this, nullptr)) {
    return false;
  }
  for (int i = 0; i < int(mBones.size()); ++i) {
    mBones[i].Commit(chr);
  }
  CCharPose& pose = *chr.Pose();
  if (pose.HasUpdateFlags(CCharPose::kUF_Absolute)) {
    pose.ClearUpdateFlags(CCharPose::kUF_Absolute);
    NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, pose.Ext().mAbsOps, pose.GetSpace(CCharPose::kS_Absolute),
                             pose.GetSpace(CCharPose::kS_Relative));
  }
  return true;
}

bool SRootModule::Solve(CChar& chr, SRagdollInst& inst, const CTransform4f*) {
  const CTransform4f xf = BuildRefTransform(chr, inst) * mPrime;
  inst.mBones[mRootNode].SetAbsTransform(xf);
  inst.mBones[mHipNode].StoreAbsTransform(xf);
  inst.mBones[x8_].SolveAbsTransformFromRel();
  inst.mBones[xc_].SolveAbsTransformFromRel();
  if (!mSpine->Solve(chr, inst, nullptr)) {
    return false;
  }
  const CTransform4f inverse = inst.mBones[xc_].mAbs.GetInverse();
  return mLeftLeg->Solve(chr, inst, &inverse) && mRightLeg->Solve(chr, inst, &inverse);
}

// Puts a bone where its particle is.
static inline void MoveToParticle(SBoneNode& bone, SRagdollInst& inst, int particle, const CTransform4f* parentInverse) {
  const CTransform4f& parent = inst.mBones[bone.mInfo->mParent->mIndex].mAbs;
  CTransform4f inverse;
  if (parentInverse == nullptr) {
    inverse = parent.GetInverse();
    parentInverse = &inverse;
  }
  bone.mRel.mTranslation = *parentInverse * inst.mLocalParticles[particle];
  bone.mAbs.SetTranslation(parent * bone.mRel.mTranslation);
}

// The turn that is missing from the first pose to one in which the axis points along v.
static inline CQuaternion GetTurn(const CVector3f& axis, const CQuaternion& prime, const CVector3f& v) {
  CQuaternion arc;
  if (!CAnimMath::ShortestArc_SafePreNorm(arc, axis, v.AsNormalized())) {
    arc = prime;
  }
  return CQuaternion::Multiply(arc, CQuaternion(prime.GetScalar(), -prime.AxisX(), -prime.AxisY(), -prime.AxisZ()));
}

SPointModule::SPointModule() : mNode(0), mNext(nullptr) {}

bool SPointModule::Init(SRagdollInst& inst) {
  return (!mParticle.mSet || mParticle.mIndex >= 0) && (mNext == nullptr || mNext->Init(inst));
}

bool SPointModule::Prime(const CChar& chr, SRagdollInst& inst) {
  return mNext == nullptr || mNext->Prime(chr, inst);
}

bool SPointModule::Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) {
  SBoneNode& bone = inst.mBones[mNode];
  bone.ResetToPrime();
  bone.SolveAbsTransformFromRel();
  if (mParticle.mSet) {
    MoveToParticle(bone, inst, mParticle.mIndex, parentInverse);
  }
  return mNext == nullptr || mNext->Solve(chr, inst, nullptr);
}

SPointAtModule::SPointAtModule()
: mNode(0), mTarget(nullptr), mAxis(0.f, 0.f, 1.f), mPrime(1.f, 0.f, 0.f, 0.f) {}

bool SPointAtModule::Init(SRagdollInst& inst) {
  return mNode >= 0 && (!mParticle.mSet || mParticle.mIndex >= 0) && mTarget != nullptr && mTarget->mParticle.mSet &&
         mTarget->Init(inst);
}

bool SPointAtModule::Prime(const CChar& chr, SRagdollInst& inst) {
  const SBoneNode& bone = inst.mBones[mNode];
  const SBoneNode& target = inst.mBones[mTarget->mNode];
  const CVector3f v = target.mInfo->mParent->mIndex == mNode
                          ? target.mRelPrime.mTranslation
                          : bone.mAbs.GetInverse() * target.mAbs.GetTranslation();
  return CAnimMath::ShortestArc_SafePreNorm(mPrime, mAxis,
                                            CVector3f::ByElementMultiply(v, bone.mRel.mScale).AsNormalized()) &&
         mTarget->Prime(chr, inst);
}

bool SPointAtModule::Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) {
  SBoneNode& bone = inst.mBones[mNode];
  bone.ResetToPrime();
  bone.SolveAbsTransformFromRel();
  if (mParticle.mSet) {
    MoveToParticle(bone, inst, mParticle.mIndex, parentInverse);
  }
  const CVector3f v = bone.mAbs.GetInverse() * inst.mLocalParticles[mTarget->mParticle.mIndex];
  const CQuaternion turn = GetTurn(mAxis, mPrime, CVector3f::ByElementMultiply(v, bone.mRel.mScale));
  turn.TransformInv(v); // the game doesn't use it either
  bone.mRel.mRotation = CQuaternion::Multiply(bone.mRelPrime.mRotation, turn).BuildNormalized();
  bone.SolveAbsTransformFromRel();
  inst.ResolveUpAbsFromRelPrime(inst.mBones[mTarget->mNode].mInfo->mParent, bone.mInfo);
  return mTarget->Solve(chr, inst, nullptr);
}

SHackedShoulderModule::SHackedShoulderModule()
: mFirstNode(-1), mNode(-1), mTarget(nullptr), mAxis(0.f, 0.f, 1.f), mPrime(1.f, 0.f, 0.f, 0.f), mStretchAxis(0) {}

bool SHackedShoulderModule::Init(SRagdollInst& inst) {
  if (mTarget == nullptr) {
    return false;
  }
  const int target = inst.mBones[mTarget->mNode].mInfo->mIndex;
  const SNodeInfo* node = inst.mBones[mFirstNode].mInfo;
  do {
    if (node->mIndex == target) {
      mStretchAxis = 0;
      if (__builtin_fabsf(mAxis.GetY()) > __builtin_fabsf(mAxis.GetX())) {
        mStretchAxis = 1;
      }
      // Against x even if y is longer, as in the game.
      if (__builtin_fabsf(mAxis.GetZ()) > __builtin_fabsf(mAxis.GetX())) {
        mStretchAxis = 2;
      }
      return mTarget->Init(inst);
    }
    mNodes.push_back(node->mIndex);
    node = inst.mBones[node->mIndex].mInfo->mChildren[0];
  } while (node != nullptr);
  return false;
}

bool SHackedShoulderModule::Prime(const CChar& chr, SRagdollInst& inst) {
  const CVector3f v = CVector3f::ByElementMultiply(inst.mBones[mTarget->mNode].mRelPrime.mTranslation,
                                                   inst.mBones[mNode].mRel.mScale);
  return CAnimMath::ShortestArc_SafePreNorm(mPrime, mAxis, v.AsNormalized()) && mTarget->Prime(chr, inst);
}

bool SHackedShoulderModule::Solve(CChar& chr, SRagdollInst& inst, const CTransform4f*) {
  for (int i = 0; i < int(mNodes.size()); ++i) {
    SBoneNode& bone = inst.mBones[mNodes[i]];
    bone.ResetToPrime();
    bone.SolveAbsTransformFromRel();
  }
  SBoneNode& bone = inst.mBones[mNode];
  const SBoneNode& target = inst.mBones[mTarget->mNode];
  const CVector3f v = CVector3f::ByElementMultiply(
      bone.mAbs.GetInverse() * inst.mLocalParticles[mTarget->mParticle.mIndex], bone.mRelPrime.mScale);
  const CQuaternion turn = GetTurn(mAxis, mPrime, v);
  const CVector3f from = target.mRelPrime.mTranslation;
  const CVector3f to = turn.TransformInv(v);
  bone.mRel.mRotation = CQuaternion::Multiply(bone.mRelPrime.mRotation, turn).BuildNormalized();
  bone.mRel.mScale = CVector3f(1.f, 1.f, 1.f);
  bone.mRel.mScale[mStretchAxis] = to[mStretchAxis] / from[mStretchAxis];
  bone.SolveAbsTransformFromRel();
  return mTarget->Solve(chr, inst, nullptr);
}

SSpineModule::SSpineModule()
: mLowerNode(-1), mUpperNode(-1), mNeckNode(-1), mTopNode(-1), mLeftNode(-1), mRightNode(-1)
, mLowerPrime(1.f, 0.f, 0.f, 0.f), mUpperPrime(1.f, 0.f, 0.f, 0.f), mNeckPrime(1.f, 0.f, 0.f, 0.f) {}

bool SSpineModule::Init(SRagdollInst& inst) {
  if (mLowerNode < 0 || mUpperNode < 0 || mNeckNode < 0) {
    return false;
  }
  x50_ = &inst.xf8_;
  return x50_->Init(inst) && x58_ != nullptr && x58_->Init(inst) && x60_ != nullptr && x60_->Init(inst);
}

bool SSpineModule::Prime(const CChar& chr, SRagdollInst& inst) {
  const SBoneNode& lower = inst.mBones[mLowerNode];
  const CVector3f toTop = CVector3f::ByElementMultiply(
      lower.mAbs.GetInverse() * inst.mBones[mTopNode].mAbs.GetTranslation(), lower.mRel.mScale);
  if (!CAnimMath::ShortestArc_SafePreNorm(mLowerPrime, CVector3f::skLeftVector,
                                          toTop.AsNormalized().AsNormalized())) {
    return false;
  }

  const CVector3f left = inst.mBones[mLeftNode].mAbs.GetTranslation();
  const CVector3f right = inst.mBones[mRightNode].mAbs.GetTranslation();
  const SBoneNode& neck = inst.mBones[mNeckNode];
  const CTransform4f neckInverse = neck.mAbs.GetInverse();
  const CVector3f b = CVector3f::ByElementMultiply(neckInverse * right, neck.mRel.mScale);
  const CVector3f a = CVector3f::ByElementMultiply(neckInverse * left, neck.mRel.mScale);
  const CVector3f middle = (b + a) * 0.5f;
  const CVector3f x = (b - a).AsNormalized();
  const CVector3f z = CVector3f::Cross(x, middle.AsNormalized()).AsNormalized();
  const CVector3f y = CVector3f::Cross(z, x).AsNormalized();
  mNeckPrime = CQuaternion::FromMatrix(CMatrix3f::FromColumns(x, y, z));

  const SBoneNode& upper = inst.mBones[mUpperNode];
  const CVector3f toNeck =
      CVector3f::ByElementMultiply(upper.mAbs.GetInverse() * neck.mAbs.GetTranslation(), upper.mRel.mScale);
  return CAnimMath::ShortestArc_SafePreNorm(mUpperPrime, CVector3f::skLeftVector, toNeck.AsNormalized()) &&
         x50_->Prime(chr, inst) && x58_->Prime(chr, inst) && x60_->Prime(chr, inst);
}

bool SSpineModule::Solve(CChar& chr, SRagdollInst& inst, const CTransform4f*) {
  const CVector3f& top = inst.mLocalParticles[inst.mInfo->mNodeParticles[mTopNode]];

  SBoneNode& lower = inst.mBones[mLowerNode];
  lower.ResetToPrime();
  lower.SolveAbsTransformFromRel();
  const CVector3f toTop = CVector3f::ByElementMultiply(lower.mAbs.GetInverse() * top, lower.mRel.mScale);
  const CQuaternion lowerTurn = GetTurn(CVector3f::skLeftVector, mLowerPrime, toTop);
  lower.mRel.mRotation = CQuaternion::Multiply(lower.mRelPrime.mRotation, lowerTurn).BuildNormalized();
  lower.SolveAbsTransformFromRel();

  SBoneNode& between = inst.mBones[inst.mBones[mUpperNode].mInfo->mParent->mIndex];
  between.ResetToPrime();
  between.SolveAbsTransformFromRel();

  SBoneNode& upper = inst.mBones[mUpperNode];
  upper.ResetToPrime();
  upper.SolveAbsTransformFromRel();
  const CVector3f v = upper.mAbs.GetInverse() * top;
  const CQuaternion turn =
      GetTurn(CVector3f::skLeftVector, mUpperPrime, CVector3f::ByElementMultiply(v, upper.mRel.mScale));
  turn.TransformInv(v); // the game doesn't use it either
  upper.mRel.mRotation = CQuaternion::Multiply(upper.mRelPrime.mRotation, turn).BuildNormalized();
  upper.SolveAbsTransformFromRel();

  SBoneNode& neck = inst.mBones[mNeckNode];
  neck.ResetToPrime();
  neck.mRel.mTranslation = upper.mAbs.GetInverse() * top;
  neck.SolveAbsTransformFromRel();
  return x50_->Solve(chr, inst, nullptr) && x58_->Solve(chr, inst, nullptr) && x60_->Solve(chr, inst, nullptr);
}

SRootModule::SRootModule()
: mRootNode(-1), mHipNode(-1), x8_(-1), xc_(-1), x10_(-1), x14_(-1), x18_(-1), x1c_(-1)
, mPrime(CTransform4f::skIdentity), mSpine(nullptr) {}

CTransform4f SRootModule::BuildRefTransform(const CChar&, SRagdollInst& inst) {
  const int* const particles = inst.mInfo->mNodeParticles;
  const rstl::vector< CVector3f >& local = inst.mLocalParticles;
  return BuildFrame(local[particles[x18_]], local[particles[x1c_]], local[particles[x10_]], local[particles[x14_]]);
}

// Which particle holds a joint.
static const int skSpacePirateNodeParticles[kSPN_Max] = {
    -1, -1, -1, -1, -1, -1, 0, 1, -1, -1, -1, 2, 3, 4, -1, -1, 5, 6, 7, -1, 8, 9, -1, 10, 11, 12, -1, 13,
};
static const int skFlyingPirateNodeParticles[kFPN_Max] = {
    -1, -1, -1, -1, -1, -1, 0, 1, -1, -1, 2, 3, 4, -1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
};
static const int skSpacePirateParticleNodes[] = {
    kSPN_Spine4, kSPN_Neck, kSPN_ShoulderR, kSPN_ElbowR, kSPN_WristR, kSPN_ShoulderL, kSPN_ElbowL, kSPN_WristL,
    kSPN_HipR, kSPN_KneeR, kSPN_AnkleR, kSPN_HipL, kSPN_KneeL, kSPN_AnkleL,
};
static const int skFlyingPirateParticleNodes[] = {
    kFPN_Collar, kFPN_Neck, kFPN_ShoulderR, kFPN_ElbowR, kFPN_WristR, kFPN_ShoulderL, kFPN_ElbowL, kFPN_WristL,
    kFPN_HipR, kFPN_KneeR, kFPN_AnkleR, kFPN_HipL, kFPN_KneeL, kFPN_AnkleL, kFPN_Rocket,
};
static const ESpacePirateNodes skSpacePirateParents[kSPN_Max] = {
    kSPN_None, kSPN_None, kSPN_BlendSpace, kSPN_SkeletonRoot, kSPN_Spine1, kSPN_Spine2, kSPN_Spine3, kSPN_Spine4,
    kSPN_Neck, kSPN_Spine4, kSPN_ClavicleR, kSPN_ArmTrackingR, kSPN_ShoulderR, kSPN_ElbowR, kSPN_Spine4,
    kSPN_ClavicleL, kSPN_ArmTrackingL, kSPN_ShoulderL, kSPN_ElbowL, kSPN_SkeletonRoot, kSPN_Pelvis, kSPN_HipR,
    kSPN_KneeR, kSPN_UpperLegEndR, kSPN_Pelvis, kSPN_HipL, kSPN_KneeL, kSPN_UpperLegEndL,
};
static const CStringHashedCase skSpacePirateNodes[kSPN_Max] = {
    CStringHashedCase(rstl::string_l("root.anchorBlend")), CStringHashedCase(rstl::string_l("blendspace")), CStringHashedCase(rstl::string_l("Skeleton_Root")),
    CStringHashedCase(rstl::string_l("spine_01_bind")), CStringHashedCase(rstl::string_l("spine_02_bind")), CStringHashedCase(rstl::string_l("spine_03_bind")),
    CStringHashedCase(rstl::string_l("spine_04_bind")), CStringHashedCase(rstl::string_l("neck_bind")), CStringHashedCase(rstl::string_l("head_tracking_bind")),
    CStringHashedCase(rstl::string_l("clavicle_r_bind")), CStringHashedCase(rstl::string_l("arm_r_tracking_bind")),
    CStringHashedCase(rstl::string_l("shoulder_r_bind")), CStringHashedCase(rstl::string_l("elbow_r_bind")), CStringHashedCase(rstl::string_l("wrist_r_bind")),
    CStringHashedCase(rstl::string_l("clavicle_l_bind")), CStringHashedCase(rstl::string_l("arm_l_tracking_bind")),
    CStringHashedCase(rstl::string_l("shoulder_l_bind")), CStringHashedCase(rstl::string_l("elbow_l_bind")), CStringHashedCase(rstl::string_l("wrist_l_bind")),
    CStringHashedCase(rstl::string_l("pelvis_bind")), CStringHashedCase(rstl::string_l("hip_r_bind")), CStringHashedCase(rstl::string_l("knee_r_bind")),
    CStringHashedCase(rstl::string_l("upperLegEnd_r_bind")), CStringHashedCase(rstl::string_l("ankle_r_bind")), CStringHashedCase(rstl::string_l("hip_l_bind")),
    CStringHashedCase(rstl::string_l("knee_l_bind")), CStringHashedCase(rstl::string_l("upperLegEnd_l_bind")), CStringHashedCase(rstl::string_l("ankle_l_bind")),
};
static const CStringHashedCase skFlyingPirateNodes[kFPN_Max] = {
    CStringHashedCase(rstl::string_l("root.anchorBlend")), CStringHashedCase(rstl::string_l("blendspace")), CStringHashedCase(rstl::string_l("Skeleton_Root")),
    CStringHashedCase(rstl::string_l("Spine_1_bind")), CStringHashedCase(rstl::string_l("Spine_2_bind")), CStringHashedCase(rstl::string_l("spine_3_bind")),
    CStringHashedCase(rstl::string_l("Collar")), CStringHashedCase(rstl::string_l("neck_bind")), CStringHashedCase(rstl::string_l("Head_1_bind")),
    CStringHashedCase(rstl::string_l("clavicle_r_bind")), CStringHashedCase(rstl::string_l("shoulder_r_bind")), CStringHashedCase(rstl::string_l("elbow_r_bind")),
    CStringHashedCase(rstl::string_l("wrist_r_bind")), CStringHashedCase(rstl::string_l("clavicle_l_bind")), CStringHashedCase(rstl::string_l("shoulder_l_bind")),
    CStringHashedCase(rstl::string_l("elbow_l_bind")), CStringHashedCase(rstl::string_l("wrist_l_bind")), CStringHashedCase(rstl::string_l("hip_r_bind")),
    CStringHashedCase(rstl::string_l("knee_r_bind")), CStringHashedCase(rstl::string_l("ankle_r_bind")), CStringHashedCase(rstl::string_l("hip_l_bind")),
    CStringHashedCase(rstl::string_l("knee_l_bind")), CStringHashedCase(rstl::string_l("ankle_l_bind")), CStringHashedCase(rstl::string_l("rocket_LCTR")),
};

SSpacePirateRagdollInfo::SSpacePirateRagdollInfo()
: SRagdollInfo(kSPN_Max, skSpacePirateNodes, 14, skSpacePirateParticleNodes, skSpacePirateNodeParticles) {}

bool SSpacePirateRagdollInfo::AddNode(const CChar& chr, ESpacePirateNodes node, ESpacePirateNodes parent) {
  return mSkeleton.AddNodeFromNameSet(chr, skSpacePirateNodes, node, parent);
}

bool SSpacePirateRagdollInfo::Init(const CChar& chr) {
  for (int i = 0; i < kSPN_Max; ++i) {
    if (!AddNode(chr, ESpacePirateNodes(i), skSpacePirateParents[i])) {
      return false;
    }
  }
  mSkeleton.mNodes[kSPN_ShoulderL].xc_ = true;
  mSkeleton.mNodes[kSPN_ShoulderR].xc_ = true;
  return true;
}

SFlyingPirateRagdollInfo::SFlyingPirateRagdollInfo()
: SRagdollInfo(kFPN_Max, skFlyingPirateNodes, 15, skFlyingPirateParticleNodes, skFlyingPirateNodeParticles) {}

bool SFlyingPirateRagdollInfo::AddNode(const CChar& chr, EFlyingPirateNodes node, EFlyingPirateNodes parent) {
  return mSkeleton.AddNodeFromNameSet(chr, skFlyingPirateNodes, node, parent);
}

bool SFlyingPirateRagdollInfo::Init(const CChar& chr) {
  return AddNode(chr, kFPN_RootAnchorBlend, kFPN_None) &&
         AddNode(chr, kFPN_BlendSpace, kFPN_None) &&
         AddNode(chr, kFPN_SkeletonRoot, kFPN_BlendSpace) &&
         AddNode(chr, kFPN_Spine1, kFPN_SkeletonRoot) &&
         AddNode(chr, kFPN_Spine2, kFPN_Spine1) &&
         AddNode(chr, kFPN_Spine3, kFPN_Spine2) &&
         AddNode(chr, kFPN_Collar, kFPN_Spine3) &&
         AddNode(chr, kFPN_Neck, kFPN_Collar) &&
         AddNode(chr, kFPN_Head, kFPN_Neck) &&
         AddNode(chr, kFPN_ClavicleR, kFPN_Collar) &&
         AddNode(chr, kFPN_ShoulderR, kFPN_ClavicleR) &&
         AddNode(chr, kFPN_ElbowR, kFPN_ShoulderR) &&
         AddNode(chr, kFPN_WristR, kFPN_ElbowR) &&
         AddNode(chr, kFPN_ClavicleL, kFPN_Collar) &&
         AddNode(chr, kFPN_ShoulderL, kFPN_ClavicleL) &&
         AddNode(chr, kFPN_ElbowL, kFPN_ShoulderL) &&
         AddNode(chr, kFPN_WristL, kFPN_ElbowL) &&
         AddNode(chr, kFPN_HipR, kFPN_SkeletonRoot) &&
         AddNode(chr, kFPN_KneeR, kFPN_HipR) &&
         AddNode(chr, kFPN_AnkleR, kFPN_KneeR) &&
         AddNode(chr, kFPN_HipL, kFPN_SkeletonRoot) &&
         AddNode(chr, kFPN_KneeL, kFPN_HipL) &&
         AddNode(chr, kFPN_AnkleL, kFPN_KneeL) &&
         AddNode(chr, kFPN_Rocket, kFPN_Collar);
}

} // namespace NRagdoll

// The solvers of the two pirates. The game has them in this file.

const CStringHashedCase CSpacePirateRagdoll::skStaticName = string_hashed_case_l("SpacePirateRagdoll");
const CStringHashedCase CFlyingPirateRagdoll::skStaticName = string_hashed_case_l("FlyingPirateRagdoll");

static inline void SetPoint(NRagdoll::SPointModule& module, int node, int particle) {
  module.mNode = node;
  module.mParticle.mIndex = particle;
  module.mParticle.mSet = true;
}

// The target may be a joint of either kind: both begin alike.
template < typename T >
static inline void SetPointAt(NRagdoll::SPointAtModule& module, int node, int particle, T& target, float axis) {
  module.mNode = node;
  module.mParticle.mIndex = particle;
  module.mParticle.mSet = true;
  module.mTarget = reinterpret_cast< NRagdoll::SPointModule* >(&target);
  module.mAxis = CVector3f(axis, 0.f, 0.f);
}

// The first two of a chain differ: no particle holds a clavicle.
static inline void SetPointAt(NRagdoll::SPointAtModule& module, int node, NRagdoll::SPointAtModule& target, float axis) {
  module.mNode = node;
  module.mTarget = reinterpret_cast< NRagdoll::SPointModule* >(&target);
  module.mAxis = CVector3f(axis, 0.f, 0.f);
}

static inline void SetShoulder(NRagdoll::SHackedShoulderModule& module, int first, int node,
                               NRagdoll::SPointAtModule& target, float axis) {
  module.mFirstNode = first;
  module.mNode = node;
  module.mTarget = reinterpret_cast< NRagdoll::SPointModule* >(&target);
  module.mAxis = CVector3f(axis, 0.f, 0.f);
}

CSpacePirateRagdoll::CSpacePirateRagdoll() : CRagdollSolverMP1(skStaticName) {}

CSpacePirateRagdoll::~CSpacePirateRagdoll() {}

bool CSpacePirateRagdoll::Init(const CChar* chr) {
  using namespace NRagdoll;
  if (chr == nullptr) {
    return false;
  }
  const rstl::intrusive_ptr< SRagdollInfo > info(NEW SSpacePirateRagdollInfo());
  if (!info->Init(*chr)) {
    return false;
  }
  mInst = rstl::intrusive_ptr< SRagdollInst >(SRagdollInst::New(*chr, info));

  SRootModule& root = mInst->mRoot;
  root.mRootNode = kSPN_RootAnchorBlend;
  root.mHipNode = kSPN_BlendSpace;
  root.x8_ = kSPN_SkeletonRoot;
  root.xc_ = kSPN_Pelvis;
  root.x14_ = kSPN_ShoulderL;
  root.x10_ = kSPN_ShoulderR;
  root.x1c_ = kSPN_HipL;
  root.x18_ = kSPN_HipR;
  root.mRightLeg = &mInst->x478_;
  root.mLeftLeg = &mInst->x3d8_;

  SSpineModule& spine = mInst->mSpine;
  spine.mLowerNode = kSPN_Spine1;
  spine.mUpperNode = kSPN_Spine3;
  spine.mNeckNode = kSPN_Spine4;
  spine.mTopNode = kSPN_Spine4;
  spine.mRightNode = kSPN_ShoulderL;
  spine.mLeftNode = kSPN_ShoulderR;
  spine.x60_ = &mInst->x288_;
  spine.x58_ = &mInst->x138_;
  spine.x50_ = &mInst->xf8_;

  SetPoint(mInst->xf8_, kSPN_Neck, 1);
  mInst->xf8_.mNext = &mInst->x118_;
  mInst->x118_.mNode = kSPN_Head;

  SetPointAt(mInst->x3d8_, kSPN_HipR, 8, mInst->x418_, -1.f);
  SetPointAt(mInst->x418_, kSPN_KneeR, 9, mInst->x458_, -1.f);
  SetPoint(mInst->x458_, kSPN_AnkleR, 10);
  SetPointAt(mInst->x478_, kSPN_HipL, 11, mInst->x4b8_, 1.f);
  SetPointAt(mInst->x4b8_, kSPN_KneeL, 12, mInst->x4f8_, 1.f);
  SetPoint(mInst->x4f8_, kSPN_AnkleL, 13);

  SetShoulder(mInst->x138_, kSPN_ClavicleR, kSPN_ShoulderR, mInst->x228_, -1.f);
  SetPointAt(mInst->x228_, kSPN_ElbowR, 3, mInst->x268_, -1.f);
  SetPoint(mInst->x268_, kSPN_WristR, 4);
  SetShoulder(mInst->x288_, kSPN_ClavicleL, kSPN_ShoulderL, mInst->x378_, 1.f);
  SetPointAt(mInst->x378_, kSPN_ElbowL, 6, mInst->x3b8_, 1.f);
  SetPoint(mInst->x3b8_, kSPN_WristL, 7);

  return mInst->InitModules(*chr);
}

bool CSpacePirateRagdoll::Process(CChar& chr) {
  if (!IsEnabled()) {
    return false;
  }
  return GetInst()->Solve(chr);
}

void CSpacePirateRagdoll::Prime(CChar& chr) { GetInst()->Prime(chr); }

rstl::intrusive_ptr< CCharSolver > CSpacePirateRagdoll::Create(const CChar* chr) {
  void* const memory = CMemoryPooled::AllocPooled(sizeof(CSpacePirateRagdoll), true, IAllocator::ECategory(10), nullptr);
  rstl::intrusive_ptr< CCharSolver > solver(new (memory) CSpacePirateRagdoll());
  if (!static_cast< CSpacePirateRagdoll* >(solver.get())->Init(chr)) {
    return rstl::intrusive_ptr< CCharSolver >();
  }
  return solver;
}

CFlyingPirateRagdoll::CFlyingPirateRagdoll() : CRagdollSolverMP1(skStaticName) {}

CFlyingPirateRagdoll::~CFlyingPirateRagdoll() {}

bool CFlyingPirateRagdoll::Init(const CChar* chr) {
  using namespace NRagdoll;
  if (chr == nullptr) {
    return false;
  }
  const rstl::intrusive_ptr< SRagdollInfo > info(NEW SFlyingPirateRagdollInfo());
  if (!info->Init(*chr)) {
    return false;
  }
  mInst = rstl::intrusive_ptr< SRagdollInst >(SRagdollInst::New(*chr, info));

  SRootModule& root = mInst->mRoot;
  root.mRootNode = kFPN_RootAnchorBlend;
  root.mHipNode = kFPN_BlendSpace;
  root.x8_ = kFPN_SkeletonRoot;
  root.xc_ = kFPN_SkeletonRoot;
  root.x14_ = kFPN_ShoulderL;
  root.x10_ = kFPN_ShoulderR;
  root.x1c_ = kFPN_HipL;
  root.x18_ = kFPN_HipR;
  root.mRightLeg = &mInst->x478_;
  root.mLeftLeg = &mInst->x3d8_;

  SSpineModule& spine = mInst->mSpine;
  spine.mLowerNode = kFPN_Spine1;
  spine.mUpperNode = kFPN_Spine3;
  spine.mNeckNode = kFPN_Collar;
  spine.mTopNode = kFPN_Collar;
  spine.mRightNode = kFPN_ShoulderL;
  spine.mLeftNode = kFPN_ShoulderR;
  spine.x60_ = &mInst->x2d8_;
  spine.x58_ = &mInst->x188_;
  spine.x50_ = &mInst->xf8_;

  SetPoint(mInst->xf8_, kFPN_Neck, 1);
  mInst->xf8_.mNext = &mInst->x118_;
  mInst->x118_.mNode = kFPN_Head;

  SetPointAt(mInst->x3d8_, kFPN_HipR, 8, mInst->x418_, -1.f);
  SetPointAt(mInst->x418_, kFPN_KneeR, 9, mInst->x458_, -1.f);
  SetPoint(mInst->x458_, kFPN_AnkleR, 10);
  SetPointAt(mInst->x478_, kFPN_HipL, 11, mInst->x4b8_, 1.f);
  SetPointAt(mInst->x4b8_, kFPN_KneeL, 12, mInst->x4f8_, 1.f);
  SetPoint(mInst->x4f8_, kFPN_AnkleL, 13);

  SetPointAt(mInst->x188_, kFPN_ClavicleR, mInst->x1e8_, -1.f);
  SetPointAt(mInst->x1e8_, kFPN_ShoulderR, 2, mInst->x228_, -1.f);
  SetPointAt(mInst->x228_, kFPN_ElbowR, 3, mInst->x268_, -1.f);
  SetPoint(mInst->x268_, kFPN_WristR, 4);
  SetPointAt(mInst->x2d8_, kFPN_ClavicleL, mInst->x338_, 1.f);
  SetPointAt(mInst->x338_, kFPN_ShoulderL, 5, mInst->x378_, 1.f);
  SetPointAt(mInst->x378_, kFPN_ElbowL, 6, mInst->x3b8_, 1.f);
  SetPoint(mInst->x3b8_, kFPN_WristL, 7);

  return mInst->InitModules(*chr);
}

bool CFlyingPirateRagdoll::Process(CChar& chr) {
  if (!IsEnabled()) {
    return false;
  }
  return GetInst()->Solve(chr);
}

void CFlyingPirateRagdoll::Prime(CChar& chr) { GetInst()->Prime(chr); }

rstl::intrusive_ptr< CCharSolver > CFlyingPirateRagdoll::Create(const CChar* chr) {
  void* const memory = CMemoryPooled::AllocPooled(sizeof(CFlyingPirateRagdoll), true, IAllocator::ECategory(10), nullptr);
  rstl::intrusive_ptr< CCharSolver > solver(new (memory) CFlyingPirateRagdoll());
  if (!static_cast< CFlyingPirateRagdoll* >(solver.get())->Init(chr)) {
    return rstl::intrusive_ptr< CCharSolver >();
  }
  return solver;
}
