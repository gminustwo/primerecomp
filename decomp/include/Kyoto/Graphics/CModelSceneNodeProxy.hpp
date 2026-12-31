#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelRenderState.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeData.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRenderModel;

// A model in a scene.
class CModelSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  typedef rstl::enum_bit_field< CModelSceneNodeData::EDataSourceDirtyFlag, uint, CModelSceneNodeData::kDSDF_Last >
      TDataSourceDirtyFlags;

  static CModelSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CModelSceneNodeCreateData& data,
                                     const CTransform4f& xf, bool active);
  CModelSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                       const CModelSceneNodeCreateData& createData, const rstl::ncrc_ptr< CModelSceneNodeData >& data,
                       const CTransform4f& xf, TToken< CRenderModel >&& model, bool active);
  ~CModelSceneNodeProxy() override;
  void PushTransferData() override;
  void AddMaterialVariableData(const NMaterialInstance::CVariableData& data);
  const NMaterialInstance::CVariableDesc* GetMaterialVariableDesc(const NMaterialInstance::CVariableBindingKey& key) const;
  void UpdateBakedLightingAtlasLookup(const NBakedLighting::SAtlasLookup& lookup);

  // Keeps the command, for whenever it is signaled. The answer is its bit, or none without a command.
  TDataSourceDirtyFlags AddDataSourceUpdate(rstl::strong_ptr< IModelDataSourceInstanceCommand >&& command) {
    if (command.get() == nullptr) {
      return TDataSourceDirtyFlags();
    }
    const TDataSourceDirtyFlags flag(uint(1ul << mCommands.size()));
    SignalDataSourceUpdate(flag);
    const ulong needed = ulong(long(mCommands.size()) + 1);
    if (needed > ulong(long(mCommands.capacity()))) {
      ulong capacity = ulong(long(mCommands.capacity() == 0 ? 1 : mCommands.capacity() * 2));
      while (capacity < needed) {
        capacity *= 2;
      }
      mCommands.reserve(capacity);
    }
    mCommands.push_back(rstl::move(command));
    return flag;
  }

  // Makes a command, with only a weak pointer to it for who asks.
  template < typename T, typename... Args >
  const rstl::enum_bit_field< CModelSceneNodeData::EDataSourceDirtyFlag, uint, CModelSceneNodeData::kDSDF_Last >
  BuildDataSourceUpdate(rstl::weak_ptr< T >& result, Args&&... args) {
    rstl::strong_ptr< T > command = rstl::make_strong< T, T >(rstl::forward< Args >(args)...);
    result = command;
    return AddDataSourceUpdate(rstl::move(command));
  }

  inline const TToken< CRenderModel >& GetModel() const { return mModel; } // the name is a guess

  // The game inlines these; the names are its skinned model's or guesses.
  inline void SignalDataSourceUpdate(const TDataSourceDirtyFlags& flags) {
    mDirty.Set(CModelSceneNodeData::kDF_DataSources, true);
    mDirtyDataSources = TDataSourceDirtyFlags(mDirtyDataSources.GetBits() | flags.GetBits());
  }
  inline CModelRenderState& RenderState() {
    mDirty.Set(CModelSceneNodeData::kDF_State, true);
    return mState;
  }

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

private:
  CModelSceneNodeData::TDirtyFlags mDirty;
  CModelRenderState mState;
  TDataSourceDirtyFlags mDirtyDataSources;
  rstl::vector< rstl::strong_ptr< IModelDataSourceInstanceCommand > > mCommands;
  rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > > mSentCommands;
  NMaterialInstance::CVariableDataTransfer mMaterialVariables;
  TToken< CRenderModel > mModel;
};
CHECK_SIZEOF(CModelSceneNodeProxy, 0x128);
