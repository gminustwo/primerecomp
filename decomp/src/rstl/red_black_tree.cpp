#include "rstl/red_black_tree.hpp"

namespace {

// What every tree's nodes begin with, whatever they hold.
struct SNode {
  inline bool IsRed() const { return mColor == rstl::kNC_Red; }

  SNode* mLeft;
  SNode* mRight;
  SNode* mParent;
  rstl::node_color mColor;
};

struct SHeader {
  SNode* mLeftmost;
  SNode* mRightmost;
  SNode* mRoot;
};

inline bool IsRed(const SNode* node) { return node != nullptr && node->IsRed(); }

// Puts another node, which may be missing, in a node's place under its parent.
inline void Replace(SHeader* header, SNode* node, SNode* with) {
  if (header->mRoot == node) {
    header->mRoot = with;
  } else if (node->mParent->mLeft == node) {
    node->mParent->mLeft = with;
  } else {
    node->mParent->mRight = with;
  }
}

// The right one comes up and the node goes down to its left.
inline void RotateLeft(SHeader* header, SNode* node) {
  SNode* up = node->mRight;
  SNode* between = up->mLeft;
  if (node->mParent == nullptr) {
    header->mRoot = up;
    up->mParent = nullptr;
  } else {
    if (node->mParent->mLeft == node) {
      node->mParent->mLeft = up;
    } else {
      node->mParent->mRight = up;
    }
    up->mParent = node->mParent;
  }
  node->mParent = up;
  up->mLeft = node;
  if (between != nullptr) {
    between->mParent = node;
  }
  node->mRight = between;
}

inline void RotateRight(SHeader* header, SNode* node) {
  SNode* up = node->mLeft;
  SNode* between = up->mRight;
  if (node->mParent == nullptr) {
    header->mRoot = up;
    up->mParent = nullptr;
  } else {
    if (node->mParent->mLeft == node) {
      node->mParent->mLeft = up;
    } else {
      node->mParent->mRight = up;
    }
    up->mParent = node->mParent;
  }
  node->mParent = up;
  up->mRight = node;
  if (between != nullptr) {
    between->mParent = node;
  }
  node->mLeft = between;
}

} // namespace

