#pragma once

#include "Kyoto/FileSystem/CFSList.hpp"

// Up to a number of nodes, the last used first.
class CFSCache {
public:
  explicit CFSCache(ulong maxCount);

  bool Add(const IFSNode& node); // false when it is full
  bool Find(const IFSNode& node);
  bool FindIf(bool (*predicate)(const IFSNode&, const void*), const void* context);
  bool Remove(const IFSNode& node);
  void RemoveFound(const IFSNode& node);
  void RemoveIf(CFSList& removed, bool (*predicate)(const IFSNode&, const void*),
                const void* context);
  bool IsEmpty();
  IFSNode* Pop(); // the one not used for the longest time

private:
  CFSList mList;
  ulong mMaxCount;
};
CHECK_SIZEOF(CFSCache, 0x20);
