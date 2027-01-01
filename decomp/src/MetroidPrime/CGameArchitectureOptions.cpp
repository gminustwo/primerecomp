#include "MetroidPrime/CGameArchitectureOptions.hpp"

static CGameArchitectureOptions* sInstance = nullptr;

const CGameArchitectureOptions* CGameArchitectureOptions::GetInstance() { return sInstance; }

CGameArchitectureOptions* CGameArchitectureOptions::Instance() { return sInstance; }

CGameArchitectureOptions::CGameArchitectureOptions(const CAABox2i& screen)
: mPrimaryDisplay(EPrimaryDisplay(0)), mScreen(screen), x40_(true), x41_(false) {
  sInstance = this;
}

CGameArchitectureOptions::~CGameArchitectureOptions() { sInstance = nullptr; }

rstl::single_ptr< ISlot > CGameArchitectureOptions::ConnectProcessMovedToForegroundSignal(
    const TFunctorR< void, CGameArchitectureOptions& >& functor) {
  return mMovedToForeground.Connect(functor);
}

void CGameArchitectureOptions::NotifyProcessMovedToForeground() { mMovedToForeground.Send(*this); }

void CGameArchitectureOptions::SetPrimaryDisplay(EPrimaryDisplay display) { mPrimaryDisplay = display; }
