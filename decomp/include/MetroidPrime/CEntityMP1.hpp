#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "types.h"

enum EScriptObjectType : int { kSOT_Unknown = 0xffff };

class CGameArea;
class CStateManager;
class IMP1EntityBaseGOC;

extern const TUniqueId kInvalidUniqueId;
extern const TAreaId kInvalidAreaUniqueId;

// Which of the connected objects counts.
class CValidEntityPredicate {
public:
  virtual ~CValidEntityPredicate() {}
  virtual bool operator()(const CStateManager& mgr, TUniqueId id) const = 0;
};

// What an entity is made from. The GameCube game's had the area, the connections and the ids:
// those come from the component now.
class CEntityInfoMP1 {
public:
  CEntityInfoMP1(IMP1EntityBaseGOC* owner, EScriptObjectType type); // the type isn't kept
  inline IMP1EntityBaseGOC* GetOwner() const { return mOwner; }

private:
  IMP1EntityBaseGOC* mOwner;
};

// The base of everything the GameCube game's scripts can place in a level.
class CEntityMP1 {
public:
  CEntityMP1(const CEntityInfoMP1& info);
  virtual ~CEntityMP1();
  virtual void* TypesMatch(int type) const;
  virtual void Think(float dt, CStateManager& mgr);
  virtual void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr);
  virtual void SetActive(bool active);
  virtual void SetOwnerGOC(IMP1EntityBaseGOC& owner);
  virtual void OnAreaIdChanged(CStateManager& mgr, TAreaId area);

  void SendScriptMsgs(EScriptObjectState state, CStateManager& mgr, EScriptObjectMessage msg);
  void SendActive(CStateManager& mgr, bool active);
  TAreaId GetAreaIdForPersistence() const;
  TUniqueId CheckConnectedObject_if(const CStateManager& mgr, EScriptObjectState state,
                                    EScriptObjectMessage msg,
                                    const CValidEntityPredicate& predicate) const;
  const SConnectionList& GetConnectionList() const;
  NScriptMsg::EScriptAction __TranslateScriptMessageToAction_SELF(EScriptObjectMessage msg,
                                                                  bool b) const;
  EScriptObjectMessage __TranslateScriptActionToMessage_SELF(NScriptMsg::EScriptAction action,
                                                             bool b) const;
  NScriptMsg::EScriptEvent TranslateScriptStateToEvent(EScriptObjectState state, bool force) const;
  EScriptObjectState TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const;
  bool IsMP1Connection(const CStateManager& mgr, const SConnection& connection,
                       EScriptObjectState state, EScriptObjectMessage msg, bool force) const;
  bool IsMP1State(const SConnection& connection, EScriptObjectState state, bool force) const;
  CGameArea* Area();
  const CGameArea* GetArea() const;

  inline TUniqueId GetUniqueId() const { return mUniqueId; }
  inline TAreaId GetAreaId() const { return mAreaId; }
  inline void SetAreaId(TAreaId area) { mAreaId = area; }
  inline bool GetActive() const { return mActive; }
  inline bool IsInGraveyard() const { return mInGraveyard; }
  inline void SetIsInGraveyard(bool in) { mInGraveyard = in; }
  inline IMP1EntityBaseGOC* GetOwnerGOC() const { return mOwner; }

protected:
  IMP1EntityBaseGOC* mOwner;
  TUniqueId mUniqueId;
  TAreaId mAreaId;
  bool mActive : 1;
  bool mInGraveyard : 1; // as in the GameCube game: messages to it are dropped
  bool mNotInArea : 1;
};
CHECK_SIZEOF(CEntityMP1, 0x20);
