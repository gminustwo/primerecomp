#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/string.hpp"
#include "types.h"

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptStreamedMusicMP1 : public CEntityMP1 {
public:
  CScriptStreamedMusicMP1(const CEntityInfoMP1& info, const rstl::string& fileName, bool noStopOnDeactivate,
                          float fadeIn, float fadeOut, int volume, bool loop, bool music, bool a);
  ~CScriptStreamedMusicMP1() override;

private:
  char x20_[0x48];
};
CHECK_SIZEOF(CScriptStreamedMusicMP1, 0x68);
