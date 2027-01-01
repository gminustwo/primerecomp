#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"

CPFAreaLinkOpenList::CPFAreaLinkOpenList() : mIds(TAllocator(mMemory)) { Clear(); }

void CPFAreaLinkOpenList::Clear() {
  mLink.mData.mOpenNext = &mLink;
  mLink.mData.mOpenPrevious = &mLink;
  mIds.clear();
}

void CPFAreaLinkOpenList::Push(CPFAreaLink* link) {
  if (uint(mIds.size()) < 128) {
    mIds.insert(link->mId);
  }
  CPFAreaLink* at = mLink.mData.mOpenNext;
  while (at != &mLink && link->mData.mCost > at->mData.mCost) {
    at = at->mData.mOpenNext;
  }
  at->mData.mOpenPrevious->mData.mOpenNext = link;
  link->mData.mOpenPrevious = at->mData.mOpenPrevious;
  at->mData.mOpenPrevious = link;
  link->mData.mOpenNext = at;
}

CPFAreaLink* CPFAreaLinkOpenList::Pop() {
  CPFAreaLink* const link = mLink.mData.mOpenNext;
  if (link == &mLink) {
    return nullptr;
  }
  Pop(link);
  return link;
}

void CPFAreaLinkOpenList::Pop(CPFAreaLink* link) {
  mIds.erase(link->mId);
  link->mData.mOpenNext->mData.mOpenPrevious = link->mData.mOpenPrevious;
  link->mData.mOpenPrevious->mData.mOpenNext = link->mData.mOpenNext;
  link->mData.mOpenPrevious = nullptr;
  link->mData.mOpenNext = nullptr;
}

bool CPFAreaLinkOpenList::Test(const CPFAreaLink* link) { return mIds.find(link->mId) != mIds.end(); }
