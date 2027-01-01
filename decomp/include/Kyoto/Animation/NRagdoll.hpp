#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CChar;
class CStringHashedCase;

// Poses a character by the particles of its ragdoll. The names of the fields are guesses.
namespace NRagdoll {
struct SRagdollInst;

// A joint of the skeleton, with its places in the character's.
struct SNodeInfo {
  SNodeInfo();
  bool AddChild(SNodeInfo* child);

  const CStringHashedCase* mName;
  int mIndex;
  bool xc_; // true for the space pirate's shoulders
  SNodeInfo* mParent;
  SNodeInfo* mChildren[5];
  uint mHash;
  int x44_;
  int mRelNode;
  int mAbsNode;
};
CHECK_SIZEOF(SNodeInfo, 0x50);

struct SBoneNode {
  SBoneNode();
  bool InitRelPrime(const CChar& chr);
  static void SolveRelativeExt(const CTransform4f& parent, const CTransform4f& xf, CCoords& out,
                               const CVector3f& parentScale);
  bool LoadAbsRel(const CChar& chr);
  bool Prime(const CChar& chr);
  void SlerpRel(const CChar& chr, float t);
  bool Commit(CChar& chr);
  bool CommitAbs(CChar& chr);
  bool Confirm(const CChar& chr);
  void StoreRelCoords(const CCoords& coords);
  void SolveRelative(const CTransform4f& xf, CCoords& out) const;
  void SetAbsTransform(const CTransform4f& xf);
  void SolveAbsTransformFromRel();
  void StoreAbsTransform(const CTransform4f& xf);

  // The parent's bone is as far away as its joint.
  inline SBoneNode& Parent() { return this[mInfo->mParent->mIndex - mInfo->mIndex]; }
  inline void ResetToPrime() { mRel = mRelPrime; }

  const SNodeInfo* mInfo;
  CTransform4f mAbs;
  CCoords mRel;
  CCoords mRelPrime; // as it was in the pose the ragdoll began with
};
CHECK_SIZEOF(SBoneNode, 0x88);

struct SSkelInfo {
  SSkelInfo(int count);
  ~SSkelInfo();
  bool AddNodeFromNameSet(const CChar& chr, const CStringHashedCase* names, int index, int parent);
  [[gnu::noinline]] bool InternalAddNode(const CChar& chr, const CStringHashedCase* name, int index, int parent);
  bool InitNodes(const CChar& chr, rstl::vector< SBoneNode >& bones);

  SNodeInfo* mNodes;
  int mCount;
};
CHECK_SIZEOF(SSkelInfo, 0x10);

inline SSkelInfo::~SSkelInfo() {
  if (SNodeInfo* const nodes = mNodes) {
    mNodes = nullptr;
    CMemoryPooled::FreePooled(nodes);
  }
}

struct SRagdollInfo {
  SRagdollInfo(int count, const CStringHashedCase* names, int particles, const int* particleNodes, const int* nodeParticles);
  virtual ~SRagdollInfo();
  virtual bool Init(const CChar& chr) = 0;

  static inline void intrusive_add_ref(SRagdollInfo* info) {
    __atomic_fetch_add(&info->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
  static void intrusive_dec_ref(SRagdollInfo* info);

  SSkelInfo mSkeleton;
  int mRefCount;
  int mCount;
  const CStringHashedCase* mNames;
  int mParticleCount;
  const int* mParticleNodes; // which joint a particle holds
  const int* mNodeParticles; // which particle holds a joint
};
CHECK_SIZEOF(SRagdollInfo, 0x40);

// A part of the body.
struct SModule {
  virtual ~SModule();
  virtual bool Init(SRagdollInst& inst) = 0;
  virtual bool Prime(const CChar& chr, SRagdollInst& inst) = 0;
  // parentInverse may be null.
  virtual bool Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) = 0;
};

// Which particle, if any.
struct SParticleRef {
  int mIndex = 0;
  bool mSet = false;
};

// A joint that a particle holds.
struct SPointModule : SModule {
  SPointModule();
  bool Init(SRagdollInst& inst) override;
  bool Prime(const CChar& chr, SRagdollInst& inst) override;
  bool Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) override;

