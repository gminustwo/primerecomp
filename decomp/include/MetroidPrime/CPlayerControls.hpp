#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControls.hpp"
#include "rstl/array.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

class IDynamicControl;
struct SLdrGameControlsContainer;
struct SLdrIDynamicControl;

namespace NControlCommands {
enum EControlSpline : int;
}

// Which part of the controller does what in one control scheme. The game's data has them in containers, of which the one with the
// highest priority counts; without any there are default controls.
class CPlayerControls {
public:
  typedef rstl::key_value_vector< CDataEnumValue, rstl::rc_ptr< IDynamicControl > > TCommandMappings; // guess
  typedef rstl::vector< CDataEnumValue > TCommands;                                                   // guess

  CPlayerControls();
  CPlayerControls(const SLdrGameControls& properties, uint);
  CPlayerControls(const CPlayerControls& other);
  CPlayerControls(CPlayerControls&& other) = default;
  ~CPlayerControls();
  CPlayerControls& operator=(CPlayerControls&& other) = default;

  static void InitializePlayerControls();
  static void ConstructGameControls(const SLdrGameControlsContainer& container);
  static void ShutdownPlayerControls();
  static void ClearPlayerControls();

  static const CDataEnumValue& GetDefaultControlScheme();
  static const CDataEnumValue& GetCurrentControlScheme(int player);
  // Without any container the scheme waits for one.
  static void SetCurrentControlScheme(int player, const CDataEnumValue& scheme);
  static const CPlayerControls& GetPlayerControlsForControlScheme(const CDataEnumValue& scheme);
  static CPlayerControls& PlayerControlsForControlScheme(const CDataEnumValue& scheme);

  static void InsertGameControlsContainer(float priority, const SLdrGameControlsContainer& container);
  static void RemoveGameControlsContainer(const SLdrGameControlsContainer& container);
  // Whether it was the one that counted: then there are no controls until they are initialized again.
  static bool RemoveGameControlsContainerAndGetInvalidationState(const SLdrGameControlsContainer& container);
  static bool RemoveGameControlsContainerWithoutReinitialization(const SLdrGameControlsContainer& container);
  // Controls that a scheme doesn't have itself.
  static void InsertControlCommandMappings(float priority, const rstl::rc_ptr< TCommandMappings >& mappings,
                                           const rstl::vector< CDataEnumValue, SLdrAllocator >& schemes);
  static void RemoveControlCommandMappings(const rstl::rc_ptr< TCommandMappings >& mappings);
  static void OverrideCommandImage(const CDataEnumValue& scheme, const CDataEnumValue& command, const CObjectId& image);

  // Numbers that scripts set for controls to read. What was set counts from the next SyncScriptedChanges on.
  static float GetScriptedRealForId(const CDataEnumValue& id);
  static float GetPreviousScriptedRealForId(const CDataEnumValue& id);
  static void SetScriptedRealForId(const CDataEnumValue& id, float value);
  static void SyncScriptedChanges();

  const CMayaSpline& GetControlSpline(NControlCommands::EControlSpline spline) const;
  CMayaSpline& ControlSpline(NControlCommands::EControlSpline spline) const;
  const rstl::rc_ptr< IDynamicControl >& GetDynamicControl(const CDataEnumValue& command) const;
  // For one of the commands that GetCommands has.
  const rstl::rc_ptr< IDynamicControl >& GetDynamicControl(TCommands::const_iterator command) const;

  // The game inlines these; the names are guesses.
  inline const CDataEnumValue& GetControlScheme() const { return mProperties.x0_; }
  // Null when the command has none.
  inline const CObjectId* GetCommandImage(const CDataEnumValue& command) const { return mCommandImages.find_sorted(command); }
  inline const TCommands& GetCommands() const { return mControlProperties.keys(); }
  inline const rstl::ncrc_ptr< rstl::vector< CObjectId > >& GetCommandImageVector() const { return mCommandImageVector; }

  // Takes over what these controls don't have.
  void InsertUndefinedPlayerControls(const CPlayerControls& other);
  static void RecursivelyInsertUndefinedPlayerControls(CPlayerControls& controls, rstl::vector< CPlayerControls >& bases,
                                                       int depth);
  void InitializeDynamicControlMap();
  void InitializeCommandImageVector(const rstl::vector< CDataEnumValue, SLdrAllocator >& commands);

private:
  SLdrGameControls mProperties;
  rstl::key_value_vector< CDataEnumValue, rstl::rc_ptr< SLdrIDynamicControl > > mControlProperties;
  rstl::key_value_vector< CDataEnumValue, CObjectId > mCommandImages;
  rstl::ncrc_ptr< rstl::vector< CObjectId > > mCommandImageVector; // for the commands that the container lists, in its order
  rstl::vector< rstl::rc_ptr< IDynamicControl > > mControls;       // for mControlProperties
  rstl::array< CMayaSpline, 7 > mControlSplines;                   // by EControlSpline
};
CHECK_SIZEOF(CPlayerControls, 0x280);