namespace rstl {

// After a red node was added: no red one may lie under another.
void rbtree_rebalance(void* header, void* added) {
  SHeader* tree = static_cast< SHeader* >(header);
  SNode* node = static_cast< SNode* >(added);

  while (IsRed(node->mParent)) {
    SNode* above = node->mParent->mParent;
    if (node->mParent == above->mLeft) {
      if (IsRed(above->mRight)) {
        node->mParent->mColor = kNC_Black;
        above->mRight->mColor = kNC_Black;
        above->mColor = kNC_Red;
        node = above;
        continue;
      }
      if (node == node->mParent->mRight) {
        node = node->mParent;
        RotateLeft(tree, node);
      }
      node->mParent->mColor = kNC_Black;
      node->mParent->mParent->mColor = kNC_Red;
      RotateRight(tree, node->mParent->mParent);
    } else {
      if (IsRed(above->mLeft)) {
        node->mParent->mColor = kNC_Black;
        above->mLeft->mColor = kNC_Black;
        above->mColor = kNC_Red;
        node = above;
        continue;
      }
      if (node == node->mParent->mLeft) {
        node = node->mParent;
        RotateRight(tree, node);
      }
      node->mParent->mColor = kNC_Black;
      node->mParent->mParent->mColor = kNC_Red;
      RotateLeft(tree, node->mParent->mParent);
    }
  }
  tree->mRoot->mColor = kNC_Black;
}

// Takes a node out of the tree, and gives it back to be freed.
void* rbtree_rebalance_for_erase(void* header, void* erased) {
  SHeader* tree = static_cast< SHeader* >(header);
  SNode* node = static_cast< SNode* >(erased);

  // With two below it, the next one in order takes its place.
  SNode* next = node;
  SNode* with; // what moves up in the place that becomes free
  if (node->mLeft == nullptr) {
    with = node->mRight;
  } else if (node->mRight == nullptr) {
    with = node->mLeft;
  } else {
    next = node->mRight;
    while (next->mLeft != nullptr) {
      next = next->mLeft;
    }
    with = next->mRight;
  }

  SNode* parent; // of that place
  if (next != node) {
    node->mLeft->mParent = next;
    next->mLeft = node->mLeft;
    if (next == node->mRight) {
      parent = next;
    } else {
      parent = next->mParent;
      if (with != nullptr) {
        with->mParent = parent;
      }
      next->mParent->mLeft = with;
      next->mRight = node->mRight;
      node->mRight->mParent = next;
    }
    Replace(tree, node, next);
    next->mParent = node->mParent;
    const node_color color = next->mColor;
    next->mColor = node->mColor;
    node->mColor = color;
  } else {
    parent = node->mParent;
    if (with != nullptr) {
      with->mParent = parent;
    }
    Replace(tree, node, with);
    if (tree->mLeftmost == node) {
      if (node->mRight == nullptr) {
        tree->mLeftmost = node->mParent;
      } else {
        SNode* first = with;
        while (first != nullptr && first->mLeft != nullptr) {
          first = first->mLeft;
        }
        tree->mLeftmost = first;
      }
    }
    if (tree->mRightmost == node) {
      if (node->mLeft == nullptr) {
        tree->mRightmost = node->mParent;
      } else {
        SNode* last = with;
        while (last != nullptr && last->mRight != nullptr) {
          last = last->mRight;
        }
        tree->mRightmost = last;
      }
    }
  }

  // Without a black node, the ways through that place are one short.
  if (!node->IsRed()) {
    while (with != tree->mRoot && !IsRed(with)) {
      if (with == parent->mLeft) {
        SNode* other = parent->mRight;
        if (other->IsRed()) {
          other->mColor = kNC_Black;
          parent->mColor = kNC_Red;
          RotateLeft(tree, parent);
          other = parent->mRight;
        }
        if (!IsRed(other->mLeft) && !IsRed(other->mRight)) {
          other->mColor = kNC_Red;
          with = parent;
          parent = parent->mParent;
          continue;
        }
        if (!IsRed(other->mRight)) {
          if (other->mLeft != nullptr) {
            other->mLeft->mColor = kNC_Black;
          }
          other->mColor = kNC_Red;
          RotateRight(tree, other);
          other = parent->mRight;
        }
        other->mColor = parent->mColor;
        parent->mColor = kNC_Black;
        if (other->mRight != nullptr) {
          other->mRight->mColor = kNC_Black;
        }
        RotateLeft(tree, parent);
      } else {
        SNode* other = parent->mLeft;
        if (other->IsRed()) {
          other->mColor = kNC_Black;
          parent->mColor = kNC_Red;
          RotateRight(tree, parent);
          other = parent->mLeft;
        }
        if (!IsRed(other->mRight) && !IsRed(other->mLeft)) {
          other->mColor = kNC_Red;
          with = parent;
          parent = parent->mParent;
          continue;
        }
        if (!IsRed(other->mLeft)) {
          if (other->mRight != nullptr) {
            other->mRight->mColor = kNC_Black;
          }
          other->mColor = kNC_Red;
          RotateLeft(tree, other);
          other = parent->mLeft;
        }
        other->mColor = parent->mColor;
        parent->mColor = kNC_Black;
        if (other->mLeft != nullptr) {
          other->mLeft->mColor = kNC_Black;
        }
        RotateRight(tree, parent);
      }
      break;
    }
    if (with != nullptr) {
      with->mColor = kNC_Black;
    }
  }
  return node;
}

// The next one in order; the first without a node.
void* rbtree_traverse_forward(const void* header, void* node) {
  SNode* at = static_cast< SNode* >(node);
  if (at == nullptr) {
    return static_cast< const SHeader* >(header)->mLeftmost;
  }
  if (at->mRight != nullptr) {
    at = at->mRight;
    while (at->mLeft != nullptr) {
      at = at->mLeft;
    }
    return at;
  }
  while (at->mParent != nullptr && at->mParent->mRight == at) {
    at = at->mParent;
  }
  return at->mParent;
}

// The one before it in order; the last without a node.
void* rbtree_traverse_backward(const void* header, void* node) {
  SNode* at = static_cast< SNode* >(node);
  if (at == nullptr) {
    return static_cast< const SHeader* >(header)->mRightmost;
  }
  if (at->mLeft != nullptr) {
    at = at->mLeft;
    while (at->mRight != nullptr) {
      at = at->mRight;
    }
    return at;
  }
  while (at->mParent != nullptr && at->mParent->mLeft == at) {
    at = at->mParent;
  }
  return at->mParent;
}

} // namespace rstl
