#pragma once

#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CScreenShotCaptureParams;
namespace NMaterialFormat {
struct SMaterialIdentifier;
}

// What the game's side of the renderer asks for.
class CGraphicsClient {
public:
  static bool Initialize();
  static bool Shutdown();

  static void InitializeFrame();
  static void FinalizeFrame();
  // Waits until the frame before the last is through.
  static void BeginTargetFrame();
  static void EndTargetFrame();
  static void CaptureTargetFrame(const CScreenShotCaptureParams& params);
  static void PresentTargetFrame();

  static void LoadMaterialArchive(const rstl::string& path);
  static void LoadMaterialArchive(const rstl::rc_ptr< uchar >& data, uint size);
  static void FlushUnusedMaterialPermutations();
  static void QueryLoadedShaders(rstl::vector< NMaterialFormat::SMaterialIdentifier >& shaders);
};
