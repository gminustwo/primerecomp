#include "Kyoto/Animation/CCharPose.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CSolverIK.hpp"
#include "Kyoto/Animation/NAnimOp.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "rstl/new.hpp"

extern "C" void* memcpy(void* to, const void* from, size_t size);

SCharPoseExt::SCharPoseExt(CCharConstruct& construct)
: mRelOps(nullptr)
, mAbsOps(nullptr)
, mObjectInfo(construct.mObjectInfo)
, mRestored(nullptr)
, mSolvers(nullptr)
, mChar(construct.PtrOffset(this, construct.mCharMemory))
, mCharToLocal(0) {
  const CCharInfo& info = ***construct.mInfo;
  const CCharInfo::SAnimContext& animContext = info.GetAnimContext();
  const CCharInfo::SAbsContext& absContext = info.GetAbsContext();
  mRelOps = animContext.GetRelOps();
  mAbsOps = absContext.mOps;
  if (construct.mObjectInfo.get() == nullptr) {
    rstl::intrusive_ptr< NGame::SObjectInfo > made(NEW NGame::SObjectInfo());
    mObjectInfo.take(made);
  }
  mRestored = CAnimFragData::AllocContextData(animContext.mFragCount, animContext.mFrags);
  if (static_cast< signed char >(absContext.x3c_) >= 0) {
    mSolvers.assign(CSolverIK::Build(info));
    mSolvers->SetIsIK(true);
  }
}

SCharPoseExt::~SCharPoseExt() {
  if (CAnimFragData** restored = mRestored) {
    mRestored = nullptr;
    CMemory::Free(restored);
  }
}

void SCharPoseExt::AddProcedural(const rstl::intrusive_ptr< CCharSolver >& solver) {
  if (mSolvers.get() != nullptr) {
    mSolvers->AddNext(solver);
  } else {
    mSolvers = solver;
  }
}

CCharPose::CCharPose(CCharConstruct& construct)
: x0_(0)
, mUpdateFlags(0)
, mUpdateMask(uint(-1))
, mActiveAnchor(0)
, mBlendSpaceNode(0)
, mAnchorBlendNode(0)
, mFrags(0)
, mRestorableFrags(0)
, x20_(0)
, mCounter(0)
, x24_(false)
, mHasCharToLocal(false)
, mMovementParts(0)
, x27_(true)
, mModel(0)
, mMovement(0) {
  const CCharInfo::SPoseInfo& info = (**construct.mInfo)->GetPoseInfo();
  for (uint i = 0; i < info.mCount; ++i) {
    mData[i] = nullptr;
  }
  short at = 0x2c + info.mCount * int(sizeof(CAnimFragData**));
  mModel = at;
  at += sizeof(SCharPoseExt);
  if (info.mHasMovement) {
    mMovement = at;
    *Movement() = CCoordsNoScale::sIdentity;
    at += sizeof(CCoordsNoScale);
  }
  new (&Ext()) SCharPoseExt(construct);
  Ext().mCharToLocal = at;
  CharToLocal() = CCoords::sIdentity;
}

// A block with a header before its list.
static inline void FreeWithHeader(CAnimFragData**& data, int size) {
  if (CAnimFragData** old = data) {
    data = nullptr;
    CMemory::Free(reinterpret_cast< char* >(old) - size);
  }
}

CCharPose::~CCharPose() {
  Ext().~SCharPoseExt();
  FreeWithHeader(mData[kS_Anim], 0);
  FreeWithHeader(mData[kS_Relative], sizeof(NAnimOp::SRelContext) + sizeof(void*));
  FreeWithHeader(mData[kS_Absolute], sizeof(NAnimOp::SAbsContext) + sizeof(void*));
}

bool CCharPose::InitConstruct(CCharConstruct& construct) {
  const CCharInfo::SPoseInfo& info = (**construct.mInfo)->GetPoseInfo();
  construct.mPoseSize = info.mCount * int(sizeof(CAnimFragData**)) + (info.mHasMovement ? 0xa0 : 0x84);
  return true;
}

CCharPose* CCharPose::New(CCharConstruct& construct) { return new (construct.mPose) CCharPose(construct); }

