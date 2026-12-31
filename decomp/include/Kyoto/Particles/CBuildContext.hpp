#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Particles/CAddVarBuilder.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CElementAddVar;
class CElementParentAddlVar;
class CInputStream;
class CParticleDescription;
class CParticleVariablesDescription;
class CToken;
class IElement;
class IObjectStore;
template < typename T >
class TLockedToken;

// What is known while an effect is read from its file: whose it is and the variables it has.
class CBuildContext {
public:
  enum ELoadContext { kLC_Unknown0 };
  enum EParentInitChildren { kPIC_Yes };
  enum EMinimalInit { kMI_Yes };

  CBuildContext(const CObjectTag& tag, CInputStream& in, IObjectStore* store,
                ELoadContext context);
  CBuildContext(EParentInitChildren, const CObjectTag& tag, CBuildContext& parent);
  CBuildContext(EMinimalInit);
  CBuildContext(CBuildContext&& other);
  ~CBuildContext();

  bool ErrorMessage(const rstl::string& message) const;
  void SetDescription(CParticleDescription* description);
  // From the store of whoever is outermost.
  rstl::optional_object< CToken > GetToken(const CObjectTag& tag) const;
  NEvaluator::EVarContextTime GetDefaultVarContextTime() const;

  // The context a description was read with: this one's or one of its children's, which the tokens belong to.
  static CBuildContext*
  BuildContextForDescription(const CParticleDescription& description, CBuildContext& ctx,
                             const rstl::vector< TLockedToken< CParticleDescription > >& tokens);
  // Finds the token of a child effect and gives the elements that use a parent's variables their addresses.
  static void
  InitChildSystemToken(CBuildContext& ctx, const CParticleDescription& description,
                       const rstl::vector< TLockedToken< CParticleDescription > >& tokens,
                       const CObjectId& id, uint type,
                       const TLockedToken< CParticleDescription >*& token);

  // They read a value and throw it away.
  void LegacyFormat_GetInt(uint id, CInputStream& in);
  void LegacyFormat_GetAsset(uint id, CInputStream& in);
  void LegacyFormat_GetVector(uint id, CInputStream& in);

  CAddVarBuilder* VarBuilder(NEvaluator::EVarContext context, ushort component);
  // The same as for kVC_System and kVC_Particle, but the game has them inline. The names are guesses.
  inline CAddVarBuilder* SystemVarBuilder() {
    CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
    if (mSystemVars.get() == nullptr) {
      mSystemVars.reset(new CAddVarBuilderSys);
    }
    return mSystemVars.get();
  }
  inline CAddVarBuilder* NodeVarBuilder() {
    CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
    if (mNodeVars.get() == nullptr) {
      mNodeVars.reset(new CAddVarBuilderNode);
    }
    return mNodeVars.get();
  }
  CAddVarBuilder* IndexedVarBuilder(NEvaluator::EVarContext context, ushort& component);
  void ComponentVarBuildersReserveBack(int count);

  void AddParentAddlVarRef(CElementParentAddlVar* element);
  void AddDirectParentExtVarRef(CElementParentAddlVar* element, CGuid guid);
  void AddTopmostParentExtVarRef(CElementParentAddlVar* element, CGuid guid);
  void AddAddlVarRefToPotentiallyRemap(CElementAddVar* element);
  CAddVarSystem* CompileAddVars(NEvaluator::EVarContext context);

  NEvaluator::SAddVarAddress AddDefinedVar(NEvaluator::EVarContext context,
                                           NEvaluator::EValueType type, int id, IElement* value);
  NEvaluator::SAddVarAddress AddDefinedVar(NEvaluator::EVarContext context,
                                           NEvaluator::EValueType type, int id, IElement* value,
                                           int place);
  NEvaluator::SAddVarAddress AddDefinedVar(NEvaluator::EVarContext context,
                                           NEvaluator::EValueType type, int id,
                                           const NEvaluator::SAddVarAddress& address);
  NEvaluator::SAddVarAddress AddReservedVar(NEvaluator::EVarContext context,
                                            NEvaluator::EValueType type, int id, int place);
  NEvaluator::SAddVarAddress ReplaceDefinedVar(NEvaluator::EVarContext context,
                                               NEvaluator::EValueType type, int id,
                                               IElement* value);
  void RemoveVar(NEvaluator::EVarContext context, ushort component, IElement* value);
  IElement* AddRefVar(NEvaluator::EVarContext context, NEvaluator::EValueType type, int id);
  IElement* AddRefVar(const NEvaluator::SAddVarAddress& address);
  NEvaluator::SAddVarAddress FinalizeRef(const NEvaluator::SAddVarAddress& address,
                                         ushort component);

  // The next free ids.
  int NewUndefinedVectorAddress(NEvaluator::EVarContext context);
  int NewUndefinedRotationAddress(NEvaluator::EVarContext context);
  int NewUndefinedRealAddress(NEvaluator::EVarContext context);
  int NewUndefinedIntAddress(NEvaluator::EVarContext context);
  int NewUndefinedColorAddress(NEvaluator::EVarContext context);

  // The factory reads and changes most of these.
  CBuildContext* mParent;
  CObjectTag mTag;
  CParticleDescription* mDescription;
  ELoadContext mLoadContext;
  IObjectStore* mStore;
  uint mVersion;
  bool x54_;
  bool x55_;
  bool x56_;
  rstl::single_ptr< CAddVarBuilderNode > mNodeVars;
  rstl::single_ptr< CAddVarBuilderSys > mSystemVars;
  rstl::vector< rstl::single_ptr< CAddlVarBuilderComponent > > mComponentVars;
  rstl::single_ptr< CAddlVarBuilderSubParticle > mSubParticleVars;
  rstl::vector< CBuildContext > mChildren;
  // Elements that use variables of the effect that starts this one or of the outermost one; the latter two kinds know the
  // variable's id only.
  rstl::vector< CElementParentAddlVar* > mParentRefs;
  rstl::vector< CElementParentAddlVar* > mDirectParentRefs;
  rstl::vector< CGuid > mDirectParentGuids;
  rstl::vector< CElementParentAddlVar* > mTopmostParentRefs;
  rstl::vector< CGuid > mTopmostParentGuids;
  rstl::vector< CElementAddVar* > mRefsToRemap;
  int xf0_;
  int mEventCountVars; // how many there are
  CParticleVariablesDescription* mVariables;
  int mVarContext;
  NEvaluator::SAddVarAddress mAddresses[5];
  CObjectId x118_;
  int x128_;
  CObjectId x12c_;
  CObjectId x13c_;
  CObjectId x14c_;
  CObjectId x15c_;
  CObjectId x16c_;
};
CHECK_SIZEOF(CBuildContext, 0x180);
