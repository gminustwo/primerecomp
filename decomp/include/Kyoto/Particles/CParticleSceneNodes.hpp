#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneNodeHandleCollection.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CParticleGroupSceneNodeCreateData;
class CParticleGroupSceneNodeData;
class CSceneProxy;

// The node that draws several effects' particles together.
class CParticleGroupSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  CParticleGroupSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                               const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                               const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data,
                               bool active);
  ~CParticleGroupSceneNodeProxy() override;
  void PushTransferData() override;
  static CParticleGroupSceneNodeProxy* Build(const CParticleGroupSceneNodeCreateData& data,
                                             const rstl::ncrc_ptr< CSceneProxy >& scene, bool active);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  CSceneNodeHandleCollection mNodes; // the names of this and the next two are guesses
  CAABox mBounds;
  bool mHasOwnNode;
};
CHECK_SIZEOF(CParticleGroupSceneNodeProxy, 0xd0);
CHECK_OFFSETOF(CParticleGroupSceneNodeProxy, mNodes, 0x98);

// The node that draws one effect's particles.
class CParticleSceneNodeCreateData;
class CParticleSceneNodeData;
class CParticleSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  CParticleSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                          const CParticleSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CParticleSceneNodeData >& data, bool active);
  ~CParticleSceneNodeProxy() override;
  void PushTransferData() override;
  static CParticleSceneNodeProxy* Build(const CParticleSceneNodeCreateData& data,
                                        const rstl::ncrc_ptr< CSceneProxy >& scene, bool active);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(15), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  void SetDynamicRenderState(CParticleDynamicRenderState* state);

  inline float GetVisibility() const { return mVisibility; } // guess

  rstl::intrusive_ptr< CParticleDynamicRenderState > mState; // the name is a guess
  float mVisibility; // how much of it the last pictures showed
};
CHECK_SIZEOF(CParticleSceneNodeProxy, 0xa8);
CHECK_OFFSETOF(CParticleSceneNodeProxy, mVisibility, 0xa0);

namespace NParticleSceneNode {
struct CVisibilityQueryDesc {
  CVisibilityQueryDesc(float a, float b);

  float x0_;
  float x4_;
};
enum ECreateFlag { kCF_Grouped, kCF_Last = 8 }; // the first name is a guess
typedef rstl::enum_bit_field< ECreateFlag, uchar, kCF_Last > TCreateFlags;
} // namespace NParticleSceneNode

// What an effect's node is made from.
class CParticleSceneNodeCreateData {
public:
  CParticleSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                               const TLockedToken< CParticleDescription >& description,
                               const CModelLightingData& lighting,
                               NParticleSceneNode::TCreateFlags flags);

  CRenderSceneNodeCreateData mBase;
  TLockedToken< CParticleDescription > mDescription;
  CModelLightingData mLighting;
  rstl::optional_object< NParticleSceneNode::CVisibilityQueryDesc > mVisibilityQuery;
  NParticleSceneNode::TCreateFlags mFlags;
};
CHECK_SIZEOF(CParticleSceneNodeCreateData, 0x38);

class CParticleGroupSceneNodeCreateData {
public:
  CParticleGroupSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                    const TLockedToken< IParticleDescription >& description);

  CRenderSceneNodeCreateData mBase;
  TLockedToken< IParticleDescription > mDescription;
};

// Makes the nodes; the game's side has its own. The names of the functions are guesses.
class IParticleRenderNodeBuilder {
public:
  virtual ~IParticleRenderNodeBuilder();
  virtual CParticleSceneNodeProxy* BuildNode(const CParticleSceneNodeCreateData& data,
                                                 const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 bool active) const = 0;
  virtual CParticleGroupSceneNodeProxy*
  BuildGroupNode(const CParticleGroupSceneNodeCreateData& data,
                     const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) const = 0;
};
