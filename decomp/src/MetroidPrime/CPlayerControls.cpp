#include "MetroidPrime/CPlayerControls.hpp"

#include "Kyoto/NCompileTimeCRC32.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlAnd.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlDebugMenuBoolean.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlMultiply.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlNegativeOne.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOne.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlOr.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlPhysical.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicControlZero.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameControlsContainer.hpp"
#include "MetroidPrime/Typedefs/DynamicControl/IDynamicControl.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserve_more.hpp"
#include "rstl/string.hpp"

using NControlCommands::ECommand;

// The names in here that no symbol of the game tells are guesses.
typedef rstl::vector< CPlayerControls > TControls;
typedef TSLdrVector< SLdrControlCommandMapping > TMappings;
typedef rstl::rc_ptr< STypedefInterfaceProperties > TProperties;

static const int skPlayerCount = 16;

static rstl::rc_ptr< IDynamicControl > sNoControl;
static TControls sControls; // of the container that counts; the first one is the default
// By player. What is chosen counts from the next SyncScriptedChanges on.
static rstl::vector< CDataEnumValue > sCurrentSchemes;
static rstl::vector< CDataEnumValue > sNextSchemes;
static rstl::vector< CDataEnumValue > sPendingSchemes; // chosen while there was no container
static rstl::vector< TSLdrVector< CDataEnumValue > > sMappingSchemes; // for sCommandMappings
static rstl::key_value_vector< float, const SLdrGameControlsContainer* > sContainers;
static rstl::key_value_vector< CDataEnumValue, float > sScriptedReals;
static rstl::key_value_vector< CDataEnumValue, float > sPreviousScriptedReals;
static rstl::key_value_vector< CDataEnumValue, float > sScriptedRealChanges;
static rstl::key_value_vector< float, rstl::rc_ptr< CPlayerControls::TCommandMappings > > sCommandMappings;
static CMayaSpline sNoSpline;
static rstl::optional_object< CPlayerControls > sDefaultControls;

static inline TControls::iterator FindControls(TControls& controls, const CDataEnumValue& scheme) {
  TControls::iterator at = controls.begin();
  while (at != controls.end() && !(at->GetControlScheme() == scheme)) {
    ++at;
  }
  return at;
}

// Keeps the value that the key has already, if any.
template < typename V >
static inline void InsertNew(rstl::key_value_vector< CDataEnumValue, V >& to, const CDataEnumValue& key, const V& value) {
  typedef rstl::vector< CDataEnumValue > TKeys;
  const TKeys::iterator at = rstl::lower_bound(to.keys().begin(), to.keys().end(), key, rstl::less< CDataEnumValue >());
  const typename rstl::vector< V >::iterator valueAt = to.values().begin() + (at - to.keys().begin());
  if (at == to.keys().end() || key < *at) {
    to.keys().insert_into(at, 1, rstl::const_counting_iterator< CDataEnumValue >(&key, 0));
    to.values().insert_into(valueAt, 1, rstl::const_counting_iterator< V >(&value, 0));
  }
}

// The same, and makes room only when it is needed.
static inline void InsertNewControl(rstl::key_value_vector< CDataEnumValue, rstl::rc_ptr< SLdrIDynamicControl > >& to,
                                    const CDataEnumValue& key, const rstl::rc_ptr< SLdrIDynamicControl >& value) {
  if (rstl::binary_find(to.keys().begin(), to.keys().end(), key, rstl::less< CDataEnumValue >()) == to.keys().end()) {
    rstl::reserve_by_doubling(to, ulong(long(to.size())) + 1, 1);
    to.insert_sorted(key, value);
  }
}

// The default controls: a command and what it reads.
namespace {
struct SMapping {
  SLdrControlCommandMapping mMapping;