inline bool CCharPose::SetAnchor(const CChar& chr, uint node) {
  if (node != uint(-1) && (node & 0x20000000) != 0) {
    mActiveAnchor = node;
    const CCharInfo& info = *chr.GetInfo();
    for (uint i = 0; i < info.GetAnchorCount(); ++i) {
      const CCharInfo::SAnchorInfo& anchor = info.GetAnchor(i);
      if (anchor.mNode == (node & 0xffff)) {
        mAnchorBlendNode = anchor.x4_;
        x20_ = anchor.x8_;
        break;
      }
    }
    SetUpdateFlags(kUF_Absolute);
    return true;
  }
  return false;
}

void CCharPose::InitCharacter(CChar& chr) {
  const CCharInfo& info = *chr.GetInfo();
  const CCharInfo::SAnimContext& animContext = info.GetAnimContext();
  const CCharInfo::SAbsContext& absContext = info.GetAbsContext();
  const SCharPoseExt& ext = Ext();
  if (!info.HasMovement()) {
    mUpdateMask &= ~uint(kUF_SetupMove);
  }
  CAnimFragData::AllocContextDataExt(0, 0, animContext.mFragCount, animContext.mFrags, mData[kS_Anim]);
  CAnimFragData** const resets = animContext.GetResets();
  mRestorableFrags = 0;
  for (uint i = 0; i < animContext.mFragCount; ++i) {
    mData[kS_Anim][i] = resets[i];
    mRestorableFrags |= 1 << i;
  }
  mFrags = mRestorableFrags;
  mRestorableFrags &= ~animContext.GetStateAnimFragBits();
  mRestorableFrags &= ~animContext.GetMoveAnimFragBits();

  CAnimFragData**& relative = mData[kS_Relative];
  CAnimFragData::AllocContextDataExt(sizeof(NAnimOp::SRelContext), 1, animContext.mFragCount, animContext.mFrags,
                                     relative);
  NAnimOp::SRelContext* const relContext = reinterpret_cast< NAnimOp::SRelContext* >(relative - 1) - 1;
  relContext->mChar = &chr;
  relContext->mDefaults = animContext.GetDefaults();
  reinterpret_cast< NAnimOp::SRelContext** >(relative)[-1] = relContext;

  CAnimFragData**& absolute = mData[kS_Absolute];
  CAnimFragData::AllocContextDataExt(sizeof(NAnimOp::SAbsContext), 1, absContext.mFragCount, absContext.mFrags,
                                     absolute);
  NAnimOp::SAbsContext* const context = reinterpret_cast< NAnimOp::SAbsContext* >(absolute - 1) - 1;
  context->mChar = &chr;
  context->mTo = nullptr;
  context->mFrom = nullptr;
  context->mDefaults = animContext.GetDefaults();
  reinterpret_cast< NAnimOp::SAbsContext** >(absolute)[-1] = context;

  mBlendSpaceNode = absContext.GetBlendSpaceNodeId();
  SetAnchor(chr, absContext.GetPrimaryAnchorNodeId());
  NAnimOp::solve_op_stream(NAnimOp::sRelFuncSet, ext.mRelOps, relative, mData[kS_Anim]);
  NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, ext.mAbsOps, absolute, relative);
  if (absContext.mOps3 != nullptr) {
    NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, absContext.mOps3, absolute, relative);
  }
}

bool CCharPose::SetActiveAnchor(const CChar& chr, uint node) { return SetAnchor(chr, node); }

void CCharPose::Reset(const CChar& chr) {
  const CCharInfo& info = *chr.GetInfo();
  const CCharInfo::SAnimContext& animContext = info.GetAnimContext();
  const CCharInfo::SAbsContext& absContext = info.GetAbsContext();
  SetAnchor(chr, absContext.GetPrimaryAnchorNodeId());
  CAnimFragData** const resets = chr.GetInfo()->GetAnimContext().GetResets();
  for (uint i = 0; i < animContext.mFragCount; ++i) {
    mData[kS_Anim][i] = resets[i];
  }
  mFrags = mRestorableFrags;
  const SCharPoseExt& ext = Ext();
  NAnimOp::solve_op_stream(NAnimOp::sRelFuncSet, ext.mRelOps, mData[kS_Relative], mData[kS_Anim]);
  NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, ext.mAbsOps, mData[kS_Absolute], mData[kS_Relative]);
  if (absContext.mOps3 != nullptr) {
    NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, absContext.mOps3, mData[kS_Absolute], mData[kS_Relative]);
  }
  ++mCounter;
}

