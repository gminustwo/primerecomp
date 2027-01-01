#pragma once

#include "Kyoto/Materials/IFeatureDefinition.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialInstance;
class COutputStream;

namespace NMaterialUtil {

class CSimpleFeatureInstance;

// The options of a set's features in a row: a bit for each, on for those that are selected.
typedef rstl::bit_vector< rstl::reserved_vector< uint, 64 > > TFeatureOptionValues;
// The same while it isn't known which will be.
typedef rstl::reserved_vector< rstl::optional_object< bool >, 256 > TFeatureOptionAvailability;
CHECK_SIZEOF(TFeatureOptionValues, 0x108);
CHECK_SIZEOF(TFeatureOptionAvailability, 0x204);

// When the option of a feature is chosen. The names are guesses.
enum EFeatureDataOrigin {
  kFDO_Static,
  kFDO_DynamicRuntime
};

// In files, before what the feature writes itself.
enum EFeatureInstanceType {
  kFIT_Simple,
  kFIT_Composite,
  kFIT_ExplicitComposite
};

// One call to make when a material is drawn.
struct SFeatureOptionBindVariablesFunc {
  SFeatureOptionBindVariablesFunc();

  TBindVariablesFunc mFunc;
  const IFeatureDefinition* mDefinition;
  uint mOption;
  const TFeatureDataIds* mDataIds;
  rstl::memory_array< const CShaderVariable > mVariables;
  uint mBindingFlags;
};
CHECK_SIZEOF(SFeatureOptionBindVariablesFunc, 0x38);

// A feature as one kind of material uses it.
class IFeatureInstance {
public:
  enum { kNoOption = uint(-1) };

  IFeatureInstance(const rstl::string& name, EFeatureDataOrigin origin, uint optionCount);
  IFeatureInstance(CInputStream& in);

  virtual ~IFeatureInstance();
  virtual void PutTo(COutputStream& out) const;
  virtual EFeatureInstanceType GetType() const = 0;
  virtual const rstl::string& GetOptionName(uint option) const = 0;
  // The option that fits a material, kNoOption when none does. Options may ask for others, whose
  // values are in values.
  virtual uint SelectOption(const CMaterialInstance& material,
                            const TFeatureOptionValues& values) const = 0;
  virtual uint SelectOptionIgnoreRequirements(const CMaterialInstance& material) const = 0;
  virtual uint GetOptionBindFuncReserveCount() const = 0;
  // Takes its own from the front of variables: false when there aren't enough.
  virtual bool
  AccumulateOptionBindVariablesFuncs(rstl::vector< SFeatureOptionBindVariablesFunc >& funcs,
                                     uint option, const TFeatureOptionValues& values,
                                     rstl::memory_array< const CShaderVariable >& variables) const = 0;
  virtual void AccumulateSelectDynamicRuntimeIdFeatureInstancePtrs(
      rstl::vector< const CSimpleFeatureInstance* >& instances) const = 0;
  virtual rstl::optional_object< bool >
  GetOptionAvailability(uint option, const TFeatureOptionAvailability& values) const = 0;

  const rstl::string& GetInstanceName() const;
  inline EFeatureDataOrigin GetOrigin() const { return mOrigin; }
  inline uint GetOptionCount() const { return mOptionCount; }
  inline uchar GetOptionIndexBitCount() const { return mOptionIndexBitCount; }

private:
  rstl::string mName;
  EFeatureDataOrigin mOrigin;
  uint mOptionCount;
  uint x28_;
  uchar mOptionIndexBitCount;
};
CHECK_SIZEOF(IFeatureInstance, 0x30);

uint find_option_index_from_option_name(const IFeatureInstance& instance, const rstl::string& name);
uint calculate_total_option_count(
    const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& instances);
uint calculate_total_option_index_bit_count(
    const rstl::vector< rstl::rc_ptr< IFeatureInstance > >& instances);

// Adds a feature's options, one of them selected.
void append_feature_set_option_value(TFeatureOptionValues& values, uint optionCount, uint option);
void append_feature_set_option_value(TFeatureOptionAvailability& values, uint optionCount,
                                     uint option);

void coutput_stream_helper(const rstl::rc_ptr< IFeatureInstance >& instance, COutputStream& out);
rstl::rc_ptr< IFeatureInstance >
cinput_stream_helper(const TType< rstl::rc_ptr< IFeatureInstance > >& type, CInputStream& in);

} // namespace NMaterialUtil
