#include "Kyoto/Basics/COsContext.hpp"

static COsContext::ERegion sRegion = COsContext::ERegion(-1);
static COsContext::ELanguage sLanguage = COsContext::ELanguage(-1);

COsContext::ERegion COsContext::GetRegion() { return sRegion; }

void COsContext::SetRegion(ERegion region) { sRegion = region; }

COsContext::ELanguage COsContext::GetLanguage() { return sLanguage; }

void COsContext::SetLanguage(ELanguage language) { sLanguage = language; }

int COsContext::GetScreenWidth() { return 1600; }

int COsContext::GetScreenHeight() { return 900; }

int COsContext::GetHandheldFullWidth() { return 1024; }

int COsContext::GetHandheldFullHeight() { return 576; }

int COsContext::GetHandheldContentWidth() { return 1024; }

int COsContext::GetHandheldContentHeight() { return 576; }

bool COsContext::IsReadyToQuit() const { return mQuit; }

NHardwareContext::EMode COsContext::GetHardwareMode() const { return mHardwareMode; }
