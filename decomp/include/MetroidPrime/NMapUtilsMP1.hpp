#pragma once

#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiCamera;
class CStateManager;
class IWorldMP1;

// What the maps share. Most values' names are from the GameCube game's CAutoMapper.
namespace NMapUtilsMP1 {

enum EInstruction {
  kI_PanToArea,
  kI_PanToWorld,
  kI_SwitchToUniverse,
  kI_SwitchToWorld,
  kI_ShowBeacon,
  kI_ZoomIn,
  kI_ZoomOut
};

enum EBeacon { kB_Next, kB_Other }; // guesses

// Bits: in and out. The names are guesses.
enum EZoomState { kZS_None, kZS_In, kZS_Out, kZS_Both };

// One step on the way to a hint: the GameCube game's SAutoMapperHintStep.
class CAutoPilotInstruction {
public:
  CAutoPilotInstruction(EInstruction instruction, uint param, uint param2);

  EInstruction GetInstruction() const;
  uint GetParam() const;
  uint GetParam2() const;
  void SetParam(uint param, uint param2);
  bool GetHasBeenInspected() const;
  void SetHasBeenInspected(bool inspected);

private:
  EInstruction mInstruction;
  uint mParam; // a hint, or the bits of a time
  uint mParam2;
  bool mHasBeenInspected;
};
CHECK_SIZEOF(CAutoPilotInstruction, 0x10);

struct SDrawableBeacon {
  SDrawableBeacon(EBeacon type, float alpha, const CObjectId& world, const CObjectId& area);

  EBeacon mType;
  float mAlpha;
  CObjectId mWorldAssetId;
  CObjectId mAreaAssetId;
};
CHECK_SIZEOF(SDrawableBeacon, 0x28);

CQuaternion get_map_camera_orientation(const CStateManager& mgr);
CTransform4f get_camera_transform_minimap(const CStateManager& mgr, float distance);
float get_base_camera_speed();
float get_camera_speed(const NGuiMapFormat::CMapRenderState& state);
CVector3f get_area_point_of_interest(const IWorldMP1* world, const CObjectId& area);
int get_rotation_icon(const CStateManager& mgr);
int get_stick_icon(float up, float down, float left, float right);
EZoomState get_zoom_state(const CStateManager& mgr);
int get_pan_icon(const CStateManager& mgr);
uint get_hint_beacon_string_table_id(const CObjectId& area, const rstl::list< SDrawableBeacon >& beacons);
void init_auto_pilot_instructions(const CObjectId& world, float beaconTime,
                                  rstl::list< CAutoPilotInstruction >& instructions,
                                  rstl::list< SDrawableBeacon >& beacons);
void set_map_render_dims(const CGuiCamera& camera, NGuiMapFormat::CMapRenderState& state,
                         const rstl::optional_object< rstl::vector< CVector3f > >& window);
float get_min_camera_distance(NGuiMapFormat::EState state);
float get_max_camera_distance(NGuiMapFormat::EState state);

} // namespace NMapUtilsMP1
