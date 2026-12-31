#pragma once

#include "MetroidPrime/ScriptLoader/SLdrActorActionPlaylistSequential.hpp"
#include "MetroidPrime/Typedefs/ActorActionPlaylist/IActorActionPlaylist.hpp"

class CActorActionPlaylistSequential : public IActorActionPlaylist {
public:
  CActorActionPlaylistSequential(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CActorActionPlaylistSequential() override;

  TYPEDEF_CLASS(ActorActionPlaylistSequential);

  void Reset(CStateManager& mgr) override;
  int SelectNextActionIndex(CStateManager& mgr) override;
  int SelectNextActionIndex(CStateManager& mgr, EConditionFlags flags) override;
  bool SetPlayListIndex(int index) override;
  int GetPlayListIndex() const override;
  int GetActionIndex(uint index) const override;
  int GetSize() const override;

private:
  const SLdrActorActionPlaylistSequential& GetData() const {
    return static_cast< const SLdrActorActionPlaylistSequential& >(*mProperties);
  }

  int mIndex; // -1 before the first
};
CHECK_SIZEOF(CActorActionPlaylistSequential, 0x20);
