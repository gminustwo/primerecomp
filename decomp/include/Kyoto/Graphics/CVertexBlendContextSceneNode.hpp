#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/NVertexBlend.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// Which palette the paint on the vertices uses. The names of the fields are guesses.
class CVertexBlendNodeData : public CContextSceneNodeData {
public:
  typedef rstl::reserved_vector< CObjectId, 3 > TPaletteIds; // the name is a guess

  CVertexBlendNodeData(NVertexBlend::EPaletteResourceType type, int objectStoreId);

  void PushOwnedData(CVertexBlendNodeData& other);
  void PullOtherData(CVertexBlendNodeData& other); // does nothing
  void SetActivePalette(const TPaletteIds& ids, const CObjectId& requester);
  NVertexBlend::EPaletteResourceType GetPaletteType() const;
  int GetObjectStoreId() const;
  const TPaletteIds& GetPaletteIds() const;
  const CObjectId& GetRequesterId() const;

private:
  int mObjectStoreId;
  CObjectId mRequesterId;
  TPaletteIds mPaletteIds;
  NVertexBlend::EPaletteResourceType mPaletteType;
};
CHECK_SIZEOF(CVertexBlendNodeData, 0x58);

// Tells the scene which palette to use. The names of the fields are guesses.
class CVertexBlendContextSceneNode : public CContextSceneNode {
public:
  CVertexBlendContextSceneNode(CScene& scene, TNodeId id, const CContextSceneNodeCreateData& createData,
                               const rstl::ncrc_ptr< CVertexBlendNodeData >& data);
  ~CVertexBlendContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  CVertexBlendNodeData& NodeData();
  const CVertexBlendNodeData& GetNodeData() const;

private:
  CVertexBlendNodeData mNodeData;
};
CHECK_SIZEOF(CVertexBlendContextSceneNode, 0x90);
