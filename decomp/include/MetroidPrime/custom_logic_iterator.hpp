#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityComponentsHelper.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "rstl/iterator.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// Iterators over what a component's links or connections lead to. The range knows how to get to the next one, and keeps
// in the state where it is. The names of the fields are guesses.
template < typename T >
struct custom_logic_iterator_state {
  inline custom_logic_iterator_state() : mValue(uint(-1)) {}

  rstl::optional_object< CUniqueIdEnumerator > mIds;
  rstl::optional_object< CEntityComponentsHelper > mComponents;
  T mValue;
};
CHECK_SIZEOF(custom_logic_iterator_state< TUniqueId >, 0x5c);

template < typename T, typename Container, typename Range >
class custom_logic_iterator {
public:
  typedef typename Container::value_type item_type;
  typedef typename Container::const_iterator item_iterator;

  inline custom_logic_iterator(item_iterator first, item_iterator last, Range* range)
  : mCurrent(first), mEnd(last), mRange(range) {
    mRange->next_item(mCurrent, mEnd, mState);
  }

  inline const T& operator*() const { return mState.mValue; }
  inline custom_logic_iterator& operator++() {
    mRange->next_item(mCurrent, mEnd, mState);
    return *this;
  }
  // Only good for finding the end.
  inline bool operator==(const custom_logic_iterator&) const { return mCurrent == mEnd; }
  inline bool operator!=(const custom_logic_iterator&) const { return mCurrent != mEnd; }
  inline bool at_end() const { return mCurrent == mEnd; }
  inline const item_type& item() const { return *mCurrent; }

private:
  item_iterator mCurrent;
  item_iterator mEnd;
  Range* mRange;
  custom_logic_iterator_state< T > mState;
};

// Gives the link or connection along with the id.
template < typename It, typename Container >
class custom_logic_iterator_wrapper {
public:
  typedef typename Container::value_type item_type;
  struct value { // name is a guess
    rstl::optional_object< item_type > mItem;
    rstl::optional_object< TUniqueId > mId;
  };

  inline custom_logic_iterator_wrapper(const It& current, const It& end) : mCurrent(current), mEnd(end) {
    UpdateValue();
  }

  inline const value& operator*() const { return mValue; }
  inline const value* operator->() const { return &mValue; }
  inline custom_logic_iterator_wrapper& operator++() {
    ++mCurrent;
    UpdateValue();
    return *this;
  }
  inline bool operator!=(const custom_logic_iterator_wrapper&) const { return !mCurrent.at_end(); }

  void UpdateValue() {
    if (!mCurrent.at_end()) {
      value next;
      next.mItem = mCurrent.item();
      next.mId = *mCurrent;
      mValue = next;
    }
  }

private:
  It mCurrent;
  It mEnd;
  value mValue;
};
