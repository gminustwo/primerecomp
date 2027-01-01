#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CTransform4d.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCharInfo;
class CCharPose;
class CNodeIK;
class CSolverIK;

// Which node of the skeleton a part of an arm or a leg is, and how its axes lie. The names of the fields are guesses.
class CNodeInfoIk {
public:
  // An axis of the node. The names are guesses.
  enum EAxisFix : uchar {
    kAF_Left = 0,
    kAF_Up = 1,
    kAF_Forward = 2,
    kAF_Right = 5,
    kAF_Down = 6,
    kAF_Back = 7,
  };

  CNodeInfoIk(const CStringHashedCase& name);
  virtual ~CNodeInfoIk();
  virtual CTransform4f GetNodeCorrection(const CNodeIK& node) const;
  virtual CTransform4f GetNodeCorrectionInv(const CNodeIK& node) const;
  virtual bool HasBadIds() const;

  static CTransform4d Correction4d(const EAxisFix* fix);
  static CTransform4f Correction4f(const EAxisFix* fix);
  static CTransform4f CorrectionInv4f(const EAxisFix* fix);
  void SetAxisFix(const EAxisFix* fix);

  inline const CStringHashedCase& GetName() const { return mName; }

  CStringHashedCase mName;
  uint mAbsNodeId;
  uint mRelNodeId;

protected:
  EAxisFix mAxisFix[3];
};
CHECK_SIZEOF(CNodeInfoIk, 0x38);

// A hand or foot, which can be attached to something.
class CAttachInfoIK : public CNodeInfoIk {
public:
  CAttachInfoIK(const CStringHashedCase& name);
  bool HasBadIds() const override;

  uint mAttachedStateId; // whether it is
  uint mAttachNodeId;    // to what
};
CHECK_SIZEOF(CAttachInfoIK, 0x40);

class CWristInfoIK : public CAttachInfoIK {
public:
  CWristInfoIK(const CStringHashedCase& name);
};

class CAnkleInfoIK : public CAttachInfoIK {
public:
  CAnkleInfoIK(const CStringHashedCase& name);
};

// What comes before it.
class CChainInfoIK : public CNodeInfoIk {
public:
  CChainInfoIK(const CStringHashedCase& name);

  uint mParentNodeId; // for the last of the chain
  uint mParentNodeId2; // the same, not used
};
CHECK_SIZEOF(CChainInfoIK, 0x40);

class CElbowInfoIK : public CChainInfoIK {
public:
  CElbowInfoIK(const CStringHashedCase& name);
};

class CKneeInfoIK : public CChainInfoIK {
public:
  CKneeInfoIK(const CStringHashedCase& name);
};

class CShoulderInfoIK : public CChainInfoIK {
public:
  CShoulderInfoIK(const CStringHashedCase& name);
};

class CHipInfoIK : public CChainInfoIK {
public:
  CHipInfoIK(const CStringHashedCase& name);
};

class CClavicleInfoIK : public CChainInfoIK {
public:
  CClavicleInfoIK(const CStringHashedCase& name);
  CTransform4f GetNodeCorrection(const CNodeIK& node) const override;
  CTransform4f GetNodeCorrectionInv(const CNodeIK& node) const override;

private:
  mutable rstl::optional_object< CTransform4f > mCorrection; // from the pose it is first asked in
};
CHECK_SIZEOF(CClavicleInfoIK, 0x70);

// A part of an arm or a leg while it is being solved. The names of the fields are guesses.
class CNodeIK {
public:
  CNodeIK(const CNodeInfoIk* info);
  virtual ~CNodeIK();
  virtual bool UpdateAnim(CSolverIK& solver, CCharPose& pose);
  virtual bool SolveUp(CSolverIK& solver, CCharPose& pose);
  virtual bool SolveDown(CSolverIK& solver, CCharPose& pose);
  virtual bool Resolve(CSolverIK& solver, CCharPose& pose) = 0;
  virtual bool SetTargetLocation(const CVector3f& target);

