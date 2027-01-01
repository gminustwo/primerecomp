#pragma once

#include "types.h"

class CInputStream;

// A triangle of a collision tree: the numbers of its corners and of its material.
class CIndexedTriangle {
public:
  // Nothing in the game code tells what the last number is.
  CIndexedTriangle(int a, int b, int c, short material, short e);
  CIndexedTriangle(CInputStream& in);

  CIndexedTriangle& FlipTriangleWindingOrder();

  // The game inlines these; the names are guesses.
  inline int GetVertexA() const { return mVertexA; }
  inline int GetVertexB() const { return mVertexB; }
  inline int GetVertexC() const { return mVertexC; }
  inline short GetMaterialIndex() const { return mMaterialIndex; }

private:
  int mVertexA;
  int mVertexB;
  int mVertexC;
  short mMaterialIndex;
  short xe_;
};
CHECK_SIZEOF(CIndexedTriangle, 0x10);
