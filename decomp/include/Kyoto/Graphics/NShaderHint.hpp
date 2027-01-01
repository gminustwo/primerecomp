#pragma once

class CGuid;
class CFourCC;
class CShaderIdentifier;
struct SFactoryDefinition;

// What is known in advance of the shaders a game will need.
namespace NShaderHint {

// Whether a shader should be unpacked when it is loaded instead of when it is first used.
bool should_decompress_on_load(const CGuid& material, const CShaderIdentifier& identifier);

CFourCC get_shader_hint_4CC();
const SFactoryDefinition& shader_hint_factory_def();

} // namespace NShaderHint
