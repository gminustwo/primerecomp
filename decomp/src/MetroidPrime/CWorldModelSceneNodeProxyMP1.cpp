#include "MetroidPrime/CWorldModelSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NDrawFlags.hpp"
#include "MetroidPrime/CWorldModelSceneNodeMP1.hpp"
#include "rstl/auto_ptr.hpp"

CWorldModelSceneNodeProxy* CWorldModelSceneNodeProxyMP1::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                               const CModelSceneNodeCreateData& createData,
                                                               const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CWorldModelSceneNodeMP1, CModelSceneNodeCreateData, CModelSceneNodeData >
      TBuilder;
  rstl::ncrc_ptr< CModelSceneNodeData > data(new CModelSceneNodeData);
  data->mDrawFlags = TDrawFlags(uchar(data->mDrawFlags.GetBits() | NDrawFlags::all_decal_receiver_flags().GetBits()));
  rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CWorldModelSceneNodeProxyMP1(scene, builder, data, xf, active);
}

CWorldModelSceneNodeProxyMP1::~CWorldModelSceneNodeProxyMP1() {}

CWorldModelSceneNodeProxyMP1::CWorldModelSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                     const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                     const rstl::ncrc_ptr< CModelSceneNodeData >& data,
                                                     const CTransform4f& xf, bool active)
: CWorldModelSceneNodeProxy(scene, builder, rstl::ncrc_ptr< CModelSceneNodeData >(data), xf, active) {}
