#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/STonemapParams.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

enum ETonemapChange { kTC_Params, kTC_AutoExposure, kTC_Count = 8 };
typedef rstl::enum_bit_field< ETonemapChange, uchar, kTC_Count > TTonemapChanges;

// How bright the picture is shown. The names of the fields are guesses.
class CTonemapContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CTonemapContextSceneNodeCreateData(const char* name, const STonemapParams& params);

  STonemapParams mParams;
};
CHECK_SIZEOF(CTonemapContextSceneNodeCreateData, 0x20);

class CTonemapContextSceneNodeData : public CContextSceneNodeData {
public:
  CTonemapContextSceneNodeData();

  TTonemapChanges mChanges;
  STonemapParams mParams;
  bool mAutoExposure;
  CColor4f mAverageRadiance; // goes back to the game
};
CHECK_SIZEOF(CTonemapContextSceneNodeData, 0x40);

class CTonemapContextSceneNode : public CContextSceneNode {
public:
  CTonemapContextSceneNode(CScene& scene, TNodeId id, const CTonemapContextSceneNodeCreateData& createData,
                           const rstl::ncrc_ptr< CTonemapContextSceneNodeData >& data);
  ~CTonemapContextSceneNode() override;
  void PullTransferData(CScene& scene) override;

  inline const STonemapParams& GetTonemapParams() const { return mParams; }
  inline bool GetEnableAutoExposure() const { return mAutoExposure; }
  inline void SetFrameAverageRadiance(const CColor4f& radiance) { mAverageRadiance = radiance; }

private:
  STonemapParams mParams;
  bool mAutoExposure;
  CColor4f mAverageRadiance;
};
CHECK_SIZEOF(CTonemapContextSceneNode, 0x60);
