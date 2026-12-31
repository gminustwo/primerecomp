#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

namespace NSceneNode {
enum EMsg { kM_0, kM_1, kM_2, kM_3, kM_9 = 9 }; // every kind of node has its own meaning for them
} // namespace NSceneNode

// What comes with a message.
class ISceneNodeMsgData {
public:
  virtual ~ISceneNodeMsgData();
  virtual const int& GetFourCC() const = 0;
};
CHECK_SIZEOF(ISceneNodeMsgData, 0x8);

// Something for one node of a scene.
class CSceneNodeMsg {
public:
  CSceneNodeMsg(NSceneNode::EMsg msg, const rstl::rc_ptr< ISceneNodeMsgData >& data);
  ~CSceneNodeMsg();

  // The names are guesses.
  inline CSceneNodeMsg(const CSceneNodeMsg& other) : mMsg(other.mMsg), mData(other.mData) {}
  inline NSceneNode::EMsg GetMsg() const { return mMsg; }
  inline const rstl::rc_ptr< ISceneNodeMsgData >& GetData() const { return mData; }

private:
  NSceneNode::EMsg mMsg;
  rstl::rc_ptr< ISceneNodeMsgData > mData;
};
CHECK_SIZEOF(CSceneNodeMsg, 0x18);

// One value as a message's data. The four letters tell what it is.
template < typename T, int FourCC >
class CTemplatedSceneNodeMsgData1 : public ISceneNodeMsgData {
public:
  // Kept with the first letter first.
  inline explicit CTemplatedSceneNodeMsgData1(const T& value)
  : mFourCC(int(__builtin_bswap32(uint(FourCC)))), mValue(value) {}
  ~CTemplatedSceneNodeMsgData1() override {}
  const int& GetFourCC() const override { return mFourCC; }

  inline const T& GetValue() const { return mValue; } // the name is a guess

private:
  int mFourCC;
  T mValue;
};

// A message with one value.
template < NSceneNode::EMsg Msg, typename T, int FourCC >
class TSceneNodeMsg1 {
public:
  typedef CTemplatedSceneNodeMsgData1< T, FourCC > TData;

  static CSceneNodeMsg Build(const T& value) {
    return CSceneNodeMsg(Msg, rstl::ncrc_ptr< TData >(rstl::make_ncrc_ptr< TData >(value)));
  }
  // What came with a message of this kind; nothing checks the letters. The name is a guess.
  static inline const T& Get(const CSceneNodeMsg& msg) {
    return static_cast< const TData* >(msg.GetData().get())->GetValue();
  }
};
