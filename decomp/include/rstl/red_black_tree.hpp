#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/new.hpp"
#include "rstl/pair.hpp"
#include "rstl/parameter.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

enum node_color { kNC_Black, kNC_Red };

void rbtree_rebalance(void* header, void* node);
void* rbtree_rebalance_for_erase(void* header, void* node);
void* rbtree_traverse_forward(const void* header, void* node);
void* rbtree_traverse_backward(const void* header, void* node);

template < typename T, typename P, bool IsMulti, typename S = select1st< P >,
           typename Cmp = less< T >, typename Alloc = rmemory_allocator >
class red_black_tree {
public:
  // The value isn't aligned: one with pointers lies at 0x1c.
  struct node {
    template < typename I >
    inline node(node* left, node* right, node* parent, node_color color, I&& value)
    : mLeft(left), mRight(right), mParent(parent), mColor(color) {
      ::new (static_cast< void* >(mValue)) P(static_cast< I&& >(value));
    }
    inline ~node() { get_value()->~P(); }

    inline P* get_value() { return reinterpret_cast< P* >(mValue); }
    inline const P* get_value() const { return reinterpret_cast< const P* >(mValue); }

    node* mLeft;
    node* mRight;
    node* mParent;
    node_color mColor;
    alignas(4) uchar mValue[sizeof(P)];
  };
  struct header {
    inline header() : mLeftmost(nullptr), mRightmost(nullptr), mRoot(nullptr) {}
    inline header(const header&) = default;
    inline header(header&& other)
    : mLeftmost(other.mLeftmost), mRightmost(other.mRightmost), mRoot(other.mRoot) {
      other.mLeftmost = other.mRightmost = other.mRoot = nullptr;
    }
    inline header& operator=(const header&) = default;

    node* mLeftmost;
    node* mRightmost;
    node* mRoot;
  };

  struct const_iterator {
    inline const_iterator(node* node, const header* header) : mNode(node), mHeader(header) {}

    inline const P* operator->() const { return mNode->get_value(); }
    inline const P& operator*() const { return *mNode->get_value(); }
    inline bool operator==(const const_iterator& other) const {
      return mNode == other.mNode && mHeader == other.mHeader;
    }
    inline bool operator!=(const const_iterator& other) const { return !(*this == other); }
    inline const_iterator& operator++() {
      mNode = static_cast< node* >(rbtree_traverse_forward(mHeader, mNode));
      return *this;
    }
    // From the end to the last one.
    inline const_iterator& operator--() {
      mNode = static_cast< node* >(rbtree_traverse_backward(mHeader, mNode));
      return *this;
    }

    node* mNode;
    const header* mHeader;
  };
  struct iterator : public const_iterator {
    inline iterator(node* node, const header* header) : const_iterator(node, header) {}

    inline P* operator->() const { return this->mNode->get_value(); }
    inline P& operator*() const { return *this->mNode->get_value(); }
    inline iterator& operator++() {
      const_iterator::operator++();
      return *this;
    }
  };

  // Where an item belongs, or already is. The names of the fields and values are guesses.
  class CInsertLocation {
  public:
    enum EKind { kK_Root, kK_Found, kK_Left, kK_Right };

    inline CInsertLocation(node* node, const header* header, EKind kind) : mNode(node), mHeader(header), mKind(kind) {}

    node* mNode;
    const header* mHeader;
    EKind mKind;
  };

  inline red_black_tree() : mCount(0) {}
  inline explicit red_black_tree(const Alloc& alloc) : mAlloc(alloc), mCount(0) {}
  inline red_black_tree(const red_black_tree& other) : mAlloc(other.mAlloc), mCount(other.mCount) {
    set_root(copy_from(other.mHeader.mRoot));
  }
  // The compiler's own in the game: all in front of the header in one piece. The count stays in the other one.
  inline red_black_tree(red_black_tree&& other) : mHeader(static_cast< header&& >(other.mHeader)) {
    __builtin_memcpy(static_cast< void* >(this), &other, __builtin_offsetof(red_black_tree, mHeader));
  }
  inline red_black_tree& operator=(const red_black_tree& other) {
    if (this != &other) {
      clear();
      set_root(copy_from(other.mHeader.mRoot));
      mCount = other.mCount;
    }
    return *this;
  }
  inline red_black_tree& operator=(red_black_tree&& other) {
    clear();
    mCount = other.mCount;
    mHeader = other.mHeader;
    other.mHeader = header(); // but not its count
    return *this;
  }
  inline ~red_black_tree() { clear(); }

