#pragma once

#include "MetroidPrime/ScriptLoader/SLdrActorActionPlaylistConditional.hpp"
#include "MetroidPrime/Typedefs/ActorActionPlaylist/IActorActionPlaylist.hpp"

class CActorActionPlaylistConditional : public IActorActionPlaylist {
public:
  CActorActionPlaylistConditional(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CActorActionPlaylistConditional() override;

  TYPEDEF_CLASS(ActorActionPlaylistConditional);

  void Reset(CStateManager& mgr) override;
  int SelectNextActionIndex(CStateManager& mgr) override;
  int SelectNextActionIndex(CStateManager& mgr, EConditionFlags flags) override;
  bool SetPlayListIndex(int index) override;
  int GetPlayListIndex() const override;
  int GetActionIndex(uint index) const override;
  int GetSize() const override;

private:
  const SLdrActorActionPlaylistConditional& GetData() const {
    return static_cast< const SLdrActorActionPlaylistConditional& >(*mProperties);
  }

  // What an entry needs to be picked; the names are unknown.
  enum ECondition { kC_Unknown0, kC_Unknown1, kC_Unknown2, kC_Unknown3, kC_Unknown4 };

  int UpdatePlayListIndex(int index);

  int mIndex; // -1 before the first
};
CHECK_SIZEOF(CActorActionPlaylistConditional, 0x20);