  inline SMapping(const TProperties& control, ECommand command) {
    mMapping.x8_ = control;
    mMapping.x0_ = NControlCommands::GetDataEnumValueForCommand(command);
  }
};

inline TProperties Physical(int control) {
  rstl::rc_ptr< SLdrDynamicControlPhysical > properties = rstl::make_rc_ptr< SLdrDynamicControlPhysical >();
  properties->mPhysicalControlEnum = ELdrPhysicalControlEnum(control);
  return properties;
}

template < typename T >
inline TProperties OfTwo(const TProperties& first, const TProperties& second) {
  rstl::rc_ptr< T > properties = rstl::make_rc_ptr< T >();
  properties->mFirst = first;
  properties->mSecond = second;
  return properties;
}

// -1 when the option is on, else 1.
inline TProperties SignOfOption(const rstl::string& name) {
  rstl::rc_ptr< SLdrDynamicControlDebugMenuBoolean > properties =
      rstl::make_rc_ptr< SLdrDynamicControlDebugMenuBoolean >();
  properties->mAddToDebugMenu = false;
  properties->mValue = true;
  properties->mName = name;
  properties->mWhenEqual = rstl::make_rc_ptr< SLdrDynamicControlNegativeOne >();
  properties->mOtherwise = rstl::make_rc_ptr< SLdrDynamicControlOne >();
  return properties;
}

struct SPhysicalMapping : SMapping {
  SPhysicalMapping(int control, ECommand command) : SMapping(Physical(control), command) {}
};
struct SInvertibleMapping : SMapping {
  SInvertibleMapping(const rstl::string& option, int control, ECommand command)
  : SMapping(OfTwo< SLdrDynamicControlMultiply >(Physical(control), SignOfOption(option)), command) {}
};
struct SBothMapping : SMapping {
  SBothMapping(int first, int second, ECommand command)
  : SMapping(OfTwo< SLdrDynamicControlAnd >(Physical(first), Physical(second)), command) {}
};
struct SEitherMapping : SMapping {
  SEitherMapping(int first, int second, ECommand command)
  : SMapping(OfTwo< SLdrDynamicControlOr >(Physical(first), Physical(second)), command) {}
};

inline void Add(TMappings& mappings, SMapping&& mapping) { mappings.push_back(rstl::move(mapping.mMapping)); }

template < typename T >
inline void AddConstant(TMappings& mappings, ECommand command) {
  SLdrControlCommandMapping mapping;
  mapping.x8_ = rstl::make_rc_ptr< T >();
  mapping.x0_ = NControlCommands::GetDataEnumValueForCommand(command);
  mappings.push_back(rstl::move(mapping));
}
} // namespace

