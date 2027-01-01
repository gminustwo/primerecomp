#pragma once

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CSpawnPointGOC;
class CStateManager;
class ISpawnPointBehavior;

namespace NSpawnPointGOC {
enum ESpawnType : int;
}

struct SLdrISpawnPointBehavior : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ISpawnPointBehavior >
  BuildTypedefInterface(const rstl::rc_ptr< SLdrISpawnPointBehavior >& self) const = 0;
};

// No class of the game is one. The names of its functions are lost with them.
class ISpawnPointBehavior : public ITypedefInterface {
public:
  ISpawnPointBehavior(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ISpawnPointBehavior() override;

  TYPEDEF_INTERFACE(SpawnPointBehavior);

  virtual void PrepareSpawn(CStateManager& mgr, CSpawnPointGOC& spawnPoint, NSpawnPointGOC::ESpawnType type) = 0;
  virtual void Spawn(CStateManager& mgr, CSpawnPointGOC& spawnPoint, NSpawnPointGOC::ESpawnType type) = 0;
};
CHECK_SIZEOF(ISpawnPointBehavior, 0x18);
