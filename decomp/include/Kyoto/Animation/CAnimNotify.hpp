#pragma once

#include "types.h"

class CStateManager;

// What CChar::UseSharedNotifyData returns: set once, for all of a character's notifications.
struct SSharedNotifyData { // the names are guesses
  void* x0_;
  CStateManager* mStateManager;
  int x10_;
};
CHECK_SIZEOF(SSharedNotifyData, 0x18);

// An event of an animation, for whoever listens. The names of the fields are guesses.
class CSignalNotifyBase {
public:
  inline CSignalNotifyBase(SSharedNotifyData* shared) : mShared(shared) {}

  inline CStateManager* GetStateManager() const { return mShared->mStateManager; }
  inline const SSharedNotifyData* GetShared() const { return mShared; }

protected:
  SSharedNotifyData* mShared;
};

// For the game's own code.
class CAnimUserNotify : public CSignalNotifyBase {
public:
  inline CAnimUserNotify(SSharedNotifyData* shared, int value, int type, int node, int x14)
  : CSignalNotifyBase(shared), mValue(value), mType(type), mNode(node), x14_(x14) {}

  inline int GetValue() const { return mValue; }
  inline int GetType() const { return mType; }
  inline int GetNode() const { return mNode; }
  inline uint GetNameCRC() const { return uint(x14_); } // of the events that have one; a guess

private:
  int mValue;
  int mType;
  int mNode; // of the skeleton
  int x14_;
};
CHECK_SIZEOF(CAnimUserNotify, 0x18);

// For scripts.
class CAnimScriptNotify : public CSignalNotifyBase {
public:
  inline CAnimScriptNotify(SSharedNotifyData* shared, uint type, uint value, uint x10, uint x14)
  : CSignalNotifyBase(shared), mType(type), mValue(value), x10_(x10), x14_(x14) {}

  inline uint GetType() const { return mType; }
  inline uint GetValue() const { return mValue; }

private:
  uint mType;  // 0 to 2, one script event each; the name is a guess
  uint mValue; // a name's hash
  uint x10_;
  uint x14_;
};
CHECK_SIZEOF(CAnimScriptNotify, 0x18);

typedef void (*FAnimUserNotify)(void* data, const CAnimUserNotify& notify); // guess
typedef void (*FAnimScriptNotify)(void* data, const CAnimScriptNotify& notify);
