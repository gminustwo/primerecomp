#pragma once

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CAnimRenderPool.hpp"
#include "Kyoto/Animation/CPooledName.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CActionData;
class CAnim;
class CAnimCollisionPrimData;
class CAnimTrans;
class CAnimTransLink;
class CAnimTransTarget;
class CAnimTransFade;
class CAnimFadeTarget;
class CChar;
class CCharPose;
class CDataStream;
class CEffectSet;
class CEventStreamDataSet;
class CGuid;
class CObjectTag;
class COutputStream;
class CPASDatabase;
class CStringHashedCase;
class CToken;
class IObjectStore;
namespace NAnimComp {
struct SConstPool;
}
namespace NAnimStream {
struct SFragDecode;
}

// What a kind of character is made of: the nodes of its skeleton, its models, animations and what goes with them. The
// numbers of nodes, animations and so on are their places in these lists. Most parts are one block of memory each, a
// header with its lists behind it. The names of all fields are guesses.
class CCharInfo {
public:
  struct SHeader {
    SHeader(int version);
    SHeader(CDataStream& in);
    void PutTo(COutputStream& out) const;

    uchar mVersion;
  };

  // Nodes with their names. The number of a node says where its value is: bits 0-4 the fragment, 5-15 where in it,
  // 16-20 the kind, 21-23 the space, and four flags.
  struct SNodeSet {
    SNodeSet(ushort count);
    ~SNodeSet();
    static SNodeSet* New(ushort count);
    static SNodeSet* Load(CDataStream& in);
    void LoadInto(CDataStream& in);
    void PutTo(COutputStream& out) const;

    // These four return -1 for none.
    uint GetNodeIdByHash(uint hash) const;
    uint GetNodeIdByName(const CStringHashedCase& name) const;
    int GetNodeIdxByNodeId(uint node) const;
    int GetNodeIdxFromPartialId(ushort node) const;
    bool ValidateNodeId(uint node) const;
    const NamedPool::SNameEntry* GetNodeNameEntryByIdx(int idx) const;
    CStringHashedCase GetNodeNameCopyByIdx(int idx) const;

    ushort mCount;
    const NamedPool::CNameSet* mNames;
    uint mNodes[1]; // as many as there are
  };

  // What is worked out of a pose to draw it.
  struct SRenderContext {
    SRenderContext();
    ~SRenderContext();
    static SRenderContext* New(ushort boneCount, ushort stateCount, ushort legacyCount, ushort dwordCount, int extraSize);
    static SRenderContext* Load(CDataStream& in);
    void PutTo(COutputStream& out) const;
    const CTransform4f* GetLegacyAbsInv(int id) const; // null: none

    inline void Setup(ushort boneCount, ushort stateCount, ushort legacyCount, ushort dwordCount, int extraSize);
    inline int GetTotalSize() const {
      return mExtraSize + (mLegacyCount + mBoneCount) * 0x32 + mStateCount * 2 + mDwordCount * 2 +
             int(sizeof(CTransform4f));
    }

    ushort mBoneCount;
    ushort mStateCount;
    ushort mDwordCount;
    ushort* mBones; // the nodes of all these, from here to the end is one block
    ushort* mStates;
    ushort* mDwords;
    CTransform4f* mAbsInv; // for each bone, back from where it is at first; the last one is for the whole character
    void* mExtra;
    CTransform4f* mLegacyAbsInv;
    ushort* mLegacyIds;
    int mLegacyCount;
    int mExtraSize;
  };
  CHECK_SIZEOF(SRenderContext, 0x48);

  struct SChannel {
    SChannel(const CPooledName& name);
    ~SChannel();
    static SChannel* New(int count);
    static SChannel* Load(CDataStream& in); // all of them, with their count
    void ReadIntoMemory(CDataStream& in);