static CPlayerControls& GetDefaultControls() {
  if (!sDefaultControls.valid()) {
    SLdrGameControls properties;
    properties.x0_ = CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("6d96df95-2399-4504-a275-c0b74fabd52b"));
    TMappings mappings;
    mappings.reserve(72);
    AddConstant< SLdrDynamicControlOne >(mappings, ECommand(0x8b));
    Add(mappings, SPhysicalMapping(0x24, ECommand(0x8c)));
    Add(mappings, SPhysicalMapping(0xf, ECommand(0x8d)));
    Add(mappings, SPhysicalMapping(0x12, ECommand(0x8e)));
    Add(mappings, SPhysicalMapping(0x26, ECommand(0x8f)));
    AddConstant< SLdrDynamicControlZero >(mappings, ECommand(0x90));
    Add(mappings, SInvertibleMapping(rstl::string_l("Misc/Game Options/Camera Invert XAxis"), 0x18, ECommand(0x91)));
    Add(mappings, SInvertibleMapping(rstl::string_l("Misc/Game Options/Camera Invert YAxis"), 0x15, ECommand(0x92)));
    Add(mappings, SBothMapping(0x2b, 0x2c, ECommand(0x93)));
    Add(mappings, SPhysicalMapping(0x1c, ECommand(0x94)));
    Add(mappings, SPhysicalMapping(0x20, ECommand(0x95)));
    Add(mappings, SPhysicalMapping(0x27, ECommand(0x96)));
    Add(mappings, SEitherMapping(0x10, 0x1b, ECommand(0x97)));
    Add(mappings, SEitherMapping(0x11, 0x1c, ECommand(0x98)));
    Add(mappings, SEitherMapping(0x14, 0x1d, ECommand(0x99)));
    Add(mappings, SEitherMapping(0x13, 0x1e, ECommand(0x9a)));
    Add(mappings, SPhysicalMapping(0x1f, ECommand(0x9b)));
    Add(mappings, SPhysicalMapping(0x25, ECommand(0x9c)));
    Add(mappings, SPhysicalMapping(0x20, ECommand(0x9d)));
    Add(mappings, SPhysicalMapping(0x24, ECommand(0x9e)));
    Add(mappings, SBothMapping(0x26, 0x23, ECommand(0x9f)));
    Add(mappings, SPhysicalMapping(0x22, ECommand(0xa0)));
    Add(mappings, SPhysicalMapping(0x19, ECommand(0xa1)));
    Add(mappings, SPhysicalMapping(0x1a, ECommand(0xa2)));
    Add(mappings, SPhysicalMapping(0x23, ECommand(0xa3)));
    Add(mappings, SBothMapping(0x2b, 0x2c, ECommand(0xa4)));
    Add(mappings, SPhysicalMapping(0x21, ECommand(0xa5)));
    Add(mappings, SBothMapping(0x2b, 0x26, ECommand(0xa6)));
    Add(mappings, SPhysicalMapping(0x20, ECommand(0xa7)));
    Add(mappings, SPhysicalMapping(0x22, ECommand(0xa8)));
    Add(mappings, SPhysicalMapping(0x23, ECommand(0xa9)));
    Add(mappings, SPhysicalMapping(0x24, ECommand(0xaa)));
    Add(mappings, SBothMapping(0x2c, 0x25, ECommand(0xab)));
    Add(mappings, SBothMapping(0x2c, 0x1d, ECommand(0xac)));
    Add(mappings, SBothMapping(0x2c, 0x1e, ECommand(0xad)));
    Add(mappings, SBothMapping(0x2c, 0x1b, ECommand(0xae)));
    Add(mappings, SBothMapping(0x2c, 0x1c, ECommand(0xaf)));
    Add(mappings, SBothMapping(0x24, 0x1c, ECommand(0xb0)));
    Add(mappings, SPhysicalMapping(0x1b, ECommand(0xb1)));
    Add(mappings, SPhysicalMapping(0x1d, ECommand(0xb2)));
    Add(mappings, SPhysicalMapping(0x1e, ECommand(0xb3)));
    Add(mappings, SPhysicalMapping(0x1c, ECommand(0xb4)));
    Add(mappings, SPhysicalMapping(0x1f, ECommand(0xb5)));
    Add(mappings, SPhysicalMapping(0x10, ECommand(0xb6)));
    Add(mappings, SPhysicalMapping(0x11, ECommand(0xb7)));
    Add(mappings, SPhysicalMapping(0x14, ECommand(0xb8)));
    Add(mappings, SPhysicalMapping(0x13, ECommand(0xb9)));
    Add(mappings, SPhysicalMapping(0x1b, ECommand(0xba)));
    Add(mappings, SPhysicalMapping(0x1c, ECommand(0xbb)));
    Add(mappings, SPhysicalMapping(0x1d, ECommand(0xbc)));
    Add(mappings, SPhysicalMapping(0x1e, ECommand(0xbd)));
    Add(mappings, SPhysicalMapping(0x16, NControlCommands::kC_CameraUp));
    Add(mappings, SPhysicalMapping(0x17, NControlCommands::kC_CameraDown));
    Add(mappings, SPhysicalMapping(0x1a, NControlCommands::kC_CameraLeft));
    Add(mappings, SPhysicalMapping(0x19, NControlCommands::kC_CameraRight));
    Add(mappings, SPhysicalMapping(0x27, ECommand(0xc2)));
    Add(mappings, SPhysicalMapping(0x28, ECommand(0xc3)));
    Add(mappings, SPhysicalMapping(0x20, ECommand(0xc4)));
    Add(mappings, SPhysicalMapping(0x1f, ECommand(0xc5)));
    Add(mappings, SPhysicalMapping(0x21, ECommand(0xc6)));
    Add(mappings, SPhysicalMapping(0x22, ECommand(0xc7)));
    Add(mappings, SPhysicalMapping(0x23, ECommand(0xc8)));
    Add(mappings, SPhysicalMapping(0x25, ECommand(0xc9)));
    Add(mappings, SPhysicalMapping(0x24, ECommand(0xca)));
    Add(mappings, SPhysicalMapping(0x26, ECommand(0xcb)));
    Add(mappings, SPhysicalMapping(0x2b, ECommand(0xcc)));
    Add(mappings, SPhysicalMapping(0x2c, NControlCommands::kC_RecenterCamera));
    Add(mappings, SPhysicalMapping(0xf, ECommand(0xce)));
    Add(mappings, SPhysicalMapping(0x12, ECommand(0xcf)));
    Add(mappings, SPhysicalMapping(0x15, ECommand(0xd0)));
    Add(mappings, SPhysicalMapping(0x18, ECommand(0xd1)));
    Add(mappings, SPhysicalMapping(0x8a, ECommand(0xd2)));
    properties.x30_ = rstl::move(mappings);
    sDefaultControls.assign(CPlayerControls(properties, 0));
    sDefaultControls->InitializeDynamicControlMap();
  }
  return *sDefaultControls;
}