  int mNode;
  SParticleRef mParticle;
  SModule* mNext;
};
CHECK_SIZEOF(SPointModule, 0x20);

// A joint that looks at the next one's particle.
struct SPointAtModule : SModule {
  SPointAtModule();
  bool Init(SRagdollInst& inst) override;
  bool Prime(const CChar& chr, SRagdollInst& inst) override;
  bool Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) override;

  int mNode;
  SParticleRef mParticle;
  SPointModule* mTarget;
  CVector3f mAxis;
  CQuaternion mPrime; // from the axis to the target
};
CHECK_SIZEOF(SPointAtModule, 0x40);

// The same for a shoulder, which is stretched along one axis too.
struct SHackedShoulderModule : SModule {
  SHackedShoulderModule();
  bool Init(SRagdollInst& inst) override;
  bool Prime(const CChar& chr, SRagdollInst& inst) override;
  bool Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) override;

  int mFirstNode;
  int mNode;
  SPointModule* mTarget;
  rstl::reserved_vector< int, 4 > mNodes; // those from the first to the target
  CVector3f mAxis;
  CQuaternion mPrime;
  int mStretchAxis;
};
CHECK_SIZEOF(SHackedShoulderModule, 0x50);

struct SSpineModule : SModule {
  SSpineModule();
  bool Init(SRagdollInst& inst) override;
  bool Prime(const CChar& chr, SRagdollInst& inst) override;
  bool Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse) override;

  int mLowerNode;
  int mUpperNode;
  int mNeckNode;
  int mTopNode; // the one that both look at
  int mLeftNode;
  int mRightNode;
  CQuaternion mLowerPrime;
  CQuaternion mUpperPrime;
  CQuaternion mNeckPrime;
  SModule* x50_;
  SModule* x58_;
  SModule* x60_;
};
CHECK_SIZEOF(SSpineModule, 0x68);

struct SRootModule {
  SRootModule();
  bool Init(SRagdollInst& inst);
  bool Prime(const CChar& chr, SRagdollInst& inst);
  bool Solve(CChar& chr, SRagdollInst& inst, const CTransform4f* parentInverse);
  CTransform4f BuildRefTransform(const CChar& chr, SRagdollInst& inst);

  int mRootNode;
  int mHipNode;
  int x8_;
  int xc_;
  int x10_; // the hips' frame: from the middle of the last two to that of these
  int x14_;
  int x18_;
  int x1c_;
  CTransform4f mPrime;
  SModule* mSpine;
  SModule* mLeftLeg;
  SModule* mRightLeg;
};
CHECK_SIZEOF(SRootModule, 0x68);

struct SRagdollInst {
  SRagdollInst(const CChar& chr, const rstl::intrusive_ptr< SRagdollInfo >& info);
  ~SRagdollInst();
  static SRagdollInst* New(const CChar& chr, const rstl::intrusive_ptr< SRagdollInfo >& info);
  bool Init(const CChar& chr);
  bool InitModules(const CChar& chr);
  bool SetParticlePosWorld(int particle, const CVector3f& pos);
  void SolveLocalPos(const CChar& chr);
  bool ResolveUpAbsFromRelPrime(const SNodeInfo* node, const SNodeInfo* top);
  bool Prime(const CChar& chr);
  bool Solve(CChar& chr);

  static inline void intrusive_add_ref(SRagdollInst* inst) {
    __atomic_fetch_add(&inst->mRefCount, 1, __ATOMIC_ACQ_REL);
  }
  static void intrusive_dec_ref(SRagdollInst* inst);

