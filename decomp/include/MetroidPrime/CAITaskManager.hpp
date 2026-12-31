#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;

enum EAITaskType : int { // the names of the values are guesses
  kAITT_PathFindArea = 0, // which area it is in, and how long it has been off the mesh
  kAITT_HeightOfFloor = 2,
  kAITT_FindBestTarget = 5,
  kAITT_UpdateTargetIsTargetable = 6,
  kAITT_UpdateCoverPoint = 8,
  kAITT_FindCoverPoint = 9,
  kAITT_Max = 10
};

enum EAITaskScheduling : int { kAITS_Soon, kAITS_Later }; // the names of the values are guesses

// The frame in which a creature may do something that takes long. The names of the fields are guesses.
class CAITaskRequest {
public:
  CAITaskRequest(TUniqueId owner, EAITaskType type, uint frame, uint requestedIn);

  bool TryExecute(const CStateManager& mgr) const; // whether its frame has come
  bool IsExpired(const CStateManager& mgr) const;

  // The names are guesses.
  inline int GetId() const { return mId; }
  inline EAITaskType GetType() const { return mType; }
  inline uint GetFrame() const { return mFrame; }
  inline uint GetFrameRequestedIn() const { return mFrameRequestedIn; }
  inline void SetFrame(uint frame) { mFrame = frame; }

private:
  int mId;
  EAITaskType mType;
  uint mFrameRequestedIn;
  uint mFrame;
  TUniqueId mOwner;
};
CHECK_SIZEOF(CAITaskRequest, 0x14);

// Spreads such tasks over the frames, each kind on its own.
class CAITaskManager {
public:
  typedef rstl::vector< CAITaskRequest > TRequests; // the name is a guess

  CAITaskManager();

  CAITaskRequest RequestImmediate(TUniqueId owner, CStateManager& mgr, EAITaskType type);
  // The frame with the fewest tasks between the shortest and the longest time from now, in seconds.
  CAITaskRequest RequestTimeRange(TUniqueId owner, CStateManager& mgr, EAITaskType type, float shortest,
                                  float longest);
  // Only every so many frames.
  CAITaskRequest RequestTimeRange(TUniqueId owner, CStateManager& mgr, EAITaskType type, float shortest,
                                  float longest, uint interval);
  void UpdateRequestToUseNextAvailableFrame(CStateManager& mgr, EAITaskType type, CAITaskRequest& request);
  void CancelRequest(const CAITaskRequest& request);
  void CleanupExpiredRequests(const CStateManager& mgr);

private:
  // From there on, as they are sorted; gives the first one after that frame.
  TRequests::iterator GetNumScheduledTasks(uint frame, const TRequests& requests, TRequests::iterator from,
                                           uint& count) const;

  static const int skMostRequests = 32; // of one kind; the name is a guess

  TRequests mRequests[kAITT_Max];
};
CHECK_SIZEOF(CAITaskManager, 0xa0);
