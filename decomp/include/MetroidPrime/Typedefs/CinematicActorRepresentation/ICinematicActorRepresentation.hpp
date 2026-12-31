#pragma once

#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CGameObjectComponent;
class CStateManager;
class ICinematicActorRepresentation;

struct SLdrICinematicActorRepresentation : STypedefInterfaceProperties {
  virtual rstl::auto_ptr< ICinematicActorRepresentation >
  BuildTypedefInterface(const rstl::rc_ptr< SLdrICinematicActorRepresentation >& self) const = 0;
};

// No class of the game is one. The names of its functions are lost with them.
class ICinematicActorRepresentation : public ITypedefInterface {
public:
  ICinematicActorRepresentation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICinematicActorRepresentation() override;

  TYPEDEF_INTERFACE(CinematicActorRepresentation);

  // The names, the results and the parameters of these are guesses.
  virtual CGameObjectComponent* GetRepresented(CStateManager& mgr, CGameObjectComponent& actor) = 0;
  virtual void SyncWith(CStateManager& mgr, CGameObjectComponent& actor) = 0;
};
CHECK_SIZEOF(ICinematicActorRepresentation, 0x18);
