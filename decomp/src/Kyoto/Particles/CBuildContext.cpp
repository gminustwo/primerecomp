#include "Kyoto/Particles/CBuildContext.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"
#include "Kyoto/Streams/CAssetHeader.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/reserve_by_doubling.hpp"

static const IAllocator::EHint skBuildHint = IAllocator::EHint(0x100); // the name is a guess

CBuildContext::CBuildContext(const CObjectTag& tag, CInputStream& in, IObjectStore* store,
                             ELoadContext context)
: mParent(nullptr)
, mTag(tag)
, mDescription(nullptr)
, mLoadContext(context)
, mStore(store)
, mVersion(0)
, x54_(true)
, x55_(false)
, x56_(false)
, xf0_(0)
, mEventCountVars(0)
, mVariables(nullptr)
, mVarContext(-1)
, x118_(CObjectId::Invalid())
, x128_(0)
, x12c_(CObjectId::Invalid())
, x13c_(CObjectId::Invalid())
, x14c_(CObjectId::Invalid())
, x15c_(CObjectId::Invalid())
, x16c_(CObjectId::Invalid()) {
  const CAssetHeader header(in);
  if (header.GetMagic() != 0x6e19) {
    x54_ = false;
  }
  if (header.GetVersion() == 0) {
    x54_ = false;
  }
  mVersion = header.GetVersion();
}

// The kind of owner isn't set.
CBuildContext::CBuildContext(EParentInitChildren, const CObjectTag& tag, CBuildContext& parent)
: mParent(nullptr)
, mTag(tag)
, mDescription(nullptr)
, mLoadContext(parent.mLoadContext)
, mStore(parent.mStore)
, mVersion(parent.mVersion)
, x54_(parent.x54_)
, x55_(false)
, x56_(false)
, xf0_(0)
, mEventCountVars(0)
, mVariables(nullptr)
, x118_(CObjectId::Invalid())
, x128_(0)
, x12c_(CObjectId::Invalid())
, x13c_(CObjectId::Invalid())
, x14c_(CObjectId::Invalid())
, x15c_(CObjectId::Invalid())
, x16c_(CObjectId::Invalid()) {}

CBuildContext::CBuildContext(EMinimalInit)
: mParent(nullptr)
, mDescription(nullptr)
, mLoadContext(kLC_Unknown0)
, mStore(nullptr)
, mVersion(0)
, x54_(true)
, x55_(false)
, x56_(false)
, xf0_(0)
, mEventCountVars(0)
, mVariables(nullptr)
, x118_(CObjectId::Invalid())
, x128_(0)
, x12c_(CObjectId::Invalid())
, x13c_(CObjectId::Invalid())
, x14c_(CObjectId::Invalid())
, x15c_(CObjectId::Invalid())
, x16c_(CObjectId::Invalid()) {}

// The addresses, the kind of owner and the elements that know only an id stay behind.
CBuildContext::CBuildContext(CBuildContext&& other)
: mParent(other.mParent)
, mTag(other.mTag)
, mDescription(other.mDescription)
, mLoadContext(other.mLoadContext)
, mStore(other.mStore)
, mVersion(other.mVersion)
, x54_(other.x54_)
, x55_(other.x55_)
, x56_(other.x56_)
, mNodeVars(rstl::move(other.mNodeVars))
, mSystemVars(rstl::move(other.mSystemVars))
, mComponentVars(rstl::move(other.mComponentVars))
, mSubParticleVars(rstl::move(other.mSubParticleVars))
, mChildren(rstl::move(other.mChildren))
, mParentRefs(rstl::move(other.mParentRefs))
, mRefsToRemap(rstl::move(other.mRefsToRemap))
, xf0_(other.xf0_)
, mEventCountVars(other.mEventCountVars)
, mVariables(other.mVariables)
, x118_(other.x118_)
, x128_(other.x128_)
, x12c_(other.x12c_)
, x13c_(other.x13c_)
, x14c_(other.x14c_)
, x15c_(other.x15c_)
, x16c_(other.x16c_) {}