void CPlayerControls::InitializePlayerControls() {
  sControls.clear();
  if (!sContainers.empty()) {
    if (const SLdrGameControlsContainer* const container = sContainers.values()[ulong(sContainers.values().size() - 1)]) {
      ConstructGameControls(*container);
    }
  }
  if (sControls.empty()) {
    sControls.reserve(1);
    sControls.push_back(GetDefaultControls());
  }

  if (sPendingSchemes.empty()) {
    sCurrentSchemes.resize(skPlayerCount, GetDefaultControlScheme());
  } else {
    sCurrentSchemes.swap(sPendingSchemes);
  }
  for (ulong i = 0; i < skPlayerCount; ++i) {
    CDataEnumValue& scheme = sCurrentSchemes[i];
    const TControls::iterator controls = FindControls(sControls, scheme);
    if (scheme == CDataEnumValue::Invalid() || controls == sControls.end()) {
      scheme = GetDefaultControlScheme();
    }
  }
  sNextSchemes = sCurrentSchemes;
}

void CPlayerControls::ConstructGameControls(const SLdrGameControlsContainer& container) {
  int baseCount = 0;
  int count = 0;
  for (const SLdrGameControls& properties : container.x0_) {
    baseCount += properties.x80_;
    count += !properties.x80_;
  }
  TControls bases; // only there for others to build on
  bases.reserve(ulong(baseCount));
  sControls.reserve(ulong(count));
  for (const SLdrGameControls& properties : container.x0_) {
    if (properties.x80_) {
      bases.push_back(CPlayerControls(properties, 0));
    } else {
      sControls.push_back(CPlayerControls(properties, 0));
    }
  }

  for (CPlayerControls& controls : sControls) {
    RecursivelyInsertUndefinedPlayerControls(controls, bases, 0);
    if (!controls.mProperties.x80_) {
      controls.InsertUndefinedPlayerControls(GetDefaultControls());
      controls.InitializeDynamicControlMap();
      controls.InitializeCommandImageVector(container.x28_);
    }
  }
}

const CDataEnumValue& CPlayerControls::GetDefaultControlScheme() {
  return sControls.empty() ? CDataEnumValue::Invalid() : sControls.front().GetControlScheme();
}

void CPlayerControls::ShutdownPlayerControls() {
  sControls = TControls();
  sDefaultControls.clear();
  sCurrentSchemes = rstl::vector< CDataEnumValue >();
  sNextSchemes = rstl::vector< CDataEnumValue >();
  sPendingSchemes = rstl::vector< CDataEnumValue >();
  sContainers = rstl::key_value_vector< float, const SLdrGameControlsContainer* >();
  sScriptedReals = rstl::key_value_vector< CDataEnumValue, float >();
  sPreviousScriptedReals = rstl::key_value_vector< CDataEnumValue, float >();
  sScriptedRealChanges = rstl::key_value_vector< CDataEnumValue, float >();
  sCommandMappings = rstl::key_value_vector< float, rstl::rc_ptr< TCommandMappings > >();
  sMappingSchemes = rstl::vector< TSLdrVector< CDataEnumValue > >();
}

void CPlayerControls::ClearPlayerControls() { sControls = TControls(); }

const CPlayerControls& CPlayerControls::GetPlayerControlsForControlScheme(const CDataEnumValue& scheme) {
  const TControls::iterator at = FindControls(sControls, scheme);
  if (at != sControls.end()) {
    return *at;
  }
  static const CPlayerControls skNoControls;
  return skNoControls;
}

CPlayerControls::~CPlayerControls() {}

CPlayerControls& CPlayerControls::PlayerControlsForControlScheme(const CDataEnumValue& scheme) {
  return const_cast< CPlayerControls& >(GetPlayerControlsForControlScheme(scheme));
}

