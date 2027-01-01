#include "MetroidPrime/CIOWin.hpp"

CIOWin::CIOWin(const rstl::string& name) : mName(name) {}

CIOWin::~CIOWin() {}

const rstl::string& CIOWin::GetName() const { return mName; }

CIOWin::EMessageResult CIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue&, CIOWinUtils&) {
  return message.GetType() == kAM_PrepareForShutdown ? kMR_RemoveIOWin : kMR_Normal;
}

bool CIOWin::DoesDrawCoverScreen(const CGameDrawState&) const { return false; }

bool CIOWin::RequiresDraw(const CGameDrawState&) const { return false; }

bool CIOWin::GetIsContinueDraw() const { return true; }

bool CIOWin::GetIsForceDraw() const { return false; }

void CIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {}

void CIOWin::PreDraw() const {}

void CIOWin::PostDraw(const CGameDrawState&) const {}

CIOWinUtils::CIOWinUtils(TFunctorR< const rstl::ncrc_ptr< CIOWin >, const rstl::string& > findIOWin)
: mFindIOWin(findIOWin) {}

const rstl::ncrc_ptr< CIOWin > CIOWinUtils::FindIOWinByName(const rstl::string& name) const {
  return mFindIOWin ? mFindIOWin(name) : rstl::ncrc_ptr< CIOWin >();
}

void CIOWinUtils::ClearFrameData() { mFrameData = SFrameData(); }

const CIOWinUtils::SFrameData& CIOWinUtils::GetFrameData() const { return mFrameData; }

CIOWinUtils::SFrameData& CIOWinUtils::FrameData() { return mFrameData; }

// Nothing else of it is in the game.
struct SIOWinFrameData {
  SIOWinFrameData();
};

SIOWinFrameData::SIOWinFrameData() {}
