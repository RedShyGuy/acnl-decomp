#pragma once

#include "decomp.h"
#include "Other/dObjcBody.h"

// a functor over the bodies of the object check (the base has no vtable of its own in the binary; names are ours)
// RTTI N8ObjcBody7FunctorE @ 0x008D4034
class ObjcBody::Functor
{
public:
    Functor() {}
    virtual ~Functor() {}
    // called for a body
    virtual void Invoke(ObjcBody* body) = 0;
};
