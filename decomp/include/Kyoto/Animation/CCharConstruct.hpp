#pragma once

#include "Kyoto/Animation/CCharRenderProxyBuilder.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/SObjectInfo.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CChar;
class CAnimGraph;
class CCharInfo;
class CCharPose;
class CCharRender;
class CEventData;
class CObjectId;
class CSceneProxy;

// What a character is made from. The names of the fields are guesses.
class CCharConstruct {
public:
  CCharConstruct(const TLockedToken< CCharInfo >& info, uint owner);
  ~CCharConstruct();

  // How far one part is from another, 0 for none.
  int PtrOffset(const void* from, const void* to) const;

  CChar* New(const rstl::optional_object< CObjectId >& area);
  rstl::ncrc_ptr< CChar > NewRC(const rstl::optional_object< CObjectId >& area);

  const TLockedToken< CCharInfo >* mInfo;
  bool mActive;
  uint xc_;
  int mSubChar;
  int mStoreId;
  int mStateManagerType;
  uint mOwner;
  rstl::intrusive_ptr< NGame::SObjectInfo > mObjectInfo;
  rstl::ncrc_ptr< CSceneProxy > mScene;
  rstl::rc_ptr< ICharRenderProxyBuilder > mBuilder;

  const char* mDebugName; // it goes into the state data
  int mTotalSize; // the sizes of its parts
  int mCharSize;
  int mAnimGraphSize;
  int mPoseSize;
  int mEventDataSize;
  int mRenderSize;
  int mActorInfoSize;
  int mStateDataSize;
  void* mMemory; // and where they are. All of them are in one block
  CChar* mCharMemory;
  CAnimGraph* mAnimGraph;
  CCharPose* mPose;
  CEventData* mEventData;
  CCharRender* mRender;
  void* mActorInfo;
  void* mStateData;
};
CHECK_SIZEOF(CCharConstruct, 0xb0);
CHECK_OFFSETOF(CCharConstruct, mBuilder, 0x38);
