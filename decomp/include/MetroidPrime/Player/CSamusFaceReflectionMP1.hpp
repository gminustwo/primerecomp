#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CRandom16;
class CStateManager;

// Samus' face in the visor when something bright is before it. The fields' names are the GameCube game's.
class CSamusFaceReflectionMP1 {
public:
  explicit CSamusFaceReflectionMP1(const CStateManager& mgr);

  void Update(float dt, const CStateManager& mgr, CRandom16& random);
  void PreRender(CStateManager& mgr);
  void Draw(const CStateManager& mgr) const;

  static const int sFaceReflectionMode;

private:
  rstl::single_ptr< CModelDataMP1 > mModelData;
  CColor4f mColor;
  CUnitVector3f mLookDir;
  int x24_; // 1; the GameCube game counts the animation's state with it
  bool mHidden;
};
CHECK_SIZEOF(CSamusFaceReflectionMP1, 0x30);
