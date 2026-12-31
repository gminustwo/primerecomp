#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIScriptCondition.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CEntityGOC;
class CStateManager;

// Something that must be true before a script goes on.
class IScriptCondition : public ITypedefInterface {
public:
  IScriptCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IScriptCondition() override;

  TYPEDEF_INTERFACE(ScriptCondition);

  virtual void Initialize(CStateManager& mgr, CEntityGOC& entity) = 0;
  virtual bool Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const = 0;
};
CHECK_SIZEOF(IScriptCondition, 0x18);