    short x0_;
    bool mChain; // several animations at once, one on the other
    bool mAllowFade;
    CGuid mId;
    CPooledName mName;
  };
  CHECK_SIZEOF(SChannel, 0x20);

  // The fragments that animations fill in.
  struct SAnimContext {
    SAnimContext(uchar fragCount, uchar defaultCount, ushort relOpsSize, ushort defaultsSize, ushort resetsSize);
    ~SAnimContext();
    static SAnimContext* New(uchar fragCount, uchar defaultCount, ushort relOpsSize, ushort defaultsSize,
                             ushort resetsSize);
    static SAnimContext* Load(CDataStream& in);
    void ReadIntoMemory(CDataStream& in);

    uint GetStateAnimFragBits() const;
    uint GetMoveAnimFragBits() const;

    inline CAnimFragData** GetDefaults() const { return At< CAnimFragData* >(mDefaultsOffset); }
    inline CAnimFragData** GetResets() const { return At< CAnimFragData* >(mResetsOffset); }
    inline const uchar* GetRelOps() const { return At< uchar >(mRelOpsOffset); }

    template < typename T >
    inline T* At(ushort offset) const {
      return reinterpret_cast< T* >(const_cast< char* >(reinterpret_cast< const char* >(this)) + offset);
    }
    // One list of data for some fragments, with what it says about where they are.
    static inline void ReadFrags(CDataStream& in, SAnimContext& context, const uchar& count, const ushort& offset,
                                 const ushort& size);

    uchar mFragCount;
    uchar mDefaultCount;
    ushort mRelOpsSize;
    ushort mRelOpsOffset;
    ushort mDefaultsOffset;
    ushort mResetsOffset;
    ushort mDefaultsSize;
    ushort mResetsSize;
    ushort mEndOffset;
    SNodeSet* mNodes;
    SAnimFragInfo mFrags[1]; // as many as there are
  };
  CHECK_OFFSETOF(SAnimContext, mFrags, 0x18);

  // The fragments of the finished pose.
  struct SAbsContext {
    SAbsContext(uchar fragCount, ushort nodeCount, ushort opsSize, ushort ops2Size, ushort ops3Size);
    ~SAbsContext();
    static SAbsContext* New(uchar fragCount, ushort nodeCount, ushort opsSize, ushort ops2Size, ushort ops3Size);
    static SAbsContext* Load(CDataStream& in);
    void ConstructPtrs();
    void ReadIntoMemory(CDataStream& in);
    void Finalize();
    void PutTo(COutputStream& out) const;

    uint GetPrimaryAnchorNodeId() const; // these two return -1 for none
    uint GetBlendSpaceNodeId() const;
    int GetStateIdxStartFromFragment(int frag) const;

    ushort mFragCount;
    ushort mNodeCount;
    ushort mOpsSize;
    ushort mOps2Size;
    SAnimFragInfo* mFrags;
    SNodeSet* mNodes;
    uchar* mOps;
    uchar* mOps2;
    uchar* mOps3;
    uint* mParents; // of the nodes: a guess
    ushort mOps3Size;
    signed char mStateFragCount; // the fragments with states are one after the other
    signed char mFirstStateFrag;
    uchar x3c_; // 0xff: none
  };
  CHECK_SIZEOF(SAbsContext, 0x40);

  // Nodes that can stay where they are while the character moves.
  struct SAnchorInfo {
    SAnchorInfo(CDataStream& in);
    void PutTo(COutputStream& out) const;

    ushort mNode; // bits 0-15 of its number
    ushort x2_;
    uint x4_;
    uint x8_;
  };
  CHECK_SIZEOF(SAnchorInfo, 0xc);

  struct SPoseInfo {
    SPoseInfo(uchar count);
    ~SPoseInfo();
    static SPoseInfo* New(int count);
    static SPoseInfo* Load(CDataStream& in);
    void ReadIntoMemory(CDataStream& in);
    void PutTo(COutputStream& out) const;