  template < typename I >
  const pair< iterator, bool > insert_into(node* start, I&& item);
  inline pair< iterator, bool > insert(const P& item) { return insert_into(mHeader.mRoot, item); }
  // The name is a guess: takes what it is given.
  inline pair< iterator, bool > insert_moved(P&& item) { return insert_into(mHeader.mRoot, static_cast< P&& >(item)); }
  // Puts an item where find_insert_location has found its place.
  template < typename I >
  iterator insert_at_location(const CInsertLocation& location, I&& item);
  inline CInsertLocation find_insert_location(const T& key) const {
    node* at = mHeader.mRoot;
    if (at == nullptr) {
      return CInsertLocation(nullptr, &mHeader, CInsertLocation::kK_Root);
    }
    while (true) {
      if (mCmp(key, S()(*at->get_value()))) {
        if (at->mLeft == nullptr) {
          return CInsertLocation(at, &mHeader, CInsertLocation::kK_Left);
        }
        at = at->mLeft;
      } else if (mCmp(S()(*at->get_value()), key)) {
        if (at->mRight == nullptr) {
          return CInsertLocation(at, &mHeader, CInsertLocation::kK_Right);
        }
        at = at->mRight;
      } else {
        return CInsertLocation(at, &mHeader, CInsertLocation::kK_Found);
      }
    }
  }
  // Adds what a stream holds: a count, then the items.
  void insert(CInputStream& in);
  inline void PutTo(COutputStream& out) const {
    out.WriteInt32(mCount);
    for (const_iterator it = begin(); it != end(); ++it) {
      coutput_stream_helper(*it, out);
    }
  }

  inline iterator begin() { return iterator(mHeader.mLeftmost, &mHeader); }
  inline iterator end() { return iterator(nullptr, &mHeader); }
  inline const_iterator begin() const { return const_iterator(mHeader.mLeftmost, &mHeader); }
  inline const_iterator end() const { return const_iterator(nullptr, &mHeader); }
  inline iterator find(const T& key) { return iterator(find_node(key), &mHeader); }
  inline const_iterator find(const T& key) const { return const_iterator(find_node(key), &mHeader); }
  inline int size() const { return mCount; }

  // The first with this key or a later one, and the first with a later one.
  inline iterator lower_bound(const T& key) { return iterator(lower_node(key), &mHeader); }
  inline const_iterator lower_bound(const T& key) const { return const_iterator(lower_node(key), &mHeader); }
  inline iterator upper_bound(const T& key) { return iterator(upper_node(key), &mHeader); }
  inline const_iterator upper_bound(const T& key) const { return const_iterator(upper_node(key), &mHeader); }
  inline void erase(const iterator& at) {
    node* gone = static_cast< node* >(rbtree_rebalance_for_erase(&mHeader, at.mNode));
    gone->~node();
    mAlloc.deallocate(gone);
    --mCount;
  }
  // All with this key; returns how many there were.
  ulong erase(typename value_parameter< T >::type key);

  inline void clear() {
    if (mHeader.mRoot != nullptr) {
      free_node_and_sub_nodes(mHeader.mRoot);
    }
    mHeader.mRoot = nullptr;
    mHeader.mLeftmost = nullptr;
    mHeader.mRightmost = nullptr;
    mCount = 0;
  }

private:
  inline node* lower_node(const T& key) const {
    node* found = nullptr;
    for (node* at = mHeader.mRoot; at != nullptr;) {
      if (!mCmp(S()(*at->get_value()), key)) {
        found = at;
        at = at->mLeft;
      } else {
        at = at->mRight;
      }
    }
    return found;
  }
  inline node* upper_node(const T& key) const {
    node* found = nullptr;
    for (node* at = mHeader.mRoot; at != nullptr;) {
      if (mCmp(key, S()(*at->get_value()))) {
        found = at;
        at = at->mLeft;
      } else {
        at = at->mRight;
      }
    }
    return found;
  }
  inline node* find_node(const T& key) const {
    node* at = mHeader.mRoot;
    node* found = nullptr;
    while (at != nullptr) {
      if (!Cmp()(S()(*at->get_value()), key)) {
        found = at;
        at = at->mLeft;
      } else {
        at = at->mRight;
      }
    }
    if (found == nullptr || Cmp()(key, S()(*found->get_value()))) {
      return nullptr;
    }
    return found;
  }

  template < typename I >
  inline node* create_node(node* parent, node_color color, I&& value) {
    node* result;
    mAlloc.allocate(result, 1);
    ::new (static_cast< void* >(result))
        node(nullptr, nullptr, parent, color, static_cast< I&& >(value));
    return result;
  }

  node* copy_from(node* from);
  inline void set_root(node* root) {
    mHeader.mRoot = root;
    mHeader.mLeftmost = root;
    mHeader.mRightmost = root;
    if (root != nullptr) {
      while (mHeader.mLeftmost->mLeft != nullptr) {
        mHeader.mLeftmost = mHeader.mLeftmost->mLeft;
      }
      while (mHeader.mRightmost->mRight != nullptr) {
        mHeader.mRightmost = mHeader.mRightmost->mRight;
      }
    }
  }

