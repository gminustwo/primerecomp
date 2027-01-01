#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class IElement;

// The variables of one context: what defines them, what reads them and where they'll be.
class CAddVarBuilder {
public:
  struct SVar { // the names of this and its members are guesses
    CAdditionalEval::EAddOp mOp;
    NEvaluator::SAddVarAddress mAddress;
    IElement* mValue;
    NEvaluator::SAddVarAddress mSource; // the variable it comes from if it has no element
    int mOrder;
    int mRefCount; // of the variables it needs
    int mFirstRef;
    int mCount; // of values in a row
  };
  typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(35) > TAllocator;
  typedef rstl::vector< int, TAllocator > TIndices;

  CAddVarBuilder(NEvaluator::EVarContext context, ushort component);
  virtual ~CAddVarBuilder();
  virtual NEvaluator::SAddVarAddress AddDefinedVar(NEvaluator::EVarContext context,
                                                   NEvaluator::EValueType type, int id,
                                                   IElement* value);
  virtual NEvaluator::SAddVarAddress AddDefinedVar(NEvaluator::EVarContext context,
                                                   NEvaluator::EValueType type, int id,
                                                   const NEvaluator::SAddVarAddress& address);
  virtual NEvaluator::SAddVarAddress ReplaceDefinedVar(NEvaluator::EVarContext context,
                                                       NEvaluator::EValueType type, int id,
                                                       IElement* value);
  virtual NEvaluator::SAddVarAddress AddReservedVar(NEvaluator::EVarContext context,
                                                    NEvaluator::EValueType type, int id,
                                                    int place);
  virtual IElement* AddRefVar(const NEvaluator::SAddVarAddress& address) = 0;
  virtual void AddOp(CAdditionalEval::EAddOp op);
  virtual CAddVarSystem* Compile(CBuildContext& ctx);
  virtual NEvaluator::SAddVarAddress FinalizeRef(CBuildContext& ctx,
                                                 const NEvaluator::SAddVarAddress& address);
  virtual bool CompileVars(TIndices& init, TIndices& update);

  NEvaluator::SAddVarAddress AddDefinedVar(NEvaluator::EVarContext context,
                                           NEvaluator::EValueType type, int id, IElement* value,
                                           int count);
  IElement* AddRefVar(NEvaluator::EVarContext context, NEvaluator::EValueType type, int id);
  bool RemoveVar(const IElement* value);

  // Ids nobody uses yet. The names are guesses.
  inline int NewVectorId() { return mNextVectorId++; }
  inline int NewRotationId() { return mNextRotationId++; }
  inline int NewRealId() { return mNextRealId++; }
  inline int NewIntId() { return mNextIntId++; }
  inline int NewColorId() { return mNextColorId++; }
  inline int NewTextureTransformId() { return mNextTextureTransformId++; } // guess, of custom materials
  // Of the variables that the file adds. The name is a guess.
  inline int GetFirstId(NEvaluator::EValueType type) const {
    switch (type) {
    case NEvaluator::kVT_Int:
      return mFirstIds[0];
    case NEvaluator::kVT_Real:
      return mFirstIds[1];
    case NEvaluator::kVT_Vector:
      return mFirstIds[2];
    case NEvaluator::kVT_Color:
      return mFirstIds[3];
    case NEvaluator::kVT_Rotation:
      return mFirstIds[4];
    default:
      return -1;
    }
  }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(35), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  friend class CBuildContext;
  friend class CParticleDataFactory;

  rstl::optional_object< int > GetVarIdx(const NEvaluator::SAddVarAddress& address) const;
  int GetRequiredVarIdx(const NEvaluator::SAddVarAddress& address) const;
  bool CompileElements(CBuildContext& ctx);
  bool SetupReferences(CBuildContext& ctx);
  bool SortVars(TIndices& order);
  void SetupAddresses(CBuildContext& ctx);
  void ConstructEval(CAdditionalEval* eval, int index) const;

  // The names of the members are guesses.
  NEvaluator::EVarContext mContext;
  ushort mComponent;
  rstl::vector< SVar, TAllocator > mVars;
  TIndices mOrder;
  TIndices mRefs; // what each variable needs
  int mSize;      // of all of them, in floats
  int mNextVectorId;
  int mNextRotationId;
  int mNextRealId;
  int mNextIntId;
  int mNextColorId;
  int mNextTextureTransformId;
  int mFirstIds[5]; // of the variables that the file adds: int, real, vector, color, rotation
  bool mOwnsValues;
};
CHECK_SIZEOF(CAddVarBuilder, 0x78);

class CAddVarBuilderNode : public CAddVarBuilder {
public:
  inline CAddVarBuilderNode() : CAddVarBuilder(NEvaluator::kVC_Particle, 0xffff) {}
  IElement* AddRefVar(const NEvaluator::SAddVarAddress& address) override;
};
class CAddVarBuilderSys : public CAddVarBuilder {
public:
  inline CAddVarBuilderSys() : CAddVarBuilder(NEvaluator::kVC_System, 0xffff) {}
  IElement* AddRefVar(const NEvaluator::SAddVarAddress& address) override;
};
class CAddlVarBuilderComponent : public CAddVarBuilder {
public:
  inline explicit CAddlVarBuilderComponent(ushort component)
  : CAddVarBuilder(NEvaluator::kVC_Component, component) {}
  IElement* AddRefVar(const NEvaluator::SAddVarAddress& address) override;
};
class CAddlVarBuilderSubParticle : public CAddVarBuilder {
public:
  inline CAddlVarBuilderSubParticle() : CAddVarBuilder(NEvaluator::kVC_SubParticle, 0xffff) {}
  IElement* AddRefVar(const NEvaluator::SAddVarAddress& address) override;
};