    ushort mCount : 15;
    ushort mHasMovement : 1;
    ushort mData[1]; // as many as there are
  };

  struct SModelNode {
    SModelNode(const CPooledName& name, const CGuid& id, const CObjectId& model, int x10, int xc);
    SModelNode(CDataStream& in);
    SModelNode(const SModelNode& other);
    ~SModelNode();

    void SetModel(CToken* token) const; // now owns it
    void InitStaticBounds(const CCharInfo& info, const CAABox& modelBounds) const;

    CPooledName mName;
    uint mNameCRC;
    int xc_;
    int x10_;
    CGuid mId;
    uint mIdCRC;
    CObjectId mModelId;
    mutable const CAABox* mStaticBounds; // null, or the next
    mutable CAABox mBounds;
    mutable rstl::single_ptr< CToken > mModel;
  };
  CHECK_SIZEOF(SModelNode, 0x60);

  // A variant of the character, with other values for its variables.
  struct SSubChar {
    SSubChar(const CPooledName& name, const CGuid& id, short size, uchar varCount);
    ~SSubChar();
    static SSubChar* Load(CDataStream& in, SSubChar* at, short size);
    void ReadIntoMemory(CDataStream& in);

    int GetDataSize() const;
    void SetVars(CChar& chr) const;
    rstl::optional_object< int > FindComplexIntVarByHash(uint name) const;

    struct SVar {
      uint mName;
      int mOffset; // of its value in the data
      uint x8_;
    };
    inline const uchar* GetData() const { return reinterpret_cast< const uchar* >(this + 1); }
    inline uchar* GetData() { return reinterpret_cast< uchar* >(this + 1); }
    inline SVar* GetVars() const {
      return reinterpret_cast< SVar* >(const_cast< char* >(reinterpret_cast< const char* >(this)) + mVarsOffset);
    }

    CPooledName mName;
    CGuid mId;
    bool mHasOps; // that set the variables; they are the data
    uchar mVarCount;
    short mVarsOffset;
  };
  CHECK_SIZEOF(SSubChar, 0x20);

#pragma pack(push, 4)
  struct SSubCharData {
    SSubCharData(ushort count, const int* sizes);
    ~SSubCharData();
    static SSubCharData* New(short count, const int* sizes);
    static SSubCharData* Load(CDataStream& in);
    void ReadIntoMemory(CDataStream& in, const int* sizes);

    ushort mCount;
    short mDefault; // -1: none
    SSubChar* mSubChars[1]; // as many as there are
  };
#pragma pack(pop)

  // The things a node can stand for.
  struct SIdSet {
    SIdSet(int count, bool canBeNone);
    rstl::optional_object< int > FindIdx(const CGuid& id) const; // -1 for the id that is all zeros, if that may be

    short mCount;
    bool mCanBeNone;
    uchar x3_;
    CGuid mIds[1]; // as many as there are
  };

  // How to set nodes that are made of several.
  struct SComplexDataSet {
    SComplexDataSet(int count, int size);
    static SComplexDataSet* New(int count, int size);
    static SComplexDataSet* Load(CDataStream& in);
    void ReadIntoMemory(CDataStream& in);
    void PutTo(COutputStream& out) const;
    const uchar* FindComplex(uint node) const; // null: none

    struct SEntry {
      ushort mNode;
      ushort mOffset; // from the start of the set
    };

    short mCount;
    ushort mSize;
    SEntry mEntries[1]; // as many as there are, then the data
  };

  struct SEnumDataSet {
    SEnumDataSet(int count, int size);
    static SEnumDataSet* New(int count, int size);
    static SEnumDataSet* Load(CDataStream& in);
    void ReadIntoMemory(CDataStream& in);
    void PutTo(COutputStream& out) const;
    const SIdSet* FindIdSet(uint node) const; // null: none

    struct SEntry {
      uint mNode;
      uint mOffset; // from the start of the set
    };