void CPlayerControls::InsertControlCommandMappings(float priority, const rstl::rc_ptr< TCommandMappings >& mappings,
                                                   const rstl::vector< CDataEnumValue, SLdrAllocator >& schemes) {
  rstl::reserve_by_doubling(sCommandMappings, ulong(long(sCommandMappings.size())) + 1, 1);
  const rstl::vector< float >::iterator first = sCommandMappings.keys().begin();
  const long index =
      rstl::lower_bound(first, sCommandMappings.keys().end(), priority, rstl::less< float >()) - first;
  sCommandMappings.insert_sorted(priority, mappings);
  rstl::reserve_more(sMappingSchemes, 1);
  sMappingSchemes.insert_into(sMappingSchemes.begin() + index, 1,
                              rstl::const_counting_iterator< TSLdrVector< CDataEnumValue > >(&schemes, 0));
}

void CPlayerControls::RemoveControlCommandMappings(const rstl::rc_ptr< TCommandMappings >& mappings) {
  rstl::vector< rstl::rc_ptr< TCommandMappings > >& all = sCommandMappings.values();
  const rstl::vector< rstl::rc_ptr< TCommandMappings > >::iterator at = rstl::find(all.begin(), all.end(), mappings);
  if (at != all.end()) {
    const long index = at - all.begin();
    sCommandMappings.keys().erase(sCommandMappings.keys().begin() + index);
    all.erase(at);
    sMappingSchemes.erase(sMappingSchemes.begin() + index);
  }
}

void CPlayerControls::InsertGameControlsContainer(float priority, const SLdrGameControlsContainer& container) {
  rstl::reserve_by_doubling(sContainers, ulong(long(sContainers.size())) + 1, 1);
  const SLdrGameControlsContainer* added = &container;
  sContainers.insert_sorted(priority, rstl::move(added));
  if (sContainers.values()[ulong(sContainers.values().size() - 1)] == &container) {
    ClearPlayerControls();
    InitializePlayerControls();
  }
}

void CPlayerControls::RemoveGameControlsContainer(const SLdrGameControlsContainer& container) {
  if (RemoveGameControlsContainerAndGetInvalidationState(container)) {
    // For the containers to come.
    sCurrentSchemes.swap(sPendingSchemes);
    InitializePlayerControls();
  }
}

bool CPlayerControls::RemoveGameControlsContainerAndGetInvalidationState(const SLdrGameControlsContainer& container) {
  rstl::vector< const SLdrGameControlsContainer* >& all = sContainers.values();
  const rstl::vector< const SLdrGameControlsContainer* >::iterator at = rstl::find(all.begin(), all.end(), &container);
  if (at != all.end()) {
    const long index = at - all.begin();
    sContainers.keys().erase(sContainers.keys().begin() + index);
    all.erase(at);
    if (index == sContainers.size()) {
      ClearPlayerControls();
      return true;
    }
  }
  return false;
}

bool CPlayerControls::RemoveGameControlsContainerWithoutReinitialization(const SLdrGameControlsContainer& container) {
  return RemoveGameControlsContainerAndGetInvalidationState(container);
}

const CDataEnumValue& CPlayerControls::GetCurrentControlScheme(int player) {
  return player >= 0 && player < sCurrentSchemes.size() ? sCurrentSchemes[ulong(player)] : GetDefaultControlScheme();
}

void CPlayerControls::SetCurrentControlScheme(int player, const CDataEnumValue& scheme) {
  if (player < 0 || player >= skPlayerCount) {
    return;
  }
  if (!sContainers.empty()) {
    sNextSchemes[ulong(player)] =
        FindControls(sControls, scheme) == sControls.end() ? GetDefaultControlScheme() : scheme;
  } else {
    if (sPendingSchemes.empty()) {
      sPendingSchemes.resize(skPlayerCount, GetDefaultControlScheme());
    }
    sPendingSchemes[ulong(player)] = scheme;
  }
}

