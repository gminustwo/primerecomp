#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CScriptLoadContext;

// What a message carries with it. The structures of that name are of this kind.
class SLdrActionPayload : public STypedefInterfaceProperties {};

// The object a connection or link leads to: in the level's file it has its editor's number, in the game an id. The names
// of the fields are guesses, here and below.
class SConnectionTarget {
public:
  inline SConnectionTarget(const CGuid& editorId, TUniqueId uniqueId) : mEditorId(editorId), mUniqueId(uniqueId) {}

  CGuid mEditorId;
  TUniqueId mUniqueId; // invalid: whoever has the editor's number, and that may be several
};
CHECK_SIZEOF(SConnectionTarget, 0x14);

// One "when this happens, tell that object to do this" of a script object.
struct SConnection {
  inline SConnection(NScriptMsg::EScriptEvent event, NScriptMsg::EScriptAction action, const SConnectionTarget& target)
  : mEvent(event), mAction(action), mTarget(target), x1c_(0), mResolve(false), mSend(true) {}
  SConnection(CInputStream& in, CScriptLoadContext& context);

  static rstl::memory_description ComputeSizeFromStream(rstl::memory_description size, CInputStream& in);

  inline const SConnectionTarget& GetTarget() const { return mTarget; }

  NScriptMsg::EScriptEvent mEvent;
  NScriptMsg::EScriptAction mAction;
  SConnectionTarget mTarget;
  ushort x1c_;
  rstl::rc_ptr< const STypedefInterfaceProperties > mCriteria; // which of the events count
  rstl::rc_ptr< const SLdrActionPayload > mPayload;
  bool mResolve : 1; // look the target's id up once the area is there
  bool mSend : 1;
};
CHECK_SIZEOF(SConnection, 0x48);

// An object that another one works with.
struct SScriptLink {
  inline SScriptLink(NScriptMsg::EScriptLink link, const SConnectionTarget& target, bool resolve, bool keep)
  : mLink(link), mTarget(target), mResolve(resolve), mKeep(keep) {}
  SScriptLink(CInputStream& in, CScriptLoadContext& context);

  static rstl::memory_description ComputeSizeFromStream(rstl::memory_description size, CInputStream& in);

  NScriptMsg::EScriptLink mLink;
  SConnectionTarget mTarget;
  rstl::rc_ptr< const STypedefInterfaceProperties > mData;
  bool mResolve : 1;
  bool mKeep : 1; // the others go when the component is created
};
CHECK_SIZEOF(SScriptLink, 0x30);

typedef rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > SScriptAllocator; // the name is a guess
typedef rstl::vector< SScriptLink, SScriptAllocator > SScriptLinkList;                   // this one too

// CActorMP1 goes through it with plain pointers; the game's containers have iterators.
struct SConnectionList : rstl::vector< SConnection, SScriptAllocator > {
  typedef rstl::vector< SConnection, SScriptAllocator > base;
  using base::base;

  inline SConnection* begin() { return data(); }
  inline SConnection* end() { return data() + size(); }
  inline const SConnection* begin() const { return data(); }
  inline const SConnection* end() const { return data() + size(); }
};

// The connections for one event, or all of them.
class SConnectionRange {
public:
  struct const_iterator {
    inline const SConnection& operator*() const { return *mCurrent; }
    inline const SConnection* operator->() const { return mCurrent; }
    inline const_iterator& operator++();

    const SConnectionRange* mRange;
    const SConnection* mCurrent;
  };

  inline SConnectionRange(const SConnectionList& connections, NScriptMsg::EScriptEvent event,
                          ETypedefInterfaceType type)
  : mConnections(&connections), mEvent(event), mType(type) {}

  const_iterator begin() const;
  const_iterator end() const;

private:
  const SConnectionList* mConnections;
  NScriptMsg::EScriptEvent mEvent;
  ETypedefInterfaceType mType;
};
CHECK_SIZEOF(SConnectionRange, 0x10);

inline SConnectionRange::const_iterator& SConnectionRange::const_iterator::operator++() {
  ++mCurrent;
  while (mCurrent != mRange->mConnections->end() && !(mRange->mEvent == NScriptMsg::skNoEvent) &&
         !(mCurrent->mEvent == mRange->mEvent)) {
    ++mCurrent;
  }
  return *this;
}

bool operator==(const SConnectionRange::const_iterator& a, const SConnectionRange::const_iterator& b);
bool operator!=(const SConnectionRange::const_iterator& a, const SConnectionRange::const_iterator& b);
