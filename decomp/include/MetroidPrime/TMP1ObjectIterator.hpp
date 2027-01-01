#pragma once

#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "types.h"

// Goes through one of the GameCube game's object lists in all areas. The next object is looked up before one is given
// out, which may leave the list. The name is a guess; the game inlines it.
template < typename List >
class TMP1ObjectIterator {
public:
  inline explicit TMP1ObjectIterator(const TGameObjectSmallLists& lists)
  : mList(lists.begin()), mEnd(lists.end()), mNext(nullptr) {
    FindList();
  }

  // Null after the last.
  inline IMP1EntityBaseGOC* Next() {
    IMP1EntityBaseGOC* const current = mNext;
    if (current != nullptr) {
      mNext = List::TObjects::next(*current);
      if (mNext == nullptr) {
        ++mList;
        FindList();
      }
    }
    return current;
  }

private:
  inline void FindList() {
    for (; mList != mEnd; ++mList) {
      if (const List* list = static_cast< const List* >(mList->get())) {
        mNext = list->GetObjects().first();
        if (mNext != nullptr) {
          return;
        }
      }
    }
  }

  TGameObjectSmallLists::const_iterator mList;
  TGameObjectSmallLists::const_iterator mEnd;
  IMP1EntityBaseGOC* mNext;
};