void CCharPose::SetupFragBits_NoRestore(const CChar& chr, uint bits, uint mask) {
  const uint now = mFrags & mask;
  if (now != bits) {
    CAnimFragData** const resets = chr.GetInfo()->GetAnimContext().GetResets();
    uint todo = now & ~bits;
    do {
      const uint zeros = __builtin_clz(todo);
      const int frag = 31 - zeros;
      if (resets[frag] != mData[kS_Anim][frag]) {
        mData[kS_Anim][frag] = resets[frag];
      }
      todo &= ~(0x80000000u >> zeros);
    } while (todo != 0);
    mFrags |= now;
  }
}

void CCharPose::SetupFragBits(uint bits, uint mask) {
  const uint now = mFrags & mask;
  if (now != bits) {
    CAnimFragData** const restored = Ext().mRestored;
    uint todo = now & ~bits;
    do {
      const uint zeros = __builtin_clz(todo);
      const int frag = 31 - zeros;
      if (restored[frag] != mData[kS_Anim][frag]) {
        memcpy(restored[frag]->GetData(), mData[kS_Anim][frag]->GetData(), restored[frag]->GetSize());
        mData[kS_Anim][frag] = restored[frag];
      }
      todo &= ~(0x80000000u >> zeros);
    } while (todo != 0);
    mFrags |= now;
  }
}

void CCharPose::Solve(CChar& chr) {
  if ((mUpdateFlags & kUF_Relative) != 0) {
    mUpdateFlags &= ~uint(kUF_Relative);
    NAnimOp::solve_op_stream(NAnimOp::sRelFuncSet, Ext().mRelOps, mData[kS_Relative], mData[kS_Anim]);
    mUpdateFlags |= kUF_Absolute;
  }
  if ((mUpdateFlags & kUF_Absolute) != 0) {
    mUpdateFlags &= ~uint(kUF_Absolute);
    NAnimOp::solve_op_stream(NAnimOp::sAbsFuncSet, Ext().mAbsOps, mData[kS_Absolute], mData[kS_Relative]);
    mUpdateFlags |= kUF_Done;
    for (CCharSolver* solver = Ext().mSolvers.get(); solver != nullptr; solver = solver->GetNext()) {
      solver->Process(chr);
    }
    ++mCounter;
  }
}

bool CCharPose::SetEnableProcedural(bool enable) {
  for (CCharSolver* solver = Ext().mSolvers.get(); solver != nullptr; solver = solver->GetNext()) {
    solver->Enable(enable);
  }
  return true;
}

rstl::intrusive_ptr< CCharSolver > CCharPose::GetProceduralByHash(uint name) const {
  for (CCharSolver* solver = Ext().mSolvers.get(); solver != nullptr; solver = solver->GetNext()) {
    if (solver->GetName().GetHash() == name) {
      return rstl::intrusive_ptr< CCharSolver >(solver);
    }
  }
  return rstl::intrusive_ptr< CCharSolver >();
}

rstl::intrusive_ptr< CCharSolver > CCharPose::GetProcedural(const CStringHashedCase& name) const {
  for (CCharSolver* solver = Ext().mSolvers.get(); solver != nullptr; solver = solver->GetNext()) {
    if (solver->GetName().GetHash() == name.GetHash() && solver->GetName().GetString() == name.GetString()) {
      return rstl::intrusive_ptr< CCharSolver >(solver);
    }
  }
  return rstl::intrusive_ptr< CCharSolver >();
}

bool CCharPose::ValidateAddr(uint node, NAnim::EAttrDataType type) {
  return (node >> 23 & 1) == 0 && (node >> 16 & 0x1f) == uint(type);
}

bool CCharPose::ValidateAddrSet(int count, const uint* nodes, NAnim::EAttrDataType type) {
  for (int i = 0; i < count; ++i) {
    if (!((nodes[i] >> 23 & 1) == 0 && (nodes[i] >> 16 & 0x1f) == uint(type))) {
      return false;
    }
  }
  return true;
}

