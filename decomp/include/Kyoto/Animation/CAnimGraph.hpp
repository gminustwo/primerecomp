#pragma once

#include "Kyoto/Animation/CAnimFragMem.hpp"
#include "Kyoto/Animation/CNodeIdList.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "types.h"

class CAnimChannel;
class CAnimFragMove;
class CAnimFragNode;
class CAnimParms;
class CAnimStopParms;
class CPASDatabase;
class CChar;
class CCharConstruct;
class CCharInfo;
class CGraphAnim;
class CGraphNode;
struct SAnimFragInfo;

// The part of a CChar with what it plays: channels, each with its graph of nodes. The channels themselves follow it in
// memory. The names of the fields are guesses.
class CAnimGraph {
public:
  CAnimGraph(const CCharConstruct& construct, int channelCount);
  ~CAnimGraph();

  static bool InitConstruct(CCharConstruct& construct);
  static CAnimGraph* New(CCharConstruct& construct);
  void ConstructChannels(const CCharInfo& info);
  void InitCharacter(CChar& chr);
  void Reset(CChar& chr);

  bool PlayAnim(CChar& chr, const CAnimParms& parms);
  bool StopAnim(CChar& chr, const CAnimStopParms& parms);
  void ActivateChannel(CAnimChannel* channel);
  CGraphNode* FindPriorActive(const CAnimChannel* channel);
  void ClearAllChannels(CChar& chr);
  void ClearSecondaryChannels(CChar& chr);

  bool Advance(CChar& chr, float dt);
  CTime32 CalculateAdvanceTime(const CChar& chr, const CTime32& time) const;
  void Simplify(CChar& chr);
  void SetupSolve(CChar& chr);
  void SetupMove();
  void UpdateParams(const CChar& chr);
  void ApplyResults(CChar& chr);
  void SetActiveAnchor(CChar& chr, uint anchor);

  CGraphAnim* GetFirstAnimInst(int animId) const;
  void GenerateNodeIdList() const;
  // Which of these nodes are still there: the states of the others become 0. How many there are, with those that are -1.
  int UpdateAnimRefs(const CChar& chr, int count, const int* ids, uchar* states) const;
  CGraphNode* FindNodeById(int id) const;

  // The game inlines these; the names are guesses.
  inline CGraphNode* GetFirst() const { return reinterpret_cast< CGraphNode* >(mActive); }
  inline CAnimChannel* GetFirstChannel() const { return mActive; }
  inline void SetFirstChannel(CAnimChannel* channel) { mActive = channel; }
  inline int GetChannelCount() const { return mChannelCount; }
  inline CAnimChannel* GetChannel(int channel) const { return mChannels[channel]; }
  inline float GetRate() const { return mRate; }
  inline void SetRate(float rate) { mRate = rate; }
  inline bool IsPaused() const { return mPaused; }
  inline void SetPaused(bool paused) { mPaused = paused; }
  inline uint GetFragCount() const { return mFragCount; }
  inline const SAnimFragInfo* GetFragInfos() const { return mFragInfos; }
  inline uint GetFirstMaskedFrag() const { return mFirstMaskedFrag; }
  inline CAnimFragMem& SolveMem() { return mSolveMem; }
  inline CAnimFragMem& MoveMem() { return mMoveMem; }
  inline CAnimFragMove* GetMove() const { return mMove; }
  inline const CPASDatabase* GetParamDatabase() const { return mParamDatabase; }
  inline void SetParamDatabase(const CPASDatabase* database) { mParamDatabase = database; }

private:
  CAnimChannel* mActive; // a list, by priority
  CAnimFragMove* mMove;
  CAnimFragNode* mSolve;
  float mRate;
  uchar mFragCount;
  bool mPaused;
  ushort mFirstMaskedFrag; // the fragments from here on may have only some of their values
  const SAnimFragInfo* mFragInfos;
  int mChannelCount;
  CAnimChannel** mChannels; // right behind
  CAnimFragMem mSolveMem;
  CAnimFragMem mMoveMem;
  const CPASDatabase* mParamDatabase;
  mutable CNodeIdList mNodeIds;
};
CHECK_SIZEOF(CAnimGraph, 0x78);
