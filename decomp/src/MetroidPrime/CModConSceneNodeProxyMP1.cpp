#include "MetroidPrime/CModConSceneNodeProxyMP1.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/NDrawFlags.hpp"
#include "MetroidPrime/CModConSceneNodeMP1.hpp"
#include "rstl/auto_ptr.hpp"

CModConSceneNodeProxy* CModConSceneNodeProxyMP1::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                       const CModConSceneNodeCreateData& createData,
                                                       const CTransform4f& xf, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CModConSceneNodeMP1, CModConSceneNodeCreateData, CModConSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CModConSceneNodeData > data = rstl::make_ncrc_ptr< CModConSceneNodeData >();
  data->mDrawFlags = TDrawFlags(uchar(data->mDrawFlags.GetBits() | NDrawFlags::all_decal_receiver_flags().GetBits()));
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CModConSceneNodeProxyMP1(scene, builder, data, xf, active);
}

CModConSceneNodeProxyMP1::~CModConSceneNodeProxyMP1() {}

CModConSceneNodeProxyMP1::CModConSceneNodeProxyMP1(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                   const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                   const rstl::ncrc_ptr< CModConSceneNodeData >& data,
                                                   const CTransform4f& xf, bool active)
: CModConSceneNodeProxy(scene, builder, rstl::ncrc_ptr< CModConSceneNodeData >(data), xf, active) {}
