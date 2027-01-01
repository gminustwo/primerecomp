#pragma once

#include "rstl/vector.hpp"
#include "types.h"

class CPFArea;

// Told about every area whose path finding data goes.
class IPathFindAreaUnloadedCallback {
public:
  virtual ~IPathFindAreaUnloadedCallback() {}
  virtual void Emit(const CPFArea& area) const = 0;
};

// The path finding data of the areas that are loaded.
class CPFAreaManager {
public:
  CPFAreaManager();

  int AllocateAreaId();
  int AllocateAreaLinkId();
  void AddArea(CPFArea& area);
  void RemoveArea(int area, const IPathFindAreaUnloadedCallback& callback);
  void RemoveAllAreaLinks(CPFArea& area, const IPathFindAreaUnloadedCallback& callback);
  void RemoveAllAreas(const IPathFindAreaUnloadedCallback& callback);
  CPFArea* AreaById(int area); // null when it isn't there
  const CPFArea* GetAreaById(int area) const;
  inline const rstl::vector< CPFArea* >& GetAreas() const { return mAreas; }
  inline CPFArea* FindArea(int area) const; // inlined, in CPFArea.hpp; the name is a guess

private:
  rstl::vector< CPFArea* > mAreas;
  int mNextAreaId;
  int mNextAreaLinkId;
};
CHECK_SIZEOF(CPFAreaManager, 0x18);
