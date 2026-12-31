#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Graphics/ISceneNode.hpp"
#include "types.h"

// What the game's side has of a node.
class ISceneNodeHandle {
public:
  virtual ~ISceneNodeHandle();
};
CHECK_SIZEOF(ISceneNodeHandle, 0x8);

// The game's side makes it, and the scene fills it in when it makes the node.
class CSceneNodeHandle final : public ISceneNodeHandle {
public:
  CSceneNodeHandle();

  void Assign(ISceneNode::EType type, uint index);
  void Clear();

  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  // The names are guesses.
  inline bool IsValid() const { return mIndex != uint(-1); }
  inline ISceneNode::EType GetType() const { return mType; }
  inline uint GetIndex() const { return mIndex; }

private:
  ISceneNode::EType mType;
  uint mIndex;
};
CHECK_SIZEOF(CSceneNodeHandle, 0x10);
