#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CEntityGOC;
class CStateManagerObject;

// Goes through the components of an object, once or several times. The names of the fields are guesses.
class CEntityComponentsHelper {
public:
  CEntityComponentsHelper();

  void PrepareForEntity(const CEntityGOC& entity, ulong loops);
  void Clear();
  bool HasComponent() const;
  bool HadComponent() const;
  const TUniqueId& GetNext(const CStateManagerObject& objects) const;
  ulong GetLoop() const;
  ulong GetPreviousLoop() const;
  void Advance(const CStateManagerObject& objects);

private:
  TUniqueId mEntityId;
  ulong mLoops;
  ulong mLoop;
  ulong mIndex;
  bool mHadComponent;
};
CHECK_SIZEOF(CEntityComponentsHelper, 0x28);
