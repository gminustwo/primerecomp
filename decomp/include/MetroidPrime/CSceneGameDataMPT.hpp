#pragma once

#include "Kyoto/Graphics/ISceneGameData.hpp"
#include "types.h"

// What the games of the trilogy have in common.
class CSceneGameDataMPT : public ISceneGameData {
public:
  static const CFourCC skGameId;

  CSceneGameDataMPT();
  ~CSceneGameDataMPT() override;
  bool GetGameTypesMatch(CFourCC id) const override;
};
CHECK_SIZEOF(CSceneGameDataMPT, 0x8);
