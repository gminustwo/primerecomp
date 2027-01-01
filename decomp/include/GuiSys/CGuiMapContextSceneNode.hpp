#pragma once

#include "GuiSys/SGuiMapRenderData.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class IObjectStore;

// What the map's node is made from. The names of the fields are guesses.
class CGuiMapContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  typedef rstl::reserved_vector< CObjectId, 10 > TIcons;

  CGuiMapContextSceneNodeCreateData(const char* name, IObjectStore* store, const TIcons& icons, const char* texture,
                                    const CColor4f& xc0, const CColor4f& xd0, const CVector3f& xe0);

  IObjectStore* mStore;
  TIcons mIcons;
  const char* mTexture;
  CColor4f xc0_;
  CColor4f xd0_;
  CVector3f xe0_;
};
CHECK_OFFSETOF(CGuiMapContextSceneNodeCreateData, mTexture, 0xb8);
CHECK_SIZEOF(CGuiMapContextSceneNodeCreateData, 0xf0);

// What the game's side leaves for the map's node.
class CGuiMapContextSceneNodeData final : public CContextSceneNodeData {
public:
  CGuiMapContextSceneNodeData();

  SGuiMapRenderData mRenderData;
};
CHECK_SIZEOF(CGuiMapContextSceneNodeData, 0x340);

// The map in a scene, for CGuiMapRenderManager. The names of the fields are guesses.
class CGuiMapContextSceneNode final : public CContextSceneNode {
public:
  CGuiMapContextSceneNode(CScene& scene, TNodeId id, const CGuiMapContextSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CGuiMapContextSceneNodeData >& data);
  ~CGuiMapContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  IObjectStore* mStore;
  CGuiMapContextSceneNodeCreateData::TIcons mIcons;
  const char* mTexture;
  CColor4f xf0_;
  CColor4f x100_;
  CVector3f x110_;
  SGuiMapRenderData mRenderData;
};
CHECK_OFFSETOF(CGuiMapContextSceneNode, mRenderData, 0x120);
CHECK_SIZEOF(CGuiMapContextSceneNode, 0x450);
