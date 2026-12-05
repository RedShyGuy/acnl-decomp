#pragma once

#include "decomp.h"
#include "Camera/dCameraGame.h"

// Something that places a camera every frame (the demo cameras of the boat trips, Rover and K.K.'s live show; the CRO
// modules use them). The placement has the layout of CameraGame::Placement: position, offset, rotation and distance.
// The slot name is ours.
// RTTI 14ICameraUpdater @ 0x008CBCEC
class ICameraUpdater
{
public:
    virtual void Update(CameraGame::Placement* placement) = 0; // slot 0x00
};