CBuildContext::~CBuildContext() = default;

bool CBuildContext::ErrorMessage(const rstl::string& message) const { return true; }

NEvaluator::EVarContextTime CBuildContext::GetDefaultVarContextTime() const {
  if (mVarContext == -1) {
    ErrorMessage(rstl::string_l(
        "CBuildContext::GetDefaultVarContextTime() called on input that has no VarContext set"));
    return NEvaluator::kVCT_System;
  }
  if (mVarContext == NEvaluator::kVC_SubParticle) {
    return NEvaluator::kVCT_Line;
  }
  return mVarContext == NEvaluator::kVC_Particle ? NEvaluator::kVCT_Particle
                                                 : NEvaluator::kVCT_System;
}

CBuildContext* CBuildContext::BuildContextForDescription(
    const CParticleDescription& description, CBuildContext& ctx,
    const rstl::vector< TLockedToken< CParticleDescription > >& tokens) {
  if (ctx.mDescription == &description) {
    return &ctx;
  }
  int i = 0;
  for (const TLockedToken< CParticleDescription >& token : tokens) {
    if (*token == &description) {
      return &ctx.mChildren[i];
    }
    ++i;
  }
  return nullptr;
}

// The kind of variable an element that reads another effect's wants. The name is a guess.
static inline EParticleVariableType GetVariableTypeOf(int fromFirst) {
  static const EParticleVariableType skTypes[] = {kPVT_Int32, kPVT_Real32, kPVT_Vector3, kPVT_Color,
                                                  kPVT_Rotation};
  return skTypes[fromFirst];
}

void CBuildContext::InitChildSystemToken(
    CBuildContext& ctx, const CParticleDescription& description,
    const rstl::vector< TLockedToken< CParticleDescription > >& tokens, const CObjectId& id,
    uint type, const TLockedToken< CParticleDescription >*& token) {
  int index = 0;
  for (const TLockedToken< CParticleDescription >& each : tokens) {
    if (each.GetObjectTag().GetId() == id) {
      token = &each;
      CBuildContext& child = ctx.mChildren[index];

      if (child.mParentRefs.size() > 0 && child.mParent == nullptr) {
        CBuildContext* const parent = BuildContextForDescription(description, ctx, tokens);
        child.mParent = parent;
        for (CElementParentAddlVar* element : child.mParentRefs) {
          element->FinalizeRefUsingParent(*parent);
        }
      }

      const int directCount = child.mDirectParentRefs.size();
      if (directCount > 0) {
        CBuildContext* const parent = BuildContextForDescription(description, ctx, tokens);
        if (child.mParent == nullptr) {
          child.mParent = parent;
        }
        const CParticleVariablesDescription* const vars = parent->mVariables;
        for (int i = 0; i < directCount; ++i) {
          CElementParentAddlVar* const element = child.mDirectParentRefs[i];
          const CGuid guid = child.mDirectParentGuids[i];
          const short fromFirst = element->GetType() - NEvaluator::kET_IEParentAdditionalValue;
          if (ushort(fromFirst) < 5) {
            const SParticleVarHandle handle =
                vars->GetVarHandleByType(guid, GetVariableTypeOf(fromFirst));
            element->UpdateAddVarAddress(*vars->GetVarAddressFromHandle(handle));
            element->FinalizeRefUsingParent(*parent);
          }
        }
      }

      const int topmostCount = child.mTopmostParentRefs.size();
      if (topmostCount > 0) {
        const CParticleVariablesDescription* const vars = ctx.mVariables;
        for (int i = 0; i < topmostCount; ++i) {
          CElementParentAddlVar* const element = child.mTopmostParentRefs[i];
          const CGuid guid = child.mTopmostParentGuids[i];
          const short fromFirst = element->GetType() - NEvaluator::kET_IETopmostAdditionalValue;
          if (ushort(fromFirst) < 5) {
            const SParticleVarHandle handle =
                vars->GetVarHandleByType(guid, GetVariableTypeOf(fromFirst));
            element->UpdateAddVarAddress(*vars->GetVarAddressFromHandle(handle));
            element->FinalizeRefUsingParent(ctx);
          }
        }
      }
      return;
    }
    ++index;
  }
}

