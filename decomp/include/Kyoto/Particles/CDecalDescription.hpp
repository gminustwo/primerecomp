#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CAddVarSystem.hpp"
#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CBuildContext;

// What is known only while a decal is read. The names of the members are guesses.
struct SDecalDescriptionContext {
  SDecalDescriptionContext();

  rstl::reserved_vector< CObjectId, 2 > mMaterials; // of the layers
};
CHECK_SIZEOF(SDecalDescriptionContext, 0x24);

// One of a decal's materials. The names of the members are guesses.
struct SDecalMaterialLayer {
  SDecalMaterialLayer();

  rstl::single_ptr< CCustomMaterialDataDescription > mCustomData;
  rstl::single_ptr< CTextureTransformCustomMaterialDataDescription > mTextureTransforms;
  rstl::single_ptr< CToken > mMaterial;
  CObjectId mMaterialId;
};
CHECK_SIZEOF(SDecalMaterialLayer, 0x28);

// What a shot leaves on a wall, as the files describe it. The names in capitals are the ones in the files.
class CDecalDescription {
public:
  CDecalDescription();
  ~CDecalDescription();

  static uint ResType();

  bool Compile(CBuildContext& ctx, SDecalDescriptionContext& context);
  void ClearCompile();

  CElementTypeInt mMSTL; // of the picture: how long it stays, its rotation and size (guesses)
  CElementTypeReal mMSTR;
  CElementTypeReal mMSTW;
  CElementTypeReal mMSTH;
  CElementTypeReal mDUL1;
  CElementTypeReal mDUL2;
  rstl::optional_object< CToken > mDMDL; // the model
  CElementTypeInt mDLFT;
  CElementTypeVector mDMOP;
  CElementTypeVector mDMRT;
  CElementTypeVector mDMSC;
  CElementTypeColor mDMCL;
  uchar mDVVN;
  bool mDMAB : 1;
  bool mDMOO : 1;
  rstl::single_ptr< CAddVarSystem > mSystemVars;
  SDecalMaterialLayer mLayers[2];
};
CHECK_SIZEOF(CDecalDescription, 0xd0);
CHECK_OFFSETOF(CDecalDescription, mDLFT, 0x48);
CHECK_OFFSETOF(CDecalDescription, mLayers, 0x80);
