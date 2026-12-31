#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialInstanceDataBuilder;
class CRenderSceneNodeData;

// What a node that is drawn is made from. Only what the GUI needs.
class CRenderSceneNodeCreateData {
public:
  inline CRenderSceneNodeCreateData() {}
  explicit CRenderSceneNodeCreateData(const char* name); // nothing keeps the name
  virtual ~CRenderSceneNodeCreateData();
};
CHECK_SIZEOF(CRenderSceneNodeCreateData, 0x8);

// Adds something else to the materials.
class IRenderMaterialCustomOverrideData {
public:
  virtual ~IRenderMaterialCustomOverrideData();
  virtual void AddTo(CMaterialInstanceDataBuilder& builder) const = 0;
};

// What is changed about the model's materials. The names of the fields are guesses.
struct SRenderMaterialTextureOverrideData {
  SRenderMaterialTextureOverrideData(EMaterialDataId id, const CObjectId& texture, uint texCoordIndex);

  EMaterialDataId mId;
  CObjectId mTexture;
  uint mTexCoordIndex;
};

struct SRenderMaterialColorOverrideData {
  SRenderMaterialColorOverrideData(EMaterialDataId id, const CColor4f& color);

  EMaterialDataId mId;
  CColor4f mColor;
};

struct SRenderMaterialOverrideData {
  typedef SRenderMaterialTextureOverrideData STexture;
  typedef SRenderMaterialColorOverrideData SColor;

  inline SRenderMaterialOverrideData() {}
  SRenderMaterialOverrideData(const SRenderMaterialOverrideData& other);

  rstl::vector< STexture > mTextures;
  rstl::vector< SColor > mColors;
  rstl::vector< rstl::rc_ptr< IRenderMaterialCustomOverrideData > > mOthers;
};
CHECK_SIZEOF(SRenderMaterialOverrideData, 0x30);

struct SRenderDepthBiasOverrideData {
  rstl::optional_object< float > x0_; // the type is a guess
};
CHECK_SIZEOF(SRenderDepthBiasOverrideData, 0x8);

// A node that is drawn. Only what others use.
class CRenderSceneNodeProxy : public CSceneNodeProxy {
public:
  CRenderSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                        const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                        const rstl::ncrc_ptr< CRenderSceneNodeData >& data, const CTransform4f& xf,
                        bool active);
  ~CRenderSceneNodeProxy() override;
  void PushTransferData() override;

  void SetGroupId(uchar id);
  inline CRenderSceneNodeData* GetSharedData() const { return mData.get(); } // the name is a guess

  inline uchar GetGroupId() const { return mGroupId; } // the name is a guess
  inline void SetTransform(const CTransform4f& xf) { mTransform = xf; }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  // For another one that is to be drawn alike. The name is a guess.
  inline void CopyDrawFlagsTo(CRenderSceneNodeProxy& other) const {
    other.x92_ = x92_;
    other.x90_ = x90_;
  }
  inline void Set92(ushort value) { x92_ = value; }
  inline void Set90(int bit, bool on) { x90_ = uchar((x90_ & ~(1 << bit)) | (on << bit)); }
  inline void AddFlags90(uchar bits) { x90_ |= bits; }

private:
  rstl::ncrc_ptr< CRenderSceneNodeData > mData;
  CTransform4f mTransform;
  uchar x90_;
  ushort x92_;
  uchar mGroupId;
};
CHECK_SIZEOF(CRenderSceneNodeProxy, 0x98);
