#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

// What comes with a message.
class IRenderJobMsgData {
public:
  virtual ~IRenderJobMsgData();
  virtual const int& GetFourCC() const = 0;
};
CHECK_SIZEOF(IRenderJobMsgData, 0x8);

// Something for a job. Every kind of job has its own numbers for them.
class CRenderJobMsg {
public:
  // The names are guesses.
  inline CRenderJobMsg() : mMsg(-1) {}
  inline CRenderJobMsg(int msg, const rstl::rc_ptr< IRenderJobMsgData >& data) : mMsg(msg), mData(data) {}
  inline int GetMsg() const { return mMsg; }
  inline const rstl::rc_ptr< IRenderJobMsgData >& GetData() const { return mData; }

private:
  int mMsg;
  rstl::rc_ptr< IRenderJobMsgData > mData;
};
CHECK_SIZEOF(CRenderJobMsg, 0x18);

// One value as a message's data. The four letters tell what it is.
template < typename T, int FourCC >
class CTemplatedRenderJobMsgData1 : public IRenderJobMsgData {
public:
  // Kept with the first letter first.
  inline explicit CTemplatedRenderJobMsgData1(const T& value)
  : mFourCC(int(__builtin_bswap32(uint(FourCC)))), mValue(value) {}
  inline explicit CTemplatedRenderJobMsgData1(T&& value)
  : mFourCC(int(__builtin_bswap32(uint(FourCC)))), mValue(rstl::move(value)) {}
  ~CTemplatedRenderJobMsgData1() override {}
  const int& GetFourCC() const override { return mFourCC; }

  inline const T& GetValue() const { return mValue; } // the name is a guess

private:
  int mFourCC;
  T mValue;
};

// A message with one value. The name is a guess.
template < int Msg, typename T, int FourCC >
class TRenderJobMsg1 {
public:
  typedef CTemplatedRenderJobMsgData1< T, FourCC > TData;

  static inline CRenderJobMsg Build(const T& value) {
    return CRenderJobMsg(Msg, rstl::ncrc_ptr< TData >(rstl::make_ncrc_ptr< TData >(value)));
  }
  static inline CRenderJobMsg BuildMoved(T&& value) {
    return CRenderJobMsg(Msg, rstl::ncrc_ptr< TData >(rstl::make_ncrc_ptr< TData >(rstl::move(value))));
  }
  // What came with a message of this kind; nothing checks the letters.
  static inline const T& Get(const CRenderJobMsg& msg) {
    return static_cast< const TData* >(msg.GetData().get())->GetValue();
  }
};
