#include "MetroidPrime/CGameGraphics.hpp"

CGameGraphics::CGameGraphics() : mContextBounds(0, 0, 0, 0), x10_(true) {}

CGameGraphics::~CGameGraphics() {}

void CGameGraphics::SetContextBounds(const CAABox2i& bounds) { mContextBounds = bounds; }

const CAABox2i& CGameGraphics::GetContextBounds() const { return mContextBounds; }

int CGameGraphics::GetContextWidth() const { return mContextBounds.GetWidth(); }

int CGameGraphics::GetContextHeight() const { return mContextBounds.GetHeight(); }