void CBuildContext::LegacyFormat_GetInt(uint id, CInputStream& in) {
  CElementTypeInt element = CParticleDataFactory::GetIntElement(*this, in);
  delete element.get();
}

void CBuildContext::LegacyFormat_GetAsset(uint id, CInputStream& in) { const CObjectId asset(in); }

void CBuildContext::LegacyFormat_GetVector(uint id, CInputStream& in) {
  CElementTypeVector element = CParticleDataFactory::GetVectorElement(*this, in);
  delete element.get();
}

rstl::optional_object< CToken > CBuildContext::GetToken(const CObjectTag& tag) const {
  if (tag.GetId() == gkInvalidAssetId) {
    return {};
  }
  if (mParent != nullptr) {
    return mParent->GetToken(tag);
  }
  return mStore->GetObj(tag);
}

void CBuildContext::SetDescription(CParticleDescription* description) {
  mDescription = description;
}

CAddVarBuilder* CBuildContext::VarBuilder(NEvaluator::EVarContext context, ushort component) {
  CMemory::COverrideAllocationHintPusher hint(skBuildHint);
  switch (context) {
  case NEvaluator::kVC_System:
    if (mSystemVars.get() == nullptr) {
      mSystemVars.reset(new CAddVarBuilderSys);
    }
    return mSystemVars.get();
  case NEvaluator::kVC_Particle:
    if (mNodeVars.get() == nullptr) {
      mNodeVars.reset(new CAddVarBuilderNode);
    }
    return mNodeVars.get();
  case NEvaluator::kVC_Component:
    return mComponentVars[component].get();
  case NEvaluator::kVC_SubParticle:
    if (mSubParticleVars.get() == nullptr) {
      mSubParticleVars.reset(new CAddlVarBuilderSubParticle);
    }
    return mSubParticleVars.get();
  default:
    return nullptr;
  }
}

CAddVarBuilder* CBuildContext::IndexedVarBuilder(NEvaluator::EVarContext context,
                                                 ushort& component) {
  if (context != NEvaluator::kVC_Component) {
    return nullptr;
  }
  if (component == 0xffff) {
    component = ushort(mComponentVars.size());
    mComponentVars.push_back(
        rstl::single_ptr< CAddlVarBuilderComponent >(new CAddlVarBuilderComponent(component)));
    return mComponentVars.back().get();
  }
  return mComponentVars[component].get();
}

void CBuildContext::ComponentVarBuildersReserveBack(int count) {
  CMemory::COverrideAllocationHintPusher hint(skBuildHint);
  mComponentVars.reserve(ulong(long(mComponentVars.size()) + count));
}

// The name is a guess.
template < typename T >
static inline void AddOne(rstl::vector< T >& list, const T& item) {
  list.reserve(ulong(long(list.size()) + 1));
  list.push_back(item);
}

void CBuildContext::AddParentAddlVarRef(CElementParentAddlVar* element) {
  CMemory::COverrideAllocationHintPusher hint(skBuildHint);
  AddOne(mParentRefs, element);
}

void CBuildContext::AddDirectParentExtVarRef(CElementParentAddlVar* element, CGuid guid) {
  CMemory::COverrideAllocationHintPusher hint(skBuildHint);
  AddOne(mDirectParentRefs, element);
  AddOne(mDirectParentGuids, guid);
}

