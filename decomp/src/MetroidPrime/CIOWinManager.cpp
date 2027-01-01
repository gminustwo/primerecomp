#include "MetroidPrime/CIOWinManager.hpp"

#include "MetroidPrime/NArchMsg.hpp"

CIOWinManager::CIOWinManager()
: mDrawList(nullptr)
, mMessageList(nullptr)
, mUtils(TFunctorR< const rstl::ncrc_ptr< CIOWin >, const rstl::string& >()) {
  mUtils =
      CIOWinUtils(TFunctorR< const rstl::ncrc_ptr< CIOWin >, const rstl::string& >(this, &CIOWinManager::FindIOWin));
}

const rstl::ncrc_ptr< CIOWin > CIOWinManager::FindIOWin(const rstl::string& name) const {
  for (const IOWinPQNode* node = mMessageList; node != nullptr; node = node->mNext) {
    if (node->GetIOWin()->GetName() == name) {
      return node->mIOWin;
    }
  }
  for (const IOWinPQNode* node = mDrawList; node != nullptr; node = node->mNext) {
    if (node->GetIOWin()->GetName() == name) {
      return node->mIOWin;
    }
  }
  return rstl::ncrc_ptr< CIOWin >();
}

CIOWinManager::~CIOWinManager() { RemoveAllIOWins(); }

void CIOWinManager::RemoveAllIOWins() {
  while (mMessageList != nullptr) {
    RemoveIOWin(mMessageList->GetIOWin());
  }
  while (mDrawList != nullptr) {
    RemoveIOWin(mDrawList->GetIOWin());
  }
}

inline void CIOWinManager::Add(IOWinPQNode*& list, const rstl::ncrc_ptr< CIOWin >& win, int priority) {
  IOWinPQNode* previous = nullptr;
  IOWinPQNode* node = list;
  while (node != nullptr && node->mPriority < priority) {
    previous = node;
    node = node->mNext;
  }
  IOWinPQNode* const added = NEW IOWinPQNode(win, priority, node);
  (previous != nullptr ? previous->mNext : list) = added;
}

void CIOWinManager::AddIOWin(const rstl::ncrc_ptr< CIOWin >& win, IOWinPriorities::EIOWinMsgPriority msgPriority,
                             IOWinPriorities::EIOWinDrawPriority drawPriority) {
  Add(mMessageList, win, msgPriority);
  Add(mDrawList, win, drawPriority);
}

inline void CIOWinManager::Remove(IOWinPQNode*& list, const rstl::ncrc_ptr< CIOWin >& win) {
  IOWinPQNode* previous = nullptr;
  for (IOWinPQNode* node = list; node != nullptr; node = node->mNext) {
    if (node->GetIOWin() == win) {
      (previous != nullptr ? previous->mNext : list) = node->mNext;
      delete node;
      return;
    }
    previous = node;
  }
}

void CIOWinManager::RemoveIOWin(const rstl::ncrc_ptr< CIOWin >& win) {
  Remove(mMessageList, win);
  Remove(mDrawList, win);
}

void CIOWinManager::ChangeIOWinPriority(const rstl::ncrc_ptr< CIOWin >& win,
                                        IOWinPriorities::EIOWinMsgPriority msgPriority,
                                        IOWinPriorities::EIOWinDrawPriority drawPriority) {
  RemoveIOWin(win);
  AddIOWin(win, msgPriority, drawPriority);
}

void CIOWinManager::PumpMessages(CArchitectureQueue& queue) {
  while (!queue.IsEmpty()) {
    DistributeOneMessage(queue.Pop(), queue);
  }
}

void CIOWinManager::DistributeOneMessage(const CArchitectureMessage& message, CArchitectureQueue& queue) {
  CArchitectureMessage toAll(message);
  IOWinPQNode* node = mMessageList;
  while (node != nullptr) {
    const rstl::ncrc_ptr< CIOWin > win = node->GetIOWin();
    const CIOWin::EMessageResult result = win->OnMessage(toAll, mLocalQueue, mUtils);
    while (!mLocalQueue.IsEmpty()) {
      const CArchitectureMessage local = mLocalQueue.Pop();
      if (local.GetTarget() == kAMT_IOWinManager) {
        if (OnIOWinMessage(local) == CIOWin::kMR_Exit) {
          toAll = NArchMsg::GetParm_ReplaceMessage(local).mMessage;
        }
      } else {
        queue.Push(local);
      }
    }
    node = node->mNext;
    if (result == CIOWin::kMR_RemoveIOWinAndExit || result == CIOWin::kMR_RemoveIOWin) {
      RemoveIOWin(win);
    }
    if (result == CIOWin::kMR_Exit || result == CIOWin::kMR_RemoveIOWinAndExit) {
      break;
    }
  }
}

