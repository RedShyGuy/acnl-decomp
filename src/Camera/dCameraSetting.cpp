#include "Camera/camera_Api.h"

// The tables of the camera settings and transitions (the functions lie after the structure manager; names are ours).
// The rotations are whole degrees in the source: the initializer of a blob (0x00795934, it builds the globals of
// several files) writes them as 16-bit angles, the floats are in .data.
#define CAMERA_DEG(deg) static_cast<u16>(static_cast<s32>((deg) * (65536.0f / 360.0f)))

namespace camera {
namespace {
// 0x00951C34
CameraBase::Setting s_Settings[107] = {
    {{0.0f, 0.0f, 32.0f}, 300.0f, {CAMERA_DEG(57), CAMERA_DEG(0)}}, // 0
    {{0.0f, -8.0f, 15.0f}, 235.0f, {CAMERA_DEG(48), CAMERA_DEG(0)}}, // 1
    {{0.0f, 0.0f, 15.0f}, 225.0f, {CAMERA_DEG(25), CAMERA_DEG(0)}}, // 2
    {{0.0f, 4.0f, 0.0f}, 260.0f, {CAMERA_DEG(28), CAMERA_DEG(0)}}, // 3
    {{0.0f, 16.0f, 0.0f}, 330.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 4
    {{0.0f, 0.0f, 0.0f}, 415.0f, {CAMERA_DEG(65), CAMERA_DEG(0)}}, // 5
    {{0.0f, -4.0f, 0.0f}, 230.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 6
    {{0.0f, 0.0f, 0.0f}, 160.0f, {CAMERA_DEG(28), CAMERA_DEG(0)}}, // 7
    {{0.0f, 14.0f, 20.0f}, 250.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 8
    {{0.0f, 30.0f, 16.0f}, 300.0f, {CAMERA_DEG(38), CAMERA_DEG(0)}}, // 9
    {{0.0f, 0.0f, 0.0f}, 300.0f, {CAMERA_DEG(60), CAMERA_DEG(0)}}, // 10
    {{0.0f, -32.0f, 52.0f}, 424.0f, {CAMERA_DEG(62), CAMERA_DEG(0)}}, // 11
    {{0.0f, 0.0f, 32.0f}, 335.0f, {CAMERA_DEG(53), CAMERA_DEG(0)}}, // 12
    {{0.0f, -60.0f, 0.0f}, 500.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 13
    {{0.0f, -30.0f, 0.0f}, 400.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 14
    {{240.0f, 8.0f, 365.0f}, 400.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 15
    {{0.0f, 11.0f, 0.0f}, 140.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 16
    {{0.0f, 40.0f, 18.0f}, 275.0f, {CAMERA_DEG(43), CAMERA_DEG(0)}}, // 17
    {{0.0f, 30.0f, 0.0f}, 300.0f, {CAMERA_DEG(38), CAMERA_DEG(0)}}, // 18
    {{0.0f, -16.0f, 16.0f}, 210.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 19
    {{0.0f, -16.0f, 16.0f}, 245.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 20
    {{0.0f, -10.0f, 0.0f}, 210.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 21
    {{0.0f, 14.0f, 38.0f}, 285.0f, {CAMERA_DEG(26), CAMERA_DEG(0)}}, // 22
    {{178.0f, 0.0f, 336.0f}, 330.0f, {CAMERA_DEG(38), CAMERA_DEG(0)}}, // 23
    {{0.0f, -16.0f, 0.0f}, 210.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 24
    {{0.0f, 32.0f, 0.0f}, 180.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 25
    {{0.0f, -4.0f, 17.0f}, 360.0f, {CAMERA_DEG(8), CAMERA_DEG(0)}}, // 26
    {{0.0f, 0.0f, 24.0f}, 220.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 27
    {{256.0f, 32.0f, 180.0f}, 400.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 28
    {{0.0f, 36.0f, 0.0f}, 330.0f, {CAMERA_DEG(41), CAMERA_DEG(0)}}, // 29
    {{0.0f, 24.0f, 0.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 30
    {{0.0f, 16.0f, 100.0f}, 320.0f, {CAMERA_DEG(55), CAMERA_DEG(0)}}, // 31
    {{0.0f, -12.0f, 0.0f}, 210.0f, {CAMERA_DEG(18), CAMERA_DEG(0)}}, // 32
    {{-160.0f, 48.0f, 112.0f}, 300.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 33
    {{-144.0f, 0.0f, 96.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 34
    {{-128.0f, 48.0f, -32.0f}, 300.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 35
    {{-112.0f, 0.0f, 0.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 36
    {{-160.0f, 48.0f, 16.0f}, 300.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 37
    {{-144.0f, 0.0f, 0.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 38
    {{-112.0f, 48.0f, 32.0f}, 300.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 39
    {{-112.0f, 0.0f, 0.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 40
    {{96.0f, 48.0f, 16.0f}, 300.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 41
    {{80.0f, 0.0f, 0.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 42
    {{0.0f, 10.0f, 6.0f}, 264.0f, {CAMERA_DEG(20), CAMERA_DEG(55)}}, // 43
    {{80.0f, -16.0f, 336.0f}, 330.0f, {CAMERA_DEG(25), CAMERA_DEG(20)}}, // 44
    {{0.0f, 0.0f, -48.0f}, 420.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 45
    {{-160.0f, 48.0f, -32.0f}, 300.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 46
    {{-144.0f, 0.0f, -16.0f}, 300.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 47
    {{35.0f, -20.0f, 15.0f}, 290.0f, {CAMERA_DEG(20), CAMERA_DEG(58)}}, // 48
    {{0.0f, 16.0f, 0.0f}, 260.0f, {CAMERA_DEG(10), CAMERA_DEG(0)}}, // 49
    {{0.0f, 16.0f, 0.0f}, 330.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 50
    {{0.0f, 0.0f, -40.0f}, 450.0f, {CAMERA_DEG(65), CAMERA_DEG(0)}}, // 51
    {{0.0f, 72.0f, -16.0f}, 255.0f, {CAMERA_DEG(48), CAMERA_DEG(0)}}, // 52
    {{0.0f, 8.0f, 64.0f}, 340.0f, {CAMERA_DEG(50), CAMERA_DEG(0)}}, // 53
    {{0.0f, 20.0f, 15.0f}, 235.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 54
    {{0.0f, 0.0f, -32.0f}, 315.0f, {CAMERA_DEG(57), CAMERA_DEG(0)}}, // 55
    {{0.0f, 24.0f, 48.0f}, 352.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 56
    {{0.0f, 24.0f, 48.0f}, 352.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 57
    {{0.0f, 16.0f, -46.0f}, 450.0f, {CAMERA_DEG(15), CAMERA_DEG(0)}}, // 58
    {{0.0f, 115.0f, 32.0f}, 170.0f, {CAMERA_DEG(57), CAMERA_DEG(0)}}, // 59
    {{0.0f, 16.0f, 16.0f}, 330.0f, {CAMERA_DEG(25), CAMERA_DEG(0)}}, // 60
    {{0.0f, 0.0f, 40.0f}, 420.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 61
    {{24.0f, 36.0f, -32.0f}, 380.0f, {CAMERA_DEG(52), CAMERA_DEG(0)}}, // 62
    {{0.0f, 0.0f, 32.0f}, 300.0f, {CAMERA_DEG(57), CAMERA_DEG(0)}}, // 63
    {{256.0f, 32.0f, 150.0f}, 380.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 64
    {{256.0f, 32.0f, 150.0f}, 380.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 65
    {{256.0f, 32.0f, 180.0f}, 400.0f, {CAMERA_DEG(16), CAMERA_DEG(0)}}, // 66
    {{256.0f, 0.0f, 288.0f}, 250.0f, {CAMERA_DEG(8), CAMERA_DEG(0)}}, // 67
    {{0.0f, 42.0f, 90.0f}, 320.0f, {CAMERA_DEG(7), CAMERA_DEG(0)}}, // 68
    {{0.0f, 5.0f, 0.0f}, 230.0f, {CAMERA_DEG(1), CAMERA_DEG(40)}}, // 69
    {{-4.0f, 16.0f, 0.0f}, 370.0f, {CAMERA_DEG(11), CAMERA_DEG(39)}}, // 70
    {{0.0f, 16.0f, 0.0f}, 400.0f, {CAMERA_DEG(57), CAMERA_DEG(0)}}, // 71
    {{0.0f, -8.0f, -10.0f}, 285.0f, {CAMERA_DEG(48), CAMERA_DEG(0)}}, // 72
    {{0.0f, 0.0f, -10.0f}, 380.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 73
    {{0.0f, 0.0f, -34.0f}, 150.0f, {CAMERA_DEG(55), CAMERA_DEG(0)}}, // 74
    {{0.0f, 0.0f, 0.0f}, 340.0f, {CAMERA_DEG(60), CAMERA_DEG(0)}}, // 75
    {{0.0f, 0.0f, -39.0f}, 150.0f, {CAMERA_DEG(62), CAMERA_DEG(0)}}, // 76
    {{-45.0f, 55.0f, 0.0f}, 300.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 77
    {{0.0f, 4.0f, 0.0f}, 260.0f, {CAMERA_DEG(28), CAMERA_DEG(0)}}, // 78
    {{0.0f, 16.0f, 0.0f}, 330.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 79
    {{0.0f, 0.0f, 0.0f}, 400.0f, {CAMERA_DEG(65), CAMERA_DEG(0)}}, // 80
    {{0.0f, -16.0f, 20.0f}, 240.0f, {CAMERA_DEG(43), CAMERA_DEG(0)}}, // 81
    {{0.0f, -10.0f, 0.0f}, 245.0f, {CAMERA_DEG(43), CAMERA_DEG(0)}}, // 82
    {{0.0f, 0.0f, 16.0f}, 265.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 83
    {{0.0f, 50.0f, 16.0f}, 275.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 84
    {{0.0f, 16.0f, 0.0f}, 295.0f, {CAMERA_DEG(25), CAMERA_DEG(0)}}, // 85
    {{0.0f, -74.0f, -82.0f}, 400.0f, {CAMERA_DEG(30), CAMERA_DEG(0)}}, // 86
    {{0.0f, 11.0f, 0.0f}, 200.0f, {CAMERA_DEG(35), CAMERA_DEG(0)}}, // 87
    {{0.0f, 4.0f, -52.0f}, 370.0f, {CAMERA_DEG(23), CAMERA_DEG(0)}}, // 88
    {{0.0f, 8.0f, 32.0f}, 360.0f, {CAMERA_DEG(50), CAMERA_DEG(0)}}, // 89
    {{0.0f, 48.0f, 38.0f}, 180.0f, {CAMERA_DEG(60), CAMERA_DEG(0)}}, // 90
    {{0.0f, 48.0f, 32.0f}, 300.0f, {CAMERA_DEG(57), CAMERA_DEG(0)}}, // 91
    {{0.0f, -16.0f, 16.0f}, 210.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 92
    {{0.0f, 4.0f, 0.0f}, 260.0f, {CAMERA_DEG(22), CAMERA_DEG(0)}}, // 93
    {{0.0f, 0.0f, 10.0f}, 300.0f, {CAMERA_DEG(54), CAMERA_DEG(0)}}, // 94
    {{0.0f, -8.0f, 15.0f}, 235.0f, {CAMERA_DEG(48), CAMERA_DEG(0)}}, // 95
    {{0.0f, 30.0f, 10.0f}, 300.0f, {CAMERA_DEG(38), CAMERA_DEG(0)}}, // 96
    {{0.0f, 30.0f, 0.0f}, 300.0f, {CAMERA_DEG(38), CAMERA_DEG(0)}}, // 97
    {{0.0f, -4.0f, 0.0f}, 230.0f, {CAMERA_DEG(40), CAMERA_DEG(0)}}, // 98
    {{0.0f, 0.0f, -12.0f}, 585.0f, {CAMERA_DEG(36), CAMERA_DEG(0)}}, // 99
    {{0.0f, 0.0f, -12.0f}, 510.0f, {CAMERA_DEG(36), CAMERA_DEG(0)}}, // 100
    {{0.0f, 0.0f, -12.0f}, 425.0f, {CAMERA_DEG(36), CAMERA_DEG(0)}}, // 101
    {{0.0f, 0.0f, 10.0f}, 300.0f, {CAMERA_DEG(54), CAMERA_DEG(0)}}, // 102
    {{0.0f, 32.0f, -100.0f}, 300.0f, {CAMERA_DEG(0), CAMERA_DEG(0)}}, // 103
    {{-62.0f, 14.0f, 20.0f}, 250.0f, {CAMERA_DEG(30), CAMERA_DEG(16)}}, // 104
    {{0.0f, 30.0f, 16.0f}, 250.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 105
    {{0.0f, 30.0f, 16.0f}, 280.0f, {CAMERA_DEG(45), CAMERA_DEG(0)}}, // 106
};

// 0x00858330
const CameraGame::Transition s_Transitions[16] = {
    {0.0f, 24.0f, 8.0f, 16.0f},
    {0.0f, 100.0f, 17.0f, 13.0f},
    {0.0f, 11.0f, 0.0f, 11.0f},
    {30.0f, 64.0f, 8.0f, 16.0f},
    {0.0f, 80.0f, 0.0f, 50.0f},
    {0.0f, 60.0f, 5.0f, 40.0f},
    {0.0f, 30.0f, 8.0f, 16.0f},
    {30.0f, 130.0f, 70.0f, 30.0f},
    {10.0f, 60.0f, 20.0f, 20.0f},
    {0.0f, 65.0f, 10.0f, 5.0f},
    {0.0f, 120.0f, 20.0f, 40.0f},
    {0.0f, 450.0f, 30.0f, 300.0f},
    {0.0f, 120.0f, 30.0f, 60.0f},
    {0.0f, 80.0f, 0.0f, 10.0f},
    {0.0f, 120.0f, 24.0f, 10.0f},
    {0.0f, 60.0f, 8.0f, 16.0f},
};
} // namespace

// 0x006E2DAC (name is ours)
CameraBase::Setting* GetSetting(u32 index)
{
    return &s_Settings[index];
}

// 0x006E2DC0 (name is ours)
const CameraGame::Transition* GetTransition(s32 index)
{
    return &s_Transitions[index];
}
} // namespace camera