    int mCount;
    int mSize;
    SEntry mEntries[1]; // as many as there are, then the data
  };

  // Which animation goes with which parameters.
  struct SAnimParamNode {
    SAnimParamNode(const CGuid& id, const rstl::rc_ptr< CPASDatabase >& database, uint legacyId);
    SAnimParamNode(CDataStream& in);
    SAnimParamNode(const SAnimParamNode& other);
    ~SAnimParamNode();
    void PutTo(COutputStream& out) const;

    CGuid mId;
    rstl::rc_ptr< CPASDatabase > mDatabase;
    uint mLegacyId;
  };
  CHECK_SIZEOF(SAnimParamNode, 0x28);

  struct SStreamFragDecodeData {
    SStreamFragDecodeData(int count);
    ~SStreamFragDecodeData();
    static SStreamFragDecodeData* New(int count);
    static SStreamFragDecodeData* Load(CDataStream& in);
    void PutTo(COutputStream& out) const;

    int mCount;
    NAnimStream::SFragDecode** mFrags;
  };

  struct SStreamConstData {
    SStreamConstData(int count);
    ~SStreamConstData();
    static SStreamConstData* New(int count);
    static SStreamConstData* Load(CDataStream& in);
    void PutTo(COutputStream& out) const;

    uint mCount;
    NAnimComp::SConstPool** mPools;
  };

  // The ways between animations.
#pragma pack(push, 4)
  struct STransData {
    STransData(short transitionCount, short fadeCount, short targetCount, short fadeTargetCount, short defaultTarget,
               short defaultFade, short phaseTimeCount, short idCount);
    ~STransData();
    static STransData* New(short transitionCount, short fadeCount, short targetCount, short fadeTargetCount,
                           short defaultTarget, short defaultFade, short phaseTimeCount, short idCount);
    static STransData* Load(CDataStream& in);
    void ReadIntoMemory(CDataStream& in);

    template < typename T >
    inline T* At(short offset) const {
      return reinterpret_cast< T* >(const_cast< char* >(reinterpret_cast< const char* >(this)) + offset);
    }
    inline CAnimTrans** GetTransitions() const { return At< CAnimTrans* >(mTransitionsOffset); }
    inline CAnimTransFade* GetFades() const { return At< CAnimTransFade >(mFadesOffset); }
    inline CAnimTransTarget* GetTargets() const { return At< CAnimTransTarget >(mTargetsOffset); }
    inline CAnimFadeTarget* GetFadeTargets() const { return At< CAnimFadeTarget >(mFadeTargetsOffset); }
    inline float* GetPhaseTimes() const { return At< float >(mPhaseTimesOffset); }
    inline CGuid* GetIds() const { return At< CGuid >(mIdsOffset); }

    short mTransitionCount;
    short mFadeCount;
    short mTargetCount;
    short mFadeTargetCount;
    short mTransitionsOffset;
    short mFadesOffset;
    short mTargetsOffset;
    short mFadeTargetsOffset;
    short mDefaultTarget; // which target and fade the animations have at first
    short mDefaultFade;
    short mPhaseTimeCount;
    short mPhaseTimesOffset;
    short mIdCount;
    short mIdsOffset;
  };
#pragma pack(pop)
  CHECK_SIZEOF(STransData, 0x1c);

  CCharInfo(CDataStream& in, const CObjectId& id);
  ~CCharInfo();
  static rstl::auto_ptr< CCharInfo > Load(CDataStream& in, IObjectStore* store, const CObjectId& id, bool lock);

  static uint GetReadVersion();
  static uint GetWriteVersion();
  static bool ValidateVersion(CDataStream& in);

  bool LockAllTokens(IObjectStore& store, const CObjectId& id);
  bool InitConstData();
  void ReleaseResources() const;
  bool GenerateDependencies(rstl::vector< CObjectTag >& tags, const CObjectId& id) const;