  const CNodeInfoIk* mInfo; // its own
  CNodeIK* mParent;
  bool mDirty;     // the pose is a new one
  bool mHasTarget; // it was moved
  bool mAnimated;  // it still is where the animation has it
  float mLength;   // to the parent
  CVector3f mPosition;
  CVector3f mTarget;
  CTransform4f mAbs; // as animated
  CCoords mRel;
  CTransform4f mCorrected; // with the axes corrected
  CTransform4f mSolved;

protected:
  inline void EnsureUpdated(CSolverIK& solver, CCharPose& pose) {
    if (mDirty) {
      UpdateAnim(solver, pose);
    }
  }
  friend class CAttachNodeIK;
  friend class CChainIK;
};
CHECK_SIZEOF(CNodeIK, 0xf0);

class CAttachNodeIK : public CNodeIK {
public:
  CAttachNodeIK(const CNodeInfoIk* info);
  bool UpdateAnim(CSolverIK& solver, CCharPose& pose) override;
  bool SolveUp(CSolverIK& solver, CCharPose& pose) override;
  bool SolveDown(CSolverIK& solver, CCharPose& pose) override;
  bool Resolve(CSolverIK& solver, CCharPose& pose) override;

protected:
  bool mAttached;
  CTransform4f mAttachTransform;
};
CHECK_SIZEOF(CAttachNodeIK, 0x128);

class CWristIK : public CAttachNodeIK {
public:
  CWristIK(const CNodeInfoIk* info);
};

class CAnkleIK : public CAttachNodeIK {
public:
  CAnkleIK(const CNodeInfoIk* info);
  bool UpdateAnim(CSolverIK& solver, CCharPose& pose) override;
};

class CChainIK : public CNodeIK {
public:
  CChainIK(const CNodeInfoIk* info);
  bool SolveUp(CSolverIK& solver, CCharPose& pose) override;
  bool SolveDown(CSolverIK& solver, CCharPose& pose) override;
  bool Resolve(CSolverIK& solver, CCharPose& pose) override;

  CNodeIK* mChild;
};
CHECK_SIZEOF(CChainIK, 0xf8);

class CElbowIK : public CChainIK {
public:
  CElbowIK(const CNodeInfoIk* info);
};

class CShoulderIK : public CChainIK {
public:
  CShoulderIK(const CNodeInfoIk* info);
};

class CClavicleIK : public CChainIK {
public:
  CClavicleIK(const CNodeInfoIk* info);
};

class CKneeIK : public CChainIK {
public:
  CKneeIK(const CNodeInfoIk* info);
};

class CHipIK : public CChainIK {
public:
  CHipIK(const CNodeInfoIk* info);
};

// Sets the nodes of a character's arms and legs so that its hands and feet come out where they should. The names of the
// fields are guesses.
class CSolverIK : public CCharSolver {
public:
  CSolverIK();
  ~CSolverIK() override;
  bool Process(CChar& chr) override;
  void Enable(bool enable) override;

  static CSolverIK* Build(const CCharInfo& info); // null when the character doesn't have all the nodes
  bool Solve(CCharPose& pose);
  bool Resolve(CCharPose& pose);
  void AddIteration(CNodeIK* node);
  CNodeIK* GetNodeByAbsNodeId(uint node) const;

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, (IAllocator::ECategory)10, nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  inline void AddNode(CNodeIK* node) {
    mNodes.reserve_back(1);
    mNodes.push_back(node);
  }

  rstl::vector< CNodeIK* > mNodes; // its own
  rstl::vector< CNodeIK* > mEnds;  // the hands and feet, where solving begins
  rstl::vector< CNodeIK* > mSolving;
  rstl::vector< CNodeIK* > mNextIteration;
};
CHECK_SIZEOF(CSolverIK, 0x78);
