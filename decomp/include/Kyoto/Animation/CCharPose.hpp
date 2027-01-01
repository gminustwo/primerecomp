#pragma once

#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CChar;
class CCharConstruct;
class CCharInfo;
class CCoordsNoScale;
class CStringHashedCase;

namespace NAnim {
enum EAttrDataType { // the names are guesses
  kADT_Coords = 3,
  kADT_CoordsNoScale = 4,
  kADT_Rotation = 8,
};
} // namespace NAnim

// What a pose needs besides its values. The names of the fields are guesses.
struct SCharPoseExt {
  SCharPoseExt(CCharConstruct& construct);
  ~SCharPoseExt();
  void AddProcedural(const rstl::intrusive_ptr< CCharSolver >& solver);

  inline CChar* GetChar() { return reinterpret_cast< CChar* >(reinterpret_cast< char* >(this) + mChar); }

  const uchar* mRelOps;
  const uchar* mAbsOps;
  rstl::intrusive_ptr< NGame::SObjectInfo > mObjectInfo;
  CAnimFragData** mRestored; // what the fragments were before
  rstl::intrusive_ptr< CCharSolver > mSolvers;
  short mChar;        // where it is from here
  short mCharToLocal; // the same from the pose
};
CHECK_SIZEOF(SCharPoseExt, 0x30);

// The part of a CChar with its skeleton. The names of the fields are guesses.
#pragma pack(push, 4)
class CCharPose {
public:
  enum EUpdateFlags { // what is still to do. The names are guesses
    kUF_Simplify = 0x1,
    kUF_SetupSolve = 0x2,
    kUF_SetupMove = 0x4,
    kUF_SetupEvents = 0x8,
    kUF_NodeIds = 0x10,
    kUF_Apply = 0x20,
    kUF_NewNodes = 0x3e, // all of these but the first
    kUF_Relative = 0x40,
    kUF_Absolute = 0x80,
    kUF_Done = 0x100,
  };
  // Which node, as CCharInfo::SNodeSet has it.
  enum ESpace { kS_Anim = 0, kS_Relative = 2, kS_Absolute = 3 }; // the names are guesses

  CCharPose(CCharConstruct& construct);
  ~CCharPose();
  static bool InitConstruct(CCharConstruct& construct);
  static CCharPose* New(CCharConstruct& construct);
  void InitCharacter(CChar& chr);

  bool SetActiveAnchor(const CChar& chr, uint node);
  void Reset(const CChar& chr);
  // Fragments that an animation has no values for get what they had at first, or what was there before.
  void SetupFragBits_NoRestore(const CChar& chr, uint bits, uint mask);
  void SetupFragBits(uint bits, uint mask);
  void Solve(CChar& chr);
  bool SetEnableProcedural(bool enable);
  rstl::intrusive_ptr< CCharSolver > GetProceduralByHash(uint name) const;
  rstl::intrusive_ptr< CCharSolver > GetProcedural(const CStringHashedCase& name) const;

  static bool ValidateAddr(uint node, NAnim::EAttrDataType type);
  static bool ValidateAddrSet(int count, const uint* nodes, NAnim::EAttrDataType type);
  bool SetDwordValue(uint node, uint value);
  bool SetComplexDwordValue(uint node, uint value);
  bool SetDwordValueExt(uint node, uint value);
  bool GetDwordValue_Raw(uint node, uint& value) const;
  bool GetDwordValueSet(int count, const uint* nodes, uint* values) const;
  bool SetRelCoords(int node, const CCoords& coords);
  CCoords GetRelCoords(int node) const;
  CTransform4f GetAbsTransform(int node) const;
  // These return null when there is none.
  const CTransform4f* GetTransformPtr(int node) const;
  const CCoords* GetCoordsPtr(int node) const;
  const CCoordsNoScale* GetCoordsNoScalePtr(int node) const;
  const CQuaternion* GetRotPtr(int node) const;
  const CVector3f* GetVector3Ptr(int node) const;
  bool SetStateBit(int state, bool on);
  bool GetStateBit(int state) const;

