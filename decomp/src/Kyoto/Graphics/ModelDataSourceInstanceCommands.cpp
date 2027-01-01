#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"

#include "rstl/reserve_by_doubling.hpp"

IModelDataSourceInstanceCommand::IModelDataSourceInstanceCommand() {}

IModelDataSourceInstanceCommand::~IModelDataSourceInstanceCommand() {}

namespace NModelDataSourceInstanceCommandUtil {
template < typename T >
static inline void AddMissingClones(const rstl::vector< T >& commands,
                                    rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& clones) {
  const uint count = uint(commands.size());
  uint i = uint(clones.size());
  if (count <= i) {
    return;
  }
  const uint missing = count - i;
  rstl::reserve_by_doubling(clones, ulong(long(clones.size())) + missing, missing);
  for (; i != count; ++i) {
    clones.push_back(commands[int(i)]->Clone());
  }
}

void sync_commands_to_clones(const rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& commands,
                             rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& clones) {
  AddMissingClones(commands, clones);
}

void sync_commands_to_clones(const rstl::vector< rstl::strong_ptr< IModelDataSourceInstanceCommand > >& commands,
                             rstl::vector< rstl::ncrc_ptr< IModelDataSourceInstanceCommand > >& clones) {
  AddMissingClones(commands, clones);
}
} // namespace NModelDataSourceInstanceCommandUtil

namespace NModelAnimUvDataSourceInstanceCommands {
const CFourCC CSetAnimUvTimeCommand::skDestination(0x56554e41);
const CFourCC CSetAnimUvRateCommand::skDestination(0x56554e41);
const CFourCC CSetAnimUvPhaseCommand::skDestination(0x56554e41);
} // namespace NModelAnimUvDataSourceInstanceCommands

namespace NVertAnimModelDataSourceInstanceCommands {
const CFourCC CSetCoordCommand::skDestination(0x41545256);
} // namespace NVertAnimModelDataSourceInstanceCommands
