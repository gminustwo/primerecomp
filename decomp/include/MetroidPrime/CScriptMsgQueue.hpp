#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/blocked_queue.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;

// The messages that wait for their turn. The names of the fields and of the enums' values are guesses.
class CScriptMsgQueue {
public:
  enum EPumpMessagesOverTime { kPMOT_No, kPMOT_Yes };
  enum EForceAllowMsgPumping { kFAMP_No, kFAMP_Yes };

  CScriptMsgQueue(uint maxMsgs, EPumpMessagesOverTime overTime);

  void QueueScriptMsg(const CScriptMsg& msg);
  // Called once, when all messages are through.
  void ConnectOneTimePumpScriptMsgsCallback(const TFunctorR< void, CStateManager& >& callback);
  // Whether some are left for the next frame.
  bool PumpScriptMsgs(CStateManager& mgr, EForceAllowMsgPumping force);
  // Only the messages that delete something; all others are dropped.
  void PumpAllDeleteScriptMsgs(CStateManager& mgr);

  // The game inlines these; the names are guesses.
  inline int GetCount() const { return mMsgs.size(); }
  // To the memory that the messages of late have needed.
  inline void Shrink() {
    const rstl::blocked_queue_padding_data blocks = {ToBlocks(mPadding.mAtEachEnd), ToBlocks(mPadding.mAtLeast),
                                                     mPadding.mCompact};
    mMsgs.shrink_by_block(blocks);
  }
  inline void ShrinkToFit() { mMsgs.shrink_by_block(rstl::blocked_queue_padding_data{0, 0, 0}); }

private:
  void HandleScriptMsg(CStateManager& mgr, const CScriptMsg& msg);

  static constexpr ulong skBlockSize = 46;
  static inline ulong ToBlocks(ulong msgs) { return ulong(CMath::CeilingF(float(long(msgs)) / float(skBlockSize))); }

  rstl::blocked_queue< CScriptMsg, skBlockSize > mMsgs;
  rstl::blocked_queue_padding_data mPadding; // in messages, not blocks
  rstl::vector< TFunctorR< void, CStateManager& > > mCallbacks;
  uint mMaxMsgs;
  EPumpMessagesOverTime mOverTime;
  rstl::vector< CScriptMsg > mNewMsgs; // sent while another is handled: these come next
  bool mPumping;
};
CHECK_SIZEOF(CScriptMsgQueue, 0x88);
