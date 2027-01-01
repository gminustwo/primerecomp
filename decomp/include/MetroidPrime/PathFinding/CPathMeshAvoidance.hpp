#pragma once

#include "rstl/reserved_vector.hpp"
#include "types.h"

class CPathFindGOC;
class CPFArea;
class CPFRegion;

// Marks some regions on a creature's way for itself, so that others with the same bits go somewhere else: the last free one, and
// those it has to jump to or to clear.
class CPathMeshAvoidance {
public:
  CPathMeshAvoidance();
  virtual ~CPathMeshAvoidance();

  void RemovePathMeshAvoidanceToken(CPathFindGOC& pathFind);
  void InsertPathMeshAvoidanceToken(CPathFindGOC& pathFind);

private:
  struct SToken { // the name is a guess
    int mArea;
    int mRegion;
    uint mFlags;
  };

  // The game inlines these; the names are guesses.
  inline void Insert(int area, CPFRegion& region, uint flags);

  rstl::reserved_vector< SToken, 10 > mTokens;
};
CHECK_SIZEOF(CPathMeshAvoidance, 0x88);