  rstl::optional_object< int > GetAnimIdByNameHash(uint name) const;
  rstl::optional_object< int > GetAnimIdByNamePrefix(const rstl::string& prefix) const;
  rstl::optional_object< int > GetAnimIdxByGuid(const CGuid& id) const;
  rstl::optional_object< int > GetAnimIdxByLegacyId(uint id) const;
  // These return null when there is none.
  const CAnim* GetAnimByGuid(const CGuid& id) const;
  const CGuid& GetAnimGuidByIdx(int idx) const;
  const CPooledName* GetAnimNameById(int idx) const;
  const CAnim* GetAnimByIdx(int idx) const;
  const CAnim* GetStreamByName(const CStringHashedCase& name) const;
  rstl::optional_object< double > GetAnimDurationNative(const CChar& chr, int anim) const;

  rstl::optional_object< int > GetModelIdxByNameHash(uint name) const;
  rstl::optional_object< int > GetModelIdxByNameHashCRC(uint name) const;
  rstl::optional_object< int > GetModelIdxByName(const CStringHashedCase& name) const;
  rstl::optional_object< int > GetModelIdxById(const CGuid& id) const;
  rstl::optional_object< int > GetModelIdxByIdHash(uint id) const;
  rstl::optional_object< int > GetModelIdxByObjId(const CGuid& id) const;

  const CAnimTrans* GetTransition(int idx) const;
  const NAnimStream::SFragDecode* GetFragDecode(int idx) const;

  // These return null or -1 when there is none.
  const SSubChar* GetSubCharById(const CGuid& id) const;
  int GetSubCharIdxById(const CGuid& id) const;
  int GetSubCharIdxByCRC32(uint name) const;
  int GetSubCharIdxByName(const CStringHashedCase& name) const;
  const SSubChar* GetSubCharByName(const CStringHashedCase& name) const;
  const SSubChar* GetSubCharByName_CaseInsensitive(const rstl::string& name) const;
  const SSubChar* GetDefaultSubChar() const;

  bool HasMovement() const;
  const SChannel* GetChannelByName(const CStringHashedCase& name) const;
  CAnimRenderDataRef AllocRenderData(const CCharPose& pose, const CAnimRenderDataRef& previous) const;
  const uchar* GetComplexOpForNodeId(uint node) const;
  const SIdSet* GetIdSetForNodeId(uint node) const;

  // The game inlines these; the names are guesses.
  inline const CObjectId& GetModelId(int model) const { return mModels[model].mModelId; }
  inline const SModelNode& GetModel(int model) const { return mModels[model]; }
  inline int GetModelCount() const { return mModelCount; }
  inline const CAnim* GetAnim(int anim) const { return mAnims[anim]; }
  inline bool HasAnimations() const { return mAnimationCount != 0; }
  inline int GetAnimationCount() const { return mAnimationCount; }
  inline const SSubChar& GetSubChar(int idx) const { return *mSubChars->mSubChars[idx]; }
  inline const SSubChar& GetFirstSubChar() const { return *mSubChars->mSubChars[mSubChars->mDefault]; }
  inline const CPooledNameData& GetNames() const { return *mNames; }
  inline const SPoseInfo& GetPoseInfo() const { return *mPoseInfo; }
  inline const SAnimContext& GetAnimContext() const { return *mAnimContext; }
  inline const SAbsContext& GetAbsContext() const { return *mAbsContext; }
  inline const SRenderContext& GetRenderContext() const { return *mRenderContext; }
  inline const SChannel& GetChannel(int channel) const { return mChannels.get()[channel]; }
  inline int GetChannelCount() const { return mChannelCount; }
  inline int GetSubCharCount() const { return mSubCharCount; }
  inline const SAnchorInfo& GetAnchor(int anchor) const { return mAnchors[anchor]; }
  inline int GetAnchorCount() const { return mAnchorCount; }
  inline const SAnimParamNode& GetAnimParams(int idx) const { return *mAnimParams[idx]; }
  inline int GetAnimParamCount() const { return mAnimParamCount; }
  inline const CObjectId& GetId() const { return mId; }
  inline const rstl::rc_ptr< CAnimCollisionPrimData >& GetCollision() const { return mCollision; }
  inline const CActionData* GetEvents() const { return mEvents.get(); }
  inline const CEffectSet* GetEffects() const { return mEffects.get(); }
  inline const CCharInfo* GetNext() const { return mNext; }
  inline const SStreamConstData* GetConstData() const { return mConstData.get(); }
  inline float GetPhaseTime(int idx) const { return mTransData->GetPhaseTimes()[idx]; }

private:
  friend class CCharRender;