bool CCharPose::SetDwordValue(uint node, uint value) {
  *GetValue< uint, 4 >(node) = value;
  return true;
}

bool CCharPose::SetComplexDwordValue(uint node, uint value) {
  CChar* const chr = Ext().GetChar();
  const uchar* const ops = chr->GetInfo()->GetComplexOpForNodeId(node);
  if (ops != nullptr) {
    NAnimOp::solve_op_stream(NAnimOp::sVarsFuncSet, ops, chr, &value);
  }
  return ops != nullptr;
}

bool CCharPose::SetDwordValueExt(uint node, uint value) {
  if ((node & 0x80000000) != 0) {
    return SetComplexDwordValue(node, value);
  }
  *GetValue< uint, 4 >(node) = value;
  return true;
}

bool CCharPose::GetDwordValue_Raw(uint node, uint& value) const {
  value = *GetValue< uint, 4 >(node);
  return true;
}

bool CCharPose::GetDwordValueSet(int count, const uint* nodes, uint* values) const {
  for (int i = 0; i < count; ++i) {
    values[i] = *GetValue< uint, 4 >(nodes[i]);
  }
  return true;
}

bool CCharPose::SetRelCoords(int node, const CCoords& coords) {
  if ((node >> 21 & 7) != kS_Relative) {
    return false;
  }
  *GetValue< CCoords, 8 >(mData[kS_Relative], node) = coords;
  mUpdateFlags |= kUF_Absolute;
  return true;
}

CCoords CCharPose::GetRelCoords(int node) const {
  if ((node >> 21 & 7) == kS_Relative) {
    return *GetValue< CCoords, 8 >(mData[kS_Relative], node);
  }
  return CCoords::sIdentity;
}

CTransform4f CCharPose::GetAbsTransform(int node) const {
  if ((node >> 21 & 7) == kS_Absolute) {
    return *GetValue< CTransform4f, 8 >(mData[kS_Absolute], node);
  }
  return CTransform4f::skIdentity;
}

const CTransform4f* CCharPose::GetTransformPtr(int node) const {
  return HasNode(node) ? GetValue< CTransform4f, 8 >(node) : nullptr;
}

const CCoords* CCharPose::GetCoordsPtr(int node) const {
  return node != -1 && (node >> 16 & 0x1f) == NAnim::kADT_Coords && HasNode(node) ? GetValue< CCoords, 8 >(node)
                                                                                  : nullptr;
}

const CCoordsNoScale* CCharPose::GetCoordsNoScalePtr(int node) const {
  return node != -1 && (node >> 16 & 0x1f) == NAnim::kADT_CoordsNoScale && HasNode(node)
             ? GetValue< CCoordsNoScale, 4 >(node)
             : nullptr;
}

const CQuaternion* CCharPose::GetRotPtr(int node) const {
  return node != -1 && (node >> 16 & 0x1f) == NAnim::kADT_Rotation && HasNode(node) ? GetValue< CQuaternion, 8 >(node)
                                                                                    : nullptr;
}

// It asks for a rotation, too.
const CVector3f* CCharPose::GetVector3Ptr(int node) const {
  return node != -1 && (node >> 16 & 0x1f) == NAnim::kADT_Rotation && HasNode(node) ? GetValue< CVector3f, 8 >(node)
                                                                                    : nullptr;
}

bool CCharPose::SetStateBit(int state, bool on) {
  if (HasNode(state)) {
    SetBit(mData[uint(state) >> 21 & 7], state, on);
    return true;
  }
  return false;
}

bool CCharPose::GetStateBit(int state) const {
  if (HasNode(state)) {
    const CAnimFragData* const frag = mData[uint(state) >> 21 & 7][state & 0x1f];
    return (static_cast< const uint* >(frag->GetData())[uint(state) >> 10 & 0x3f] >> (uint(state) >> 5 & 0x1f) & 1) != 0;
  }
  return false;
}

bool validate_node_space(uint node) { return (node & 0x800000) == 0; }

bool validate_type_addr(uint node, NAnim::EAttrDataType type) {
  return validate_node_space(node) && ((node >> 16) & 0x1f) == uint(type);
}
