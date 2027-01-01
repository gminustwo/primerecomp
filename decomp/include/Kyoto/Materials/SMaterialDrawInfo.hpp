#pragma once

#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// What a material has to know about the draw it is applied for.
struct SMaterialDrawInfo {
  SMaterialDrawInfo();
  SMaterialDrawInfo(EMaterialTechnique technique, EMaterialPass pass,
                    const CGraphicsVertexBufferToken* instances, uint instanceCount,
                    uint firstInstance);
  SMaterialDrawInfo(EMaterialTechnique technique, EMaterialPass pass,
                    const SVertexBufferBindDesc& instances, uint instanceCount,
                    uint firstInstance);

  void SetIndexData(int firstIndex, int indexCount);
  void SetVertexData(int firstVertex);
  void SetInstanceData(const CGraphicsVertexBufferToken* instances, uint instanceCount,
                       uint firstInstance);

  bool IsInstanced() const;
  bool HasInstanceBuffer() const;

  EMaterialTechnique mTechnique;
  EMaterialPass mPass;
  SVertexBufferBindDesc mInstances;
  uint mInstanceCount;
  uint mFirstInstance;
  // The names of these three are guesses.
  int mFirstIndex;
  int mIndexCount;
  int mFirstVertex;
  // The state from before the material changed it.
  rstl::optional_object< CGraphicsState > mPreviousState;
};
CHECK_SIZEOF(SMaterialDrawInfo, 0x158);
CHECK_OFFSETOF(SMaterialDrawInfo, mPreviousState, 0x3c);