CIOWin::EMessageResult CIOWinManager::OnIOWinMessage(const CArchitectureMessage& message) {
  switch (message.GetType()) {
  case kAM_DeleteIOWin: {
    const rstl::ncrc_ptr< CIOWin > win = FindIOWin(NArchMsg::GetParm_DeleteIOWin(message).mString);
    if (win) {
      RemoveIOWin(win);
    }
    return CIOWin::kMR_Normal;
  }
  case kAM_CreateIOWin: {
    const CArchMsgParmInt32Int32CIOWinPtr& parm = NArchMsg::GetParm_CreateIOWin(message);
    AddIOWin(parm.mIOWin, IOWinPriorities::EIOWinMsgPriority(parm.mInt1),
             IOWinPriorities::EIOWinDrawPriority(parm.mInt2));
    return CIOWin::kMR_Normal;
  }
  case kAM_ChangeIOWinPriority: {
    const CArchMsgParmInt32Int32String& parm = NArchMsg::GetParm_ChangeIOWinPriority(message);
    const IOWinPriorities::EIOWinMsgPriority msgPriority = IOWinPriorities::EIOWinMsgPriority(parm.mInt1);
    const IOWinPriorities::EIOWinDrawPriority drawPriority = IOWinPriorities::EIOWinDrawPriority(parm.mInt2);
    const rstl::ncrc_ptr< CIOWin > win = FindIOWin(parm.mString);
    if (win) {
      ChangeIOWinPriority(win, msgPriority, drawPriority);
    }
    return CIOWin::kMR_Normal;
  }
  case kAM_ReplaceMessage:
    return CIOWin::kMR_Exit;
  default:
    return CIOWin::kMR_Normal;
  }
}

bool CIOWinManager::DoesDrawCoverScreen(const CGameDrawState& state) const {
  for (const IOWinPQNode* node = mDrawList; node != nullptr; node = node->mNext) {
    if (node->GetIOWin()->DoesDrawCoverScreen(state)) {
      return true;
    }
  }
  return false;
}

bool CIOWinManager::RequiresDraw(const CGameDrawState& state) const {
  for (const IOWinPQNode* node = mDrawList; node != nullptr; node = node->mNext) {
    if (node->GetIOWin()->RequiresDraw(state)) {
      return true;
    }
  }
  return false;
}

void CIOWinManager::Draw(const CGameDrawState& state) const {
  const IOWinPQNode* first = mDrawList;
  uint priorities = 0; // of those to draw, a bit each
  bool goOn = true;
  for (const IOWinPQNode* node = mDrawList; node != nullptr; node = node->mNext) {
    const CIOWin* const win = node->GetIOWin().get();
    if ((goOn || win->GetIsForceDraw()) && win->RequiresDraw(state)) {
      priorities |= 1 << node->mPriority;
    }
    goOn &= win->GetIsContinueDraw();
    if (win->DoesDrawCoverScreen(state)) {
      first = node;
    }
  }
  for (const IOWinPQNode* node = first; node != nullptr; node = node->mNext) {
    if ((priorities & (1 << node->mPriority)) != 0) {
      node->GetIOWin()->PreDraw();
    }
  }
  for (const IOWinPQNode* node = first; node != nullptr; node = node->mNext) {
    if ((priorities & (1 << node->mPriority)) != 0) {
      node->GetIOWin()->Draw(state, mUtils);
    }
  }
  for (const IOWinPQNode* node = first; node != nullptr; node = node->mNext) {
    if ((priorities & (1 << node->mPriority)) != 0) {
      node->GetIOWin()->PostDraw(state);
    }
  }
}

void CIOWinManager::ClearFrameData() { mUtils.ClearFrameData(); }
