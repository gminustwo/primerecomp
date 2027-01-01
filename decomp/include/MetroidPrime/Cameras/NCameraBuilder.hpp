#pragma once

#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

class CCameraBehavior;

// Makes a camera's behaviors of what a camera hint has in the game's files.
namespace NCameraBuilder {

typedef rstl::vector< rstl::ncrc_ptr< CCameraBehavior > > TBehaviors;

struct SCameraBehaviorFactory {
  // The name is a guess.
  struct SLess {
    inline bool operator()(const SCameraBehaviorFactory& a, ETypedefInterfaceType b) const {
      return a.mType < b;
    }
  };

  inline bool operator<(const SCameraBehaviorFactory& other) const { return mType < other.mType; }

  ETypedefInterfaceType mType;
  void (*mCreate)(const rstl::rc_ptr< SLdrICameraBehaviorData >& data, TBehaviors& out);
};

const CCameraBehavior* get_behavior(const TBehaviors& behaviors,
                                    NCameraData::ECameraBehaviorType type);
// A game's own kinds of behaviors, in order of their types.
void RegisterExtraFactories(SCameraBehaviorFactory* factories, int count);
void UnregisterExtraFactories(SCameraBehaviorFactory* factories);
void build_camera_behaviors(const TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > >& data,
                            TBehaviors& out);

} // namespace NCameraBuilder
