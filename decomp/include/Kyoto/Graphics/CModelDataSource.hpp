#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "types.h"

class CAABox;
class CInputStream;
class CMeshMaterialInstanceDataFramework;
class CModelDataSourceInstance;
class CModelDataSourceManager;
class COutputStream;
class CScene;
class CSceneRenderContext;
class CVector3f;
class IModelDataSourceInstanceCommand;

namespace NRenderInstanced {
class CInstancingRegistration;
} // namespace NRenderInstanced

// The drawn model that an instance belongs to.
class IModelDataSourceOwner {
public:
  virtual ~IModelDataSourceOwner() = 0;
  virtual void AddDataExclusion(TMaterialDataMask excluded) = 0;
  virtual void RemoveDataExclusion(TMaterialDataMask excluded) = 0;
  virtual CAABox GetBounds() const = 0;
  virtual void SetBoundPadding(const CVector3f& padding) = 0; // the model may reach farther than its bounds by that much
};

// Something a model brings along that changes its materials while it is drawn, such as moving UVs. Every drawn model gets
// an instance of its own.
class CModelDataSource {
public:
  explicit CModelDataSource(CFourCC type);
  virtual ~CModelDataSource();
  virtual void PutTo(COutputStream& out) const;
  virtual CModelDataSourceInstance* BuildInstance() const = 0;

  inline CFourCC GetType() const { return mType; } // the name is a guess

private:
  CFourCC mType;
};
CHECK_SIZEOF(CModelDataSource, 0x10);

class CModelDataSourceInstance {
public:
  // When it wants to be called; the storage has a list for each. The names are guesses.
  enum EPass { kP_Simulate, kP_FirstVisible, kP_Context, kP_Last = 8 };
  typedef rstl::enum_bit_field< EPass, uchar, kP_Last > TPasses;
  enum ETrait { kT_Last = 8 }; // none is known yet
  typedef rstl::enum_bit_field< ETrait, uchar, kT_Last > TTraits;
  // The data of each of the model's materials.
  typedef rstl::growable_reserved_vector< CMeshMaterialInstanceDataFramework, 8,
                                          rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > >
      TMaterials;

  explicit CModelDataSourceInstance(CFourCC type);
  virtual ~CModelDataSourceInstance();
  virtual TPasses GetUsedPasses() const = 0;
  virtual TTraits GetUsedTraits() const;
  virtual void Build(CModelDataSourceManager& manager, const rstl::rc_ptr< CModelDataSource >& source,
                     TMaterials& materials) = 0;
  virtual void ResetToInitialState() = 0;
  virtual void RegisterInstancingData(NRenderInstanced::CInstancingRegistration& registration);
  virtual void ProcessCommand(const IModelDataSourceInstanceCommand& command);
  virtual void Simulate(IModelDataSourceOwner& owner, float dt);
  virtual void PreRenderForFirstVisible(const CScene& scene, IModelDataSourceOwner& owner);
  virtual void PreRenderForContext(const CScene& scene, const CSceneRenderContext& context,
                                   IModelDataSourceOwner& owner);

  inline CFourCC GetType() const { return mType; } // the name is a guess

private:
  CFourCC mType;
};
CHECK_SIZEOF(CModelDataSourceInstance, 0x10);