void CBuildContext::AddTopmostParentExtVarRef(CElementParentAddlVar* element, CGuid guid) {
  CMemory::COverrideAllocationHintPusher hint(skBuildHint);
  AddOne(mTopmostParentRefs, element);
  AddOne(mTopmostParentGuids, guid);
}

void CBuildContext::AddAddlVarRefToPotentiallyRemap(CElementAddVar* element) {
  CMemory::COverrideAllocationHintPusher hint(skBuildHint);
  rstl::reserve_by_doubling(mRefsToRemap, ulong(long(mRefsToRemap.size())) + 1, 1);
  mRefsToRemap.push_back(element);
}

CAddVarSystem* CBuildContext::CompileAddVars(NEvaluator::EVarContext context) {
  return VarBuilder(context, 0xffff)->Compile(*this);
}

NEvaluator::SAddVarAddress CBuildContext::AddDefinedVar(NEvaluator::EVarContext context,
                                                        NEvaluator::EValueType type, int id,
                                                        IElement* value) {
  return VarBuilder(context, 0xffff)->AddDefinedVar(context, type, id, value);
}

NEvaluator::SAddVarAddress CBuildContext::AddDefinedVar(NEvaluator::EVarContext context,
                                                        NEvaluator::EValueType type, int id,
                                                        IElement*, int count) {
  return VarBuilder(context, 0xffff)->AddDefinedVar(context, type, id, nullptr, count);
}

NEvaluator::SAddVarAddress CBuildContext::AddReservedVar(NEvaluator::EVarContext context,
                                                         NEvaluator::EValueType type, int id,
                                                         int place) {
  return VarBuilder(context, 0xffff)->AddReservedVar(context, type, id, place);
}

NEvaluator::SAddVarAddress CBuildContext::ReplaceDefinedVar(NEvaluator::EVarContext context,
                                                            NEvaluator::EValueType type, int id,
                                                            IElement* value) {
  return VarBuilder(context, 0xffff)->ReplaceDefinedVar(context, type, id, value);
}

void CBuildContext::RemoveVar(NEvaluator::EVarContext context, ushort component, IElement* value) {
  VarBuilder(context, component)->RemoveVar(value);
}

NEvaluator::SAddVarAddress
CBuildContext::AddDefinedVar(NEvaluator::EVarContext context, NEvaluator::EValueType type, int id,
                             const NEvaluator::SAddVarAddress& address) {
  return VarBuilder(context, 0xffff)->AddDefinedVar(context, type, id, address);
}

IElement* CBuildContext::AddRefVar(NEvaluator::EVarContext context, NEvaluator::EValueType type,
                                   int id) {
  return VarBuilder(context, 0xffff)->AddRefVar(context, type, id);
}

IElement* CBuildContext::AddRefVar(const NEvaluator::SAddVarAddress& address) {
  return VarBuilder(NEvaluator::EVarContext(address.mContext), 0xffff)->AddRefVar(address);
}

NEvaluator::SAddVarAddress CBuildContext::FinalizeRef(const NEvaluator::SAddVarAddress& address,
                                                      ushort component) {
  return VarBuilder(NEvaluator::EVarContext(address.mContext), component)
      ->FinalizeRef(*this, address);
}

int CBuildContext::NewUndefinedVectorAddress(NEvaluator::EVarContext context) {
  return VarBuilder(context, 0xffff)->NewVectorId();
}

int CBuildContext::NewUndefinedRotationAddress(NEvaluator::EVarContext context) {
  return VarBuilder(context, 0xffff)->NewRotationId();
}

int CBuildContext::NewUndefinedRealAddress(NEvaluator::EVarContext context) {
  return VarBuilder(context, 0xffff)->NewRealId();
}

int CBuildContext::NewUndefinedIntAddress(NEvaluator::EVarContext context) {
  return VarBuilder(context, 0xffff)->NewIntId();
}

int CBuildContext::NewUndefinedColorAddress(NEvaluator::EVarContext context) {
  return VarBuilder(context, 0xffff)->NewColorId();
}