  int mRefCount;
  const CChar* mChar;
  rstl::intrusive_ptr< SRagdollInfo > mInfo;
  rstl::vector< SBoneNode > mBones;
  SRootModule mRoot;
  SSpineModule mSpine;
  SPointModule xf8_;
  SPointModule x118_;
  SHackedShoulderModule x138_;
  SPointAtModule x188_;
  SPointModule x1c8_;
  SPointAtModule x1e8_;
  SPointAtModule x228_;
  SPointModule x268_;
  SHackedShoulderModule x288_;
  SPointAtModule x2d8_;
  SPointModule x318_;
  SPointAtModule x338_;
  SPointAtModule x378_;
  SPointModule x3b8_;
  SPointAtModule x3d8_; // a leg
  SPointAtModule x418_;
  SPointModule x458_;
  SPointAtModule x478_; // the other leg
  SPointAtModule x4b8_;
  SPointModule x4f8_;
  rstl::vector< CVector3f > mParticles;
  rstl::vector< CVector3f > mLocalParticles; // seen from the character
  bool mParticlesChanged;
  CTransform4f mModelToWorld;
};
CHECK_SIZEOF(SRagdollInst, 0x570);
CHECK_OFFSETOF(SRagdollInst, mSpine, 0x90);
CHECK_OFFSETOF(SRagdollInst, x478_, 0x478);
CHECK_OFFSETOF(SRagdollInst, mParticlesChanged, 0x538);

// The skeletons of the two pirates with a ragdoll of particles.
enum ESpacePirateNodes {
  kSPN_None = -1,
  kSPN_RootAnchorBlend,
  kSPN_BlendSpace,
  kSPN_SkeletonRoot,
  kSPN_Spine1,
  kSPN_Spine2,
  kSPN_Spine3,
  kSPN_Spine4,
  kSPN_Neck,
  kSPN_Head,
  kSPN_ClavicleR,
  kSPN_ArmTrackingR,
  kSPN_ShoulderR,
  kSPN_ElbowR,
  kSPN_WristR,
  kSPN_ClavicleL,
  kSPN_ArmTrackingL,
  kSPN_ShoulderL,
  kSPN_ElbowL,
  kSPN_WristL,
  kSPN_Pelvis,
  kSPN_HipR,
  kSPN_KneeR,
  kSPN_UpperLegEndR,
  kSPN_AnkleR,
  kSPN_HipL,
  kSPN_KneeL,
  kSPN_UpperLegEndL,
  kSPN_AnkleL,
  kSPN_Max
};

enum EFlyingPirateNodes {
  kFPN_None = -1,
  kFPN_RootAnchorBlend,
  kFPN_BlendSpace,
  kFPN_SkeletonRoot,
  kFPN_Spine1,
  kFPN_Spine2,
  kFPN_Spine3,
  kFPN_Collar,
  kFPN_Neck,
  kFPN_Head,
  kFPN_ClavicleR,
  kFPN_ShoulderR,
  kFPN_ElbowR,
  kFPN_WristR,
  kFPN_ClavicleL,
  kFPN_ShoulderL,
  kFPN_ElbowL,
  kFPN_WristL,
  kFPN_HipR,
  kFPN_KneeR,
  kFPN_AnkleR,
  kFPN_HipL,
  kFPN_KneeL,
  kFPN_AnkleL,
  kFPN_Rocket,
  kFPN_Max
};

struct SSpacePirateRagdollInfo : SRagdollInfo {
  SSpacePirateRagdollInfo();
  bool Init(const CChar& chr) override;
  bool AddNode(const CChar& chr, ESpacePirateNodes node, ESpacePirateNodes parent);
};
CHECK_SIZEOF(SSpacePirateRagdollInfo, 0x40);

struct SFlyingPirateRagdollInfo : SRagdollInfo {
  SFlyingPirateRagdollInfo();
  bool Init(const CChar& chr) override;
  bool AddNode(const CChar& chr, EFlyingPirateNodes node, EFlyingPirateNodes parent);
};
CHECK_SIZEOF(SFlyingPirateRagdollInfo, 0x40);

} // namespace NRagdoll
