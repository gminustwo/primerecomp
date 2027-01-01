#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/custom_logic_iterator.hpp"
#include "types.h"

class CEntityGOC;
class CStateManager;
class CStateManagerObject;
class CValidConnectionPredicate;

// Whether a generated object's script may reach this one by its editor id: those of one set only reach each other.
bool allow_communication_by_editor_id(const CStateManagerObject& objects, const CEntityGOC& entity, TUniqueId id);

// What a component's links and connections lead to, as ranges. The names of the fields are guesses.
namespace NGOCIter {

typedef rstl::vector< SConnection, SScriptAllocator > TConnections;
typedef custom_logic_iterator_state< TUniqueId > TState;
typedef rstl::const_pointer_iterator< SConnection, rstl::vector< SConnection, SScriptAllocator >, SScriptAllocator >
    TConnectionIterator;
typedef rstl::const_pointer_iterator< SScriptLink, rstl::vector< SScriptLink, SScriptAllocator >, SScriptAllocator >
    TLinkIterator;

// The objects that an event's connections lead to, or only those for one action.
class CConnectedObjectRange {
public:
  typedef TConnections container;
  typedef custom_logic_iterator< TUniqueId, container, CConnectedObjectRange > const_iterator;

  CConnectedObjectRange(const CGameObjectComponent& component, const CStateManagerObject& objects,
                        NScriptMsg::EScriptEvent event, NScriptMsg::EScriptAction action,
                        const CValidConnectionPredicate* predicate);

  void next_item(TConnectionIterator& it, TConnectionIterator end, TState& state);

  inline const container& items() const { return *mConnections; }
  inline const_iterator begin() { return const_iterator(items().begin(), items().end(), this); }
  inline const_iterator end() { return const_iterator(items().end(), items().end(), this); }

private:
  const container* mConnections;
  const CGameObjectComponent* mComponent;
  const CStateManagerObject* mObjects;
  NScriptMsg::EScriptEvent mEvent;
  NScriptMsg::EScriptAction mAction;
  const CValidConnectionPredicate* mPredicate;
};
CHECK_SIZEOF(CConnectedObjectRange, 0x28);

// The objects behind the links of one kind.
class CLinkedObjectRange {
public:
  typedef SScriptLinkList container;
  typedef custom_logic_iterator< TUniqueId, container, CLinkedObjectRange > const_iterator;

  CLinkedObjectRange(const CGameObjectComponent& component, const CStateManagerObject& objects,
                     NScriptMsg::EScriptLink link, const CValidConnectionPredicate* predicate);

  void next_item(TLinkIterator& it, TLinkIterator end, TState& state);

  inline const container& items() const { return *mLinks; }
  inline const_iterator begin() { return const_iterator(items().begin(), items().end(), this); }
  inline const_iterator end() { return const_iterator(items().end(), items().end(), this); }

protected:
  const container* mLinks;
  const CGameObjectComponent* mComponent;
  const CStateManagerObject* mObjects;
  NScriptMsg::EScriptLink mLink;
  const CValidConnectionPredicate* mPredicate;
};
CHECK_SIZEOF(CLinkedObjectRange, 0x28);

// The same, with the object that a proxy stands for in place of the proxy.
class CLinkedRepresentativeObjectRange {
public:
  typedef SScriptLinkList container;
  typedef custom_logic_iterator< TUniqueId, container, CLinkedRepresentativeObjectRange > const_iterator;

  CLinkedRepresentativeObjectRange(const CGameObjectComponent& component, const CStateManager& mgr,
                                   NScriptMsg::EScriptLink link, const CValidConnectionPredicate* predicate);

  void next_item(TLinkIterator& it, TLinkIterator end, TState& state);

  inline const container& items() const { return mRange.items(); }
  inline const_iterator begin() { return const_iterator(items().begin(), items().end(), this); }
  inline const_iterator end() { return const_iterator(items().end(), items().end(), this); }

private:
  const CStateManager* mMgr;
  CLinkedObjectRange mRange;
};
CHECK_SIZEOF(CLinkedRepresentativeObjectRange, 0x30);

// The components of one kind behind the links: linked themselves, or part of a linked object.
class CLinkedComponentRange : public CLinkedObjectRange {
public:
  typedef custom_logic_iterator< TUniqueId, container, CLinkedComponentRange > const_iterator;

  CLinkedComponentRange(const CGameObjectComponent& component, const CStateManagerObject& objects,
                        NScriptMsg::EScriptLink link, EComponentInterfaceType type,
                        const CValidConnectionPredicate* predicate);

  void next_item(TLinkIterator& it, TLinkIterator end, TState& state);

  inline const_iterator begin() { return const_iterator(items().begin(), items().end(), this); }
  inline const_iterator end() { return const_iterator(items().end(), items().end(), this); }

private:
  void next_item_internal(TLinkIterator& it, TLinkIterator end, TState& state);

  EComponentInterfaceType mType;
  const CValidConnectionPredicate* mComponentPredicate;
};
CHECK_SIZEOF(CLinkedComponentRange, 0x38);

// Components of several kinds. From an object come first all of the first kind, then of the second, and so on.
class CLinkedComponentsPrioritizedRange : public CLinkedObjectRange {
public:
  typedef custom_logic_iterator< TUniqueId, container, CLinkedComponentsPrioritizedRange > const_iterator;

  CLinkedComponentsPrioritizedRange(const CGameObjectComponent& component, const CStateManagerObject& objects,
                                    NScriptMsg::EScriptLink link,
                                    const rstl::vector< EComponentInterfaceType >& types);

  void next_item(TLinkIterator& it, TLinkIterator end, TState& state);

  inline const_iterator begin() { return const_iterator(items().begin(), items().end(), this); }
  inline const_iterator end() { return const_iterator(items().end(), items().end(), this); }

private:
  void next_item_internal(TLinkIterator& it, TLinkIterator end, TState& state);

  const rstl::vector< EComponentInterfaceType >* mTypes;
};
CHECK_SIZEOF(CLinkedComponentsPrioritizedRange, 0x30);

// Any of them, for loops that want the links or connections as well.
template < typename Range >
class TRangeWrapper {
public:
  typedef custom_logic_iterator_wrapper< typename Range::const_iterator, typename Range::container > const_iterator;

  inline explicit TRangeWrapper(const Range& range) : mRange(range) {}

  inline const_iterator begin() { return const_iterator(mRange.begin(), mRange.end()); }
  inline const_iterator end() { return const_iterator(mRange.end(), mRange.end()); }

private:
  Range mRange;
};

} // namespace NGOCIter
