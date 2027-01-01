#pragma once

#include "MetroidPrime/CSceneGameDataMPT.hpp"
#include "types.h"

namespace NRenderSilhouette {
class IShellData;
}

namespace NRenderThermalVisor {
class IData;
}

// What the nodes of Prime 1 find in their scene while a picture is drawn. The names of the fields are guesses.
class CSceneGameDataMP1 : public CSceneGameDataMPT {
public:
  static const CFourCC skGameId;

  CSceneGameDataMP1();
  ~CSceneGameDataMP1() override;
  bool GetGameTypesMatch(CFourCC id) const override;

  const NRenderThermalVisor::IData* mThermalData;
  const NRenderSilhouette::IShellData* mShellData;
};
CHECK_SIZEOF(CSceneGameDataMP1, 0x18);