void CPlayerControls::OverrideCommandImage(const CDataEnumValue& scheme, const CDataEnumValue& command,
                                           const CObjectId& image) {
  const TControls::iterator controls = FindControls(sControls, scheme);
  if (controls == sControls.end() || sContainers.empty()) {
    return;
  }
  const SLdrGameControlsContainer* const container = sContainers.values()[ulong(sContainers.values().size() - 1)];
  if (container == nullptr) {
    return;
  }
  const TSLdrVector< CDataEnumValue >& commands = container->x28_;
  const TSLdrVector< CDataEnumValue >::const_iterator at = rstl::find(commands.begin(), commands.end(), command);
  if (at != commands.end() && controls->mCommandImageVector) {
    (*controls->mCommandImageVector)[ulong(at - commands.begin())] = image;
  }
}

CPlayerControls::CPlayerControls() : mControlSplines() {}

CPlayerControls::CPlayerControls(const SLdrGameControls& properties, uint)
: mProperties(SLdrGameControls::MakeCopy(properties)), mControlSplines() {
  for (int i = 0; i < properties.x30_.size(); ++i) {
    const SLdrControlCommandMapping& mapping = properties.x30_[ulong(i)];
    InsertNewControl(mControlProperties, mapping.x0_,
                     reinterpret_cast< const rstl::rc_ptr< SLdrIDynamicControl >& >(mapping.x8_));
  }
  mCommandImages.reserve(ulong(properties.x58_.size()));
  for (int i = 0; i < properties.x58_.size(); ++i) {
    const SLdrCommandImageMapping& mapping = properties.x58_[ulong(i)];
    InsertNew(mCommandImages, mapping.x0_, mapping.x4_);
  }
}

CPlayerControls::CPlayerControls(const CPlayerControls& other)
: mProperties(SLdrGameControls::MakeCopy(other.mProperties))
, mControlProperties(other.mControlProperties)
, mCommandImages(other.mCommandImages)
, mCommandImageVector(other.mCommandImageVector)
, mControls(other.mControls)
, mControlSplines(other.mControlSplines) {}

void CPlayerControls::InsertUndefinedPlayerControls(const CPlayerControls& other) {
  for (ulong i = 0; i < ulong(long(other.mControlProperties.size())); ++i) {
    InsertNewControl(mControlProperties, other.mControlProperties.keys()[i], other.mControlProperties.values()[i]);
  }
  for (ulong i = 0; i < ulong(long(other.mCommandImages.size())); ++i) {
    const CDataEnumValue& command = other.mCommandImages.keys()[i];
    const CObjectId& image = other.mCommandImages.values()[i];
    rstl::reserve_by_doubling(mCommandImages, ulong(long(mCommandImages.size())) + 1, 1);
    InsertNew(mCommandImages, command, image);
  }
}

void CPlayerControls::RecursivelyInsertUndefinedPlayerControls(CPlayerControls& controls, TControls& bases, int depth) {
  for (const CDataEnumValue& parent : controls.mProperties.x8_) {
    // More steps than there are controls: they are each other's parents.
    if (bases.size() + sControls.size() < depth) {
      continue;
    }
    const TControls::iterator base = FindControls(bases, parent);
    if (base != bases.end()) {
      RecursivelyInsertUndefinedPlayerControls(*base, bases, depth + 1);
      controls.InsertUndefinedPlayerControls(*base);
    } else if (FindControls(sControls, parent) != sControls.end()) {
      // The game goes on with the end of the bases, not with the controls that it found.
      RecursivelyInsertUndefinedPlayerControls(*base, sControls, depth + 1);
      controls.InsertUndefinedPlayerControls(*base);
    }
  }
  controls.mProperties.x8_.clear();
}

