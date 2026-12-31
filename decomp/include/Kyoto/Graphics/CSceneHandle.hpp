#pragma once

#include "types.h"

class CScene;

// What the game's side has of a scene.
class ISceneHandle {
public:
  virtual ~ISceneHandle();
};
CHECK_SIZEOF(ISceneHandle, 0x8);

class CSceneHandle : public ISceneHandle {
public:
  CSceneHandle();

  // The names are guesses.
  inline int GetIndex() const { return mIndex; }
  inline void SetIndex(int index) { mIndex = index; }

private:
  int mIndex; // the scene's place in the CRenderManager
};
CHECK_SIZEOF(CSceneHandle, 0x10);