  // Where the character is. The game inlines these; the names are guesses.
  inline const NGame::SObjectInfo& GetObjectInfo() const { return *Ext().mObjectInfo; }
  inline NGame::SObjectInfo& GetObjectInfo() { return *Ext().mObjectInfo; }
  inline SCharPoseExt& Ext() { return *reinterpret_cast< SCharPoseExt* >(reinterpret_cast< char* >(this) + mModel); }
  inline const SCharPoseExt& Ext() const {
    return *reinterpret_cast< const SCharPoseExt* >(reinterpret_cast< const char* >(this) + mModel);
  }
  inline CCoords& CharToLocal() {
    return *reinterpret_cast< CCoords* >(reinterpret_cast< char* >(this) + Ext().mCharToLocal);
  }
  inline CCoordsNoScale* Movement() {
    return mMovement != 0 ? reinterpret_cast< CCoordsNoScale* >(reinterpret_cast< char* >(this) + mMovement) : nullptr;
  }
  inline void SetHasCharToLocal(bool has) { mHasCharToLocal = has; }
  inline bool HasCharToLocal() const { return mHasCharToLocal; }
  inline void SetX27(bool on) { x27_ = on; } // the war wasps clear it
  inline bool GetX27() const { return x27_; }
  inline uchar GetMovementParts() const { return mMovementParts; }
  inline void SetMovementParts(uchar parts) { mMovementParts = parts; }
  inline uint GetRestorableFrags() const { return mRestorableFrags; }
  inline ushort GetX20() const { return x20_; }
  inline uint GetActiveAnchor() const { return mActiveAnchor; }
  inline uint GetBlendSpaceNode() const { return mBlendSpaceNode; }
  inline uint GetAnchorBlendNode() const { return mAnchorBlendNode; }
  inline short GetCounter() const { return mCounter; }
  inline CAnimFragData** GetSpace(int space) const { return mData[space]; }
  // What is to do again after a change.
  inline void SetUpdateFlags(uint flags) { mUpdateFlags |= mUpdateMask & flags; }
  inline void ForceUpdateFlags(uint flags) { mUpdateFlags |= flags; }
  inline void ClearUpdateFlags(uint flags) { mUpdateFlags &= ~flags; }
  inline bool HasUpdateFlags(uint flags) const { return (mUpdateFlags & flags) != 0; }

  // The value of a node in one of the fragments. Step is how many bytes there are from one to the next.
  template < typename T, int Step >
  static inline T* GetValue(CAnimFragData* const* frags, uint node) {
    return reinterpret_cast< T* >(static_cast< char* >(frags[node & 0x1f]->GetData()) + (node >> 5 & 0x7ff) * Step);
  }
  template < typename T, int Step >
  inline T* GetValue(uint node) const {
    return GetValue< T, Step >(mData[node >> 21 & 7], node);
  }

  // A bit of a state.
  static inline void SetBit(CAnimFragData* const* frags, uint node, bool on) {
    uint& word = static_cast< uint* >(frags[node & 0x1f]->GetData())[node >> 10 & 0x3f];
    word = (word & ~(1 << (node >> 5 & 0x1f))) | uint(on) << (node >> 5 & 0x1f);
  }

private:
  inline bool SetAnchor(const CChar& chr, uint node);
  inline bool HasNode(int node) const { return node != -1 && mData[uint(node) >> 21 & 7] != nullptr; }

  int x0_;
  uint mUpdateFlags;
  uint mUpdateMask;
  uint mActiveAnchor;
  uint mBlendSpaceNode;
  uint mAnchorBlendNode; // of the anchor
  uint mFrags;           // the ones with something else than at first
  uint mRestorableFrags; // no states and nothing that moves the character
  short x20_; // the same
  short mCounter; // goes up whenever the pose changes
  bool x24_;
  bool mHasCharToLocal;
  uchar mMovementParts;
  bool x27_;
  short mModel;                  // where the SCharPoseExt is from here
  short mMovement;               // the same for how far it moves, 0 when it doesn't
  CAnimFragData** mData[4]; // for each space, as many as the character says. Then the other parts
};
#pragma pack(pop)
CHECK_SIZEOF(CCharPose, 0x4c);
