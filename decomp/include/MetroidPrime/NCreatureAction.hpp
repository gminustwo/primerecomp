#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

class CEntityGOC;
class CStateManager;
struct SLdrCreatureActionCollection;

namespace NCreatureAction {
struct SRequestTokenResult { // the names of the fields of these are guesses
  bool mRefused;
  int mTokenId;
};

struct SActionToken { // the names of the fields are guesses
  TUniqueId mUser;
  uint mSet;
  uint mIndex;
  float mTimer;
  bool mFree;
};
struct SActionTokenRequester {
  TUniqueId mCreature;
  TAreaId mArea;
  CDataEnumValue mToken;
};
CHECK_SIZEOF(SActionTokenRequester, 0xc);

struct SActionTokenQuery {
  CDataEnumValue mToken;
  TAreaId mArea;
};
CHECK_SIZEOF(SActionTokenQuery, 8);

// A creature asks to be let do something that only so many may do at once.
struct SActionTokenRequest {
  CDataEnumValue mToken; // the fields' names are guesses
  TUniqueId mCreature;
  TAreaId mArea;
  TFunctorR< void, CStateManager&, const CDataEnumValue&, const SRequestTokenResult& > mCallback;
  float mScore; // the highest goes first
};
CHECK_SIZEOF(SActionTokenRequest, 0x38);

struct SCreatureActionCollection { // the names of the fields are guesses
  explicit SCreatureActionCollection(const SLdrCreatureActionCollection& data);
  inline ~SCreatureActionCollection() {} // so the game copies them, never moves them

  const SLdrCreatureActionCollection* mData;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  rstl::auto_ptr< ICreatureActionSelector > mSelector;
};
CHECK_SIZEOF(SCreatureActionCollection, 0x28);

// Leaves out those that can't be.
void InitializeActionList(CStateManager& mgr, CEntityGOC& entity,
                          rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions);
// The action behind references and variants; null when a variant has none yet.
const ICreatureAction* GetLeafCreatureAction(const ICreatureAction* action);

// The game inlines this; the name is a guess.
template < typename List >
inline void BuildActionList(const List& data, rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions) {
  actions.reserve(data.size());
  for (const rstl::rc_ptr< SLdrICreatureAction >& ldr : data) {
    const rstl::auto_ptr< ICreatureAction > action = ICreatureAction::BuildFromScriptData(ldr);
    actions.push_back(action.owns() ? rstl::ncrc_ptr< ICreatureAction >(action.release())
                                    : rstl::ncrc_ptr< ICreatureAction >());
  }
}
} // namespace NCreatureAction
