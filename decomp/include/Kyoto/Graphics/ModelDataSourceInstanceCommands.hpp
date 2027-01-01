#pragma once

#include "Kyoto/CFourCC.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Changes what one drawn model does with a data source of its model's, such as the movement of its UVs. The game's side
// keeps the command and changes its value; the renderer gets a copy.
class IModelDataSourceInstanceCommand {
public:
  IModelDataSourceInstanceCommand();
  virtual ~IModelDataSourceInstanceCommand();
  virtual rstl::ncrc_ptr< IModelDataSourceInstanceCommand > Clone() const = 0;
  virtual void CopyToClone(IModelDataSourceInstanceCommand& clone) const = 0;
  virtual CFourCC GetDestination() const = 0; // which data source
  virtual CFourCC GetCommandType() const = 0;
};

template < typename T >
class TModelDataSourceInstanceCommand : public IModelDataSourceInstanceCommand {
public:
  rstl::ncrc_ptr< IModelDataSourceInstanceCommand > Clone() const override {
    return rstl::make_ncrc_ptr< T >(static_cast< const T& >(*this));
  }
  void CopyToClone(IModelDataSourceInstanceCommand& clone) const override {
    static_cast< T& >(clone).mValue = static_cast< const T* >(this)->mValue;
  }
  CFourCC GetDestination() const override { return T::skDestination; }
  CFourCC GetCommandType() const override { return CFourCC(uint(T::kCommandType)); }
};

namespace NModelDataSourceInstanceCommandUtil {
// The clones get the values of the commands; new ones are made for the commands that have none yet.
void sync_commands_to_clones(const rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& commands,
                             rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& clones);
void sync_commands_to_clones(const rstl::vector< rstl::strong_ptr< IModelDataSourceInstanceCommand > >& commands,
                             rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& clones);
} // namespace NModelDataSourceInstanceCommandUtil

namespace NModelAnimUvDataSourceInstanceCommands {
class CSetAnimUvTimeCommand final : public TModelDataSourceInstanceCommand< CSetAnimUvTimeCommand > {
public:
  enum { kCommandType = 0x54565541 };
  static const CFourCC skDestination;

  inline CSetAnimUvTimeCommand() : mValue(0.f) {}

  float mValue; // the name is a guess, as in the others
};

class CSetAnimUvRateCommand final : public TModelDataSourceInstanceCommand< CSetAnimUvRateCommand > {
public:
  enum { kCommandType = 0x52565541 };
  static const CFourCC skDestination;

  inline CSetAnimUvRateCommand() : mValue(1.f) {}

  float mValue;
};

class CSetAnimUvPhaseCommand final : public TModelDataSourceInstanceCommand< CSetAnimUvPhaseCommand > {
public:
  enum { kCommandType = 0x50565541 };
  static const CFourCC skDestination;

  inline CSetAnimUvPhaseCommand() : mValue(0.f) {}

  float mValue;
};
} // namespace NModelAnimUvDataSourceInstanceCommands

namespace NVertAnimModelDataSourceInstanceCommands {
class CSetCoordCommand final : public TModelDataSourceInstanceCommand< CSetCoordCommand > {
public:
  enum { kCommandType = 0x56555356 };
  static const CFourCC skDestination;

  inline CSetCoordCommand() : mValue(0.f) {}

  float mValue;
};
} // namespace NVertAnimModelDataSourceInstanceCommands
