#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIActorActionPlaylist.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;

// Which of an actor's actions comes next.
class IActorActionPlaylist : public ITypedefInterface {
public:
  IActorActionPlaylist(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IActorActionPlaylist() override;

  TYPEDEF_INTERFACE(ActorActionPlaylist);

  // Names are guesses.
  enum EConditionFlags { kCF_None = 0, kCF_Search = 1, kCF_NextOnly = 2 };

  virtual void Reset(CStateManager& mgr) = 0;
  virtual int SelectNextActionIndex(CStateManager& mgr) = 0; // -1 for none, here and below
  virtual int SelectNextActionIndex(CStateManager& mgr, EConditionFlags flags) = 0;
  virtual bool SetPlayListIndex(int index) = 0;
  virtual int GetPlayListIndex() const = 0;
  virtual int GetActionIndex(uint index) const = 0;
  virtual int GetSize() const = 0;
};
CHECK_SIZEOF(IActorActionPlaylist, 0x18);