void CPlayerControls::InitializeDynamicControlMap() {
  mControls.resize(ulong(long(mControlProperties.size())), rstl::rc_ptr< IDynamicControl >());
  for (ulong i = 0; i < ulong(long(sMappingSchemes.size())); ++i) {
    const TSLdrVector< CDataEnumValue >& schemes = sMappingSchemes[i];
    if (rstl::find(schemes.begin(), schemes.end(), mProperties.x0_) == schemes.end()) {
      continue;
    }
    const rstl::rc_ptr< TCommandMappings >& mappings = sCommandMappings.values()[i];
    rstl::reserve_by_doubling(mControlProperties,
                              ulong(long(mControlProperties.size())) + ulong(long(mappings->size())),
                              ulong(long(mappings->size())));
    rstl::reserve_by_doubling(mControls, ulong(long(mControls.size())) + ulong(long(mappings->size())),
                              ulong(long(mappings->size())));
    for (ulong j = 0; j < ulong(long(mappings->size())); ++j) {
      const int count = mControlProperties.size();
      rstl::rc_ptr< SLdrIDynamicControl >& properties =
          mControlProperties.insert_unique_sorted(mappings->keys()[j], rstl::rc_ptr< SLdrIDynamicControl >());
      const long index = &properties - mControlProperties.values().data();
      if (count != mControlProperties.size()) {
        mControls.insert_into(mControls.begin() + index, 1,
                              rstl::const_counting_iterator< rstl::rc_ptr< IDynamicControl > >(&mappings->values()[j], 0));
      } else if (!mControls[ulong(index)] && mappings->values()[j]) {
        mControls[ulong(index)] = mappings->values()[j];
      }
    }
  }
  for (ulong i = 0; i < ulong(long(mControlProperties.size())); ++i) {
    const rstl::rc_ptr< SLdrIDynamicControl >& properties = mControlProperties.values()[i];
    if (properties && !mControls[i]) {
      const rstl::auto_ptr< IDynamicControl > control = IDynamicControl::BuildFromScriptData(properties);
      mControls[i].reset(control.owns() ? control.release() : nullptr);
    }
  }
}

void CPlayerControls::InitializeCommandImageVector(const rstl::vector< CDataEnumValue, SLdrAllocator >& commands) {
  mCommandImageVector = rstl::make_ncrc_ptr< rstl::vector< CObjectId > >();
  mCommandImageVector->reserve(ulong(commands.size()));
  for (const CDataEnumValue& command : commands) {
    const CObjectId* const image = mCommandImages.find_sorted(command);
    mCommandImageVector->push_back(image != nullptr ? *image : CObjectId::Invalid());
  }
}

const CMayaSpline& CPlayerControls::GetControlSpline(NControlCommands::EControlSpline spline) const {
  return uint(spline) < mControlSplines.size() ? mControlSplines[uint(spline)] : sNoSpline;
}

CMayaSpline& CPlayerControls::ControlSpline(NControlCommands::EControlSpline spline) const {
  return const_cast< CMayaSpline& >(GetControlSpline(spline));
}

const rstl::rc_ptr< IDynamicControl >& CPlayerControls::GetDynamicControl(const CDataEnumValue& command) const {
  const TCommands& commands = mControlProperties.keys();
  const TCommands::const_iterator at =
      rstl::binary_find(commands.begin(), commands.end(), command, rstl::less< CDataEnumValue >());
  return at == commands.end() ? sNoControl : GetDynamicControl(at);
}

const rstl::rc_ptr< IDynamicControl >& CPlayerControls::GetDynamicControl(TCommands::const_iterator command) const {
  return mControls[ulong(command - mControlProperties.keys().begin())];
}

float CPlayerControls::GetScriptedRealForId(const CDataEnumValue& id) {
  const float* const value = sScriptedReals.find_sorted(id);
  return value != nullptr ? *value : 0.f;
}

float CPlayerControls::GetPreviousScriptedRealForId(const CDataEnumValue& id) {
  const float* const value = sPreviousScriptedReals.find_sorted(id);
  return value != nullptr ? *value : 0.f;
}

void CPlayerControls::SetScriptedRealForId(const CDataEnumValue& id, float value) {
  rstl::reserve_by_doubling(sScriptedRealChanges, ulong(long(sScriptedRealChanges.size())) + 1, 1);
  sScriptedRealChanges.insert_or_assign(id, value);
}

void CPlayerControls::SyncScriptedChanges() {
  sPreviousScriptedReals = sScriptedReals;
  while (!sScriptedRealChanges.empty()) {
    rstl::reserve_by_doubling(sScriptedReals, ulong(long(sScriptedReals.size())) + 1, 1);
    sScriptedReals.insert_or_assign(sScriptedRealChanges.keys()[ulong(sScriptedRealChanges.keys().size() - 1)],
                                    sScriptedRealChanges.values()[ulong(sScriptedRealChanges.values().size() - 1)]);
    sScriptedRealChanges.keys().pop_back();
    sScriptedRealChanges.values().pop_back();
  }
  sCurrentSchemes = sNextSchemes;
}
