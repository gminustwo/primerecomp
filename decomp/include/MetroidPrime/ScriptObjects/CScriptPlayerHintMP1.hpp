#pragma once

#include "MetroidPrime/CActorMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Changes the player's controls and what the morph ball may do, as long as somebody asks for it.
class CScriptPlayerHintMP1 : public CActorMP1 {
public:
  CScriptPlayerHintMP1(const CEntityInfoMP1& info, const CTransform4f& xf, int priority,
                       uint overrideFlags);
  ~CScriptPlayerHintMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  TUniqueId GetSenderId() const;
  void ClearSenders();
  void AddSender(TUniqueId id);
  void RemoveSender(TUniqueId id, CStateManager& mgr);

  // The flags' meanings are the GameCube game's.
  inline int GetPriority() const { return mPriority; }
  inline uint GetOverrideFlags() const { return mOverrideFlags; }
  inline TUniqueId GetActorId() const { return mActorId; }
  inline uint GetSenderCount() const { return mSenders.size(); }
  inline bool GetDeactivated() const { return mDeactivated; }
  inline void SetDeactivated() { mDeactivated = true; }

private:
  rstl::reserved_vector< TUniqueId, 8 > mSenders;
  bool mDeactivated;
  int mPriority;
  uint mOverrideFlags;
  TUniqueId mActorId;

  friend struct SScriptPlayerHintMP1Layout;
};
CHECK_SIZEOF(CScriptPlayerHintMP1, 0x240);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptPlayerHintMP1Layout {
  CHECK_OFFSETOF(CScriptPlayerHintMP1, mSenders, 0x1e8);
  CHECK_OFFSETOF(CScriptPlayerHintMP1, mActorId, 0x218);
};
#pragma clang diagnostic pop
