#pragma once

class CObjectReference;
class IObjectStore;

// Sees every object of a store.
class IResourceStoreVisitor {
public:
  virtual ~IResourceStoreVisitor();
  virtual void Visit(const IObjectStore& store, CObjectReference* reference) = 0; // the name is a guess
};
