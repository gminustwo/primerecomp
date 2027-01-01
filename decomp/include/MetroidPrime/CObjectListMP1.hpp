#pragma once

#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

// The GameCube game's lists of entities by their id. Remastered keeps them in its small lists; of these only
// CAreaObjectListMP1's virtual functions are left, so the fields are the GameCube game's as far as they fit.
class CObjectListMP1 {
public:
  virtual ~CObjectListMP1() {}
  virtual bool IsQualified(const CEntityMP1& entity) { return true; }

  static inline void operator delete(void* ptr) { delete[] static_cast< char* >(ptr); }

private:
  struct SObjectListEntry {
    CEntityMP1* mEntity;
    int mNext;
    int mPrev;
  };

  SObjectListEntry mObjects[0xfffe];
  int mListType;
  int mFirstId;
  int mCount;
};

// What is in one area.
class CAreaObjectListMP1 : public CObjectListMP1 {
public:
  bool IsQualified(const CEntityMP1& entity) override;

private:
  // In the game one of the members has a destructor, though it does nothing. Which one is a guess.
  struct SArea {
    inline ~SArea() {}
    TAreaId mId;
  };

  SArea mArea;
};
