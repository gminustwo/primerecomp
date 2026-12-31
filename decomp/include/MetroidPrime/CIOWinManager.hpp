#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "types.h"

// Hands the messages to all windows and draws them.
class CIOWinManager {
public:
  CIOWinManager();
  ~CIOWinManager();

  const rstl::ncrc_ptr< CIOWin > FindIOWin(const rstl::string& name) const;
  void RemoveAllIOWins();
  void AddIOWin(const rstl::ncrc_ptr< CIOWin >& win, IOWinPriorities::EIOWinMsgPriority msgPriority,
                IOWinPriorities::EIOWinDrawPriority drawPriority);
  void RemoveIOWin(const rstl::ncrc_ptr< CIOWin >& win);
  void ChangeIOWinPriority(const rstl::ncrc_ptr< CIOWin >& win, IOWinPriorities::EIOWinMsgPriority msgPriority,
                           IOWinPriorities::EIOWinDrawPriority drawPriority);
  void PumpMessages(CArchitectureQueue& queue);
  void DistributeOneMessage(const CArchitectureMessage& message, CArchitectureQueue& queue);
  CIOWin::EMessageResult OnIOWinMessage(const CArchitectureMessage& message);
  bool DoesDrawCoverScreen(const CGameDrawState& state) const;
  bool RequiresDraw(const CGameDrawState& state) const;
  void Draw(const CGameDrawState& state) const;
  void ClearFrameData();
  // The game inlines it; the name is a guess.
  inline bool IsEmpty() const { return mMessageList == nullptr && mDrawList == nullptr; }

private:
  // The names are the older games'.
  struct IOWinPQNode {
    inline IOWinPQNode(const rstl::ncrc_ptr< CIOWin >& win, int priority, IOWinPQNode* next)
    : mIOWin(win), mPriority(priority), mNext(next) {}
    inline const rstl::ncrc_ptr< CIOWin > GetIOWin() const { return mIOWin; }

    rstl::ncrc_ptr< CIOWin > mIOWin;
    int mPriority;
    IOWinPQNode* mNext;
  };

  static inline void Add(IOWinPQNode*& list, const rstl::ncrc_ptr< CIOWin >& win, int priority);
  static inline void Remove(IOWinPQNode*& list, const rstl::ncrc_ptr< CIOWin >& win);

  IOWinPQNode* mDrawList;
  IOWinPQNode* mMessageList;
  CArchitectureQueue mLocalQueue;
  CIOWinUtils mUtils;
};