  void InitAnimEventStreams();
  void InitAnimTransTargets();
  CAnimRenderData* AllocRenderData_Internal(const CCharPose& pose, const CAnimRenderDataRef& previous) const;

  inline const NamedPool::CNameSet* GetAnimNames() const { return mNames->GetSet(mAnimNames); }

  rstl::intrusive_ptr< CPooledNameData > mNames;
  rstl::single_ptr< SPoseInfo > mPoseInfo;
  rstl::single_ptr< SAnimContext > mAnimContext;
  rstl::single_ptr< SAbsContext > mAbsContext;
  rstl::single_ptr< SRenderContext > mRenderContext;
  rstl::single_ptr< SChannel > mChannels; // the first one
  uchar mModelCount;
  uchar mSubCharCount;
  uchar mChannelCount;
  uchar mAnchorCount;
  ushort mAnimationCount;
  ushort mAnimParamCount;
  short mAnimNames; // which set of names is that of the animations
  CAnim** mAnims;
  SAnchorInfo* mAnchors;
  SModelNode* mModels;
  rstl::single_ptr< SSubCharData > mSubChars;
  rstl::single_ptr< SComplexDataSet > mComplexData;
  rstl::single_ptr< SEnumDataSet > mEnumData;
  SAnimParamNode** mAnimParams;
  CObjectId mId;
  rstl::rc_ptr< CAnimCollisionPrimData > mCollision;
  rstl::single_ptr< CActionData > mEvents;
  rstl::single_ptr< SStreamFragDecodeData > mFragDecodeData;
  rstl::single_ptr< SStreamConstData > mConstData;
  rstl::single_ptr< STransData > mTransData;
  CCharInfo* mNext; // the file can have several
  rstl::single_ptr< CEffectSet > mEffects;
  rstl::single_ptr< CEventStreamDataSet > mEventStreams;
  CGuid* mAnimIds;
  uint* mAnimLegacyIds; // in the same block
  mutable CAnimRenderPool mRenderPool;

  friend struct SCharInfoLayout;
};
CHECK_SIZEOF(CCharInfo, 0xf8);
CHECK_SIZEOF(rstl::optional_object< int >, 0x8);
struct SCharInfoLayout {
  CHECK_OFFSETOF(CCharInfo, mAnimationCount, 0x34);
  CHECK_OFFSETOF(CCharInfo, mModels, 0x50);
  CHECK_OFFSETOF(CCharInfo, mId, 0x78);
  CHECK_OFFSETOF(CCharInfo, mEvents, 0x98);
  CHECK_OFFSETOF(CCharInfo, mNext, 0xb8);
  CHECK_OFFSETOF(CCharInfo, mRenderPool, 0xe0);
};

// Tells what is read from a stream which character it belongs to.
class CDataStreamCharInfoContext : public CDataStreamContext {
public:
  CDataStreamCharInfoContext(CCharInfo& info, CDataStream& stream);
  ~CDataStreamCharInfoContext() override;

  inline CCharInfo& GetInfo() const { return mInfo; }

  static const CGuid sDataContextId;

private:
  CCharInfo& mInfo;
};
CHECK_SIZEOF(CDataStreamCharInfoContext, 0x30);