  void free_node_and_sub_nodes(node* n) {
    if (n->mLeft != nullptr) {
      free_node_and_sub_nodes(n->mLeft);
    }
    if (n->mRight != nullptr) {
      free_node_and_sub_nodes(n->mRight);
    }
    n->~node();
    mAlloc.deallocate(n);
  }

  // The functors have no data, but take up four bytes with the allocator, which mostly has none either.
  Alloc mAlloc;
  S mSelector;
  Cmp mCmp;
  int mCount;
  header mHeader;
};

template < typename T, typename P, bool IsMulti, typename S, typename Cmp, typename Alloc >
template < typename I >
const pair< typename red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::iterator, bool >
red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::insert_into(node* start, I&& item) {
  if (start == nullptr) {
    mHeader.mLeftmost = create_node(nullptr, kNC_Black, static_cast< I&& >(item));
    ++mCount;
    mHeader.mRightmost = mHeader.mRoot = mHeader.mLeftmost;
    return pair< iterator, bool >(iterator(mHeader.mRoot, &mHeader), true);
  }

  node* at = start;
  node* made = nullptr;
  while (made == nullptr) {
    const bool before = Cmp()(S()(item), S()(*at->get_value()));
    if (!IsMulti && !before && !Cmp()(S()(*at->get_value()), S()(item))) {
      return pair< iterator, bool >(iterator(at, &mHeader), false);
    }
    if (before) {
      if (at->mLeft == nullptr) {
        made = create_node(at, kNC_Red, static_cast< I&& >(item));
        at->mLeft = made;
        if (at == mHeader.mLeftmost) {
          mHeader.mLeftmost = made;
        }
      } else {
        at = at->mLeft;
      }
    } else {
      if (at->mRight == nullptr) {
        made = create_node(at, kNC_Red, static_cast< I&& >(item));
        at->mRight = made;
        if (at == mHeader.mRightmost) {
          mHeader.mRightmost = made;
        }
      } else {
        at = at->mRight;
      }
    }
  }
  ++mCount;
  rbtree_rebalance(&mHeader, made);
  return pair< iterator, bool >(iterator(made, &mHeader), true);
}

template < typename T, typename P, bool IsMulti, typename S, typename Cmp, typename Alloc >
template < typename I >
typename red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::iterator
red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::insert_at_location(const CInsertLocation& location, I&& item) {
  node* made;
  switch (location.mKind) {
  case CInsertLocation::kK_Root:
    mHeader.mLeftmost = create_node(nullptr, kNC_Black, static_cast< I&& >(item));
    ++mCount;
    mHeader.mRightmost = mHeader.mRoot = mHeader.mLeftmost;
    return iterator(mHeader.mRoot, &mHeader);
  case CInsertLocation::kK_Found:
    *location.mNode->get_value() = static_cast< I&& >(item);
    return iterator(location.mNode, location.mHeader);
  case CInsertLocation::kK_Left:
    made = create_node(location.mNode, kNC_Red, static_cast< I&& >(item));
    location.mNode->mLeft = made;
    if (location.mNode == mHeader.mLeftmost) {
      mHeader.mLeftmost = made;
    }
    break;
  case CInsertLocation::kK_Right:
    made = create_node(location.mNode, kNC_Red, static_cast< I&& >(item));
    location.mNode->mRight = made;
    if (location.mNode == mHeader.mRightmost) {
      mHeader.mRightmost = made;
    }
    break;
  default:
    return end();
  }
  ++mCount;
  rbtree_rebalance(&mHeader, made);
  return iterator(made, &mHeader);
}

template < typename T, typename P, bool IsMulti, typename S, typename Cmp, typename Alloc >
ulong red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::erase(typename value_parameter< T >::type key) {
  iterator first = lower_bound(key);
  const iterator last = upper_bound(key);
  ulong count = 0;
  for (iterator it = first; it != last; ++it) {
    ++count;
  }
  while (first != last) {
    const iterator gone = first;
    ++first;
    iterator next = gone; // the one after it, which nobody asks for
    ++next;
    erase(gone);
  }
  return count;
}

template < typename T, typename P, bool IsMulti, typename S, typename Cmp, typename Alloc >
void red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::insert(CInputStream& in) {
  const int count = in.ReadInt32();
  for (int i = 0; i < count; ++i) {
    insert_into(mHeader.mRoot, in.Get< P >());
  }
}

template < typename T, typename P, bool IsMulti, typename S, typename Cmp, typename Alloc >
typename red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::node*
red_black_tree< T, P, IsMulti, S, Cmp, Alloc >::copy_from(node* from) {
  if (from == nullptr) {
    return nullptr;
  }
  node* const left = copy_from(from->mLeft);
  node* const right = copy_from(from->mRight);
  node* const made = create_node(nullptr, from->mColor, *static_cast< const node* >(from)->get_value());
  made->mLeft = left;
  made->mRight = right;
  if (left != nullptr) {
    left->mParent = made;
  }
  if (right != nullptr) {
    right->mParent = made;
  }
  return made;
}

} // namespace rstl
