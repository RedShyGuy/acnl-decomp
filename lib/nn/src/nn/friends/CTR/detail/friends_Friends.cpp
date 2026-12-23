#include "nn/friends/CTR/detail/friends_Friends.h"
#include "nn/friends/CTR/detail/detail_Api.h"
#include "nn/os/os_CriticalSection.h"
#include <string.h>
#include "nn/os/os_IpcCommand.h"
#include "nn/svc/svc_Api.h"

namespace nn {
namespace friends {
namespace CTR {
namespace detail {
namespace {
// command headers (3dbrew "Friend Services")
const bit32 COMMAND_HAS_LOGGED_IN = 0x00010000;
const bit32 COMMAND_LOGIN = 0x00030002;
const bit32 COMMAND_LOGOUT = 0x00040000;
const bit32 COMMAND_GET_MY_FRIEND_KEY = 0x00050000;
const bit32 COMMAND_GET_MY_PREFERENCE = 0x00060000;
const bit32 COMMAND_GET_MY_PRESENCE = 0x00080000;
const bit32 COMMAND_GET_MY_PASSWORD = 0x00100040;
const bit32 COMMAND_GET_FRIEND_KEY_LIST = 0x00110080;
const bit32 COMMAND_UNSCRAMBLE_LOCAL_FRIEND_CODE = 0x001C0042;
const bit32 COMMAND_SET_NOTIFICATION_MASK = 0x00210040;
const bit32 COMMAND_GET_EVENT_NOTIFICATION = 0x00220040;
const bit32 COMMAND_GET_LAST_RESPONSE_RESULT = 0x00230000;
const bit32 COMMAND_RESULT_TO_ERROR_CODE = 0x00270040;
const bit32 COMMAND_REQUEST_GAME_AUTHENTICATION = 0x00280244;
const bit32 COMMAND_GET_GAME_AUTHENTICATION_DATA = 0x00290000;
const bit32 COMMAND_REQUEST_SERVICE_LOCATOR = 0x002A0204;
const bit32 COMMAND_GET_SERVICE_LOCATOR_DATA = 0x002B0000;
const bit32 COMMAND_SET_CLIENT_SDK_VERSION = 0x00320042;
const bit32 COMMAND_GET_MY_APPROACH_CONTEXT = 0x00330000;
const bit32 COMMAND_ADD_FRIEND_WITH_APPROACH = 0x00340046;
// the sizes of the strings of the requests
const size_t KEY_HASH_SIZE = 9;
const size_t SERVICE_SIZE = 5;
const size_t NAME_SIZE = 11 * sizeof(wchar_t);

inline nn::Result Send(bit32* command)
{
    nn::Result result = nn::svc::SendSyncRequest(s_Session);
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

} // namespace

// 0x0097E8BC
nn::Handle s_Session;

// 0x0012BDE8 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::GetMyPresence(nnfriendsMyPresence* pPresence)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_MY_PRESENCE;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pPresence, sizeof(nnfriendsMyPresence), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0012BE38 | fefates:callgraph [tier C]
nn::Result nn::friends::CTR::detail::Friends::GetFriendKeyList(nnfriendsFriendKey* pKeys, unsigned int* pCount, unsigned int offset, unsigned int size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_FRIEND_KEY_LIST;
    command[2] = size;
    command[1] = offset;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pKeys, size * sizeof(nnfriendsFriendKey), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    *pCount = command[2];
    return nn::Result(command[1]);
}

// 0x0012BEA0 | fefates:callgraph [tier C]
nn::Result nn::friends::CTR::detail::Friends::SetClientSdkVersion(u32 version)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_CLIENT_SDK_VERSION;
    command[1] = version;
    nn::os::detail::SetIpcProcessId(&command[2]);
    return Send(command);
}

// 0x0012BEE0 | fefates:callgraph [tier C]
nn::Result nn::friends::CTR::detail::Friends::SetNotificationMask(bit32 mask)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_SET_NOTIFICATION_MASK;
    command[1] = mask;
    return Send(command);
}

// 0x0048B2A8 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::HasLoggedIn(bool* pHasLoggedIn)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_HAS_LOGGED_IN;
    nn::Result result = nn::svc::SendSyncRequest(s_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pHasLoggedIn = *reinterpret_cast<bool*>(&command[2]);
    return nn::Result(command[1]);
}

// 0x0048B2E4 | fefates:callgraph [tier C]
nn::Result nn::friends::CTR::detail::Friends::GetMyPassword(char* pPassword, size_t size)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_MY_PASSWORD;
    command[1] = size;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pPassword, size, index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0048B340 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::GetMyFriendKey(nnfriendsFriendKey* pKey)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_MY_FRIEND_KEY;
    nn::Result result = nn::svc::SendSyncRequest(s_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pKey = nn::os::detail::GetIpcParameter<nnfriendsFriendKey>(&command[2]);
    return nn::Result(command[1]);
}

// 0x0048B388 (name after 3dbrew)
nn::Result nn::friends::CTR::detail::Friends::GetMyPreference(bool* pIsPublicMode, bool* pIsShowGameName, bool* pIsShowPlayedGame)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_MY_PREFERENCE;
    nn::Result result = nn::svc::SendSyncRequest(s_Session);
    if (result.IsFailure()) {
        return result;
    }
    *pIsPublicMode = *reinterpret_cast<bool*>(&command[2]);
    *pIsShowGameName = *reinterpret_cast<bool*>(&command[3]);
    *pIsShowPlayedGame = *reinterpret_cast<bool*>(&command[4]);
    return nn::Result(command[1]);
}

// 0x0048B3DC | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::ResultToErrorCode(unsigned int* pCode, nn::Result result)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_RESULT_TO_ERROR_CODE;
    command[1] = result.GetPrintableBits();
    nn::Result ipcResult = nn::svc::SendSyncRequest(s_Session);
    if (ipcResult.IsFailure()) {
        return ipcResult;
    }
    *pCode = command[2];
    return nn::Result(command[1]);
}

// 0x0048B420 | fefates:callgraph [tier C]
nn::Result nn::friends::CTR::detail::Friends::GetEventNotification(nn::friends::CTR::EventNotification* pEvents, unsigned int count, bool* pIsOverflowed,
                                                                    unsigned int* pCount)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_EVENT_NOTIFICATION;
    command[1] = count;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pEvents, count * sizeof(nn::friends::CTR::EventNotification), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    *pIsOverflowed = *reinterpret_cast<bool*>(&command[2]);
    *pCount = command[3];
    return nn::Result(command[1]);
}

// 0x0048B498 (name after 3dbrew)
nn::Result nn::friends::CTR::detail::Friends::GetMyApproachContext(nn::friends::CTR::ApproachContext* pContext)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_MY_APPROACH_CONTEXT;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pContext, sizeof(nn::friends::CTR::ApproachContext), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0048B4E8 (name after 3dbrew)
nn::Result nn::friends::CTR::detail::Friends::AddFriendWithApproach(nn::Handle event, const nn::friends::CTR::ApproachContext* pContext, const u16* pScreenName,
                                                                     u32 screenNameLength)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_ADD_FRIEND_WITH_APPROACH;
    command[1] = screenNameLength;
    nn::os::detail::SetIpcCopyHandle(&command[2], event, index);
    nn::os::detail::SetIpcStaticBuffer(&command[4], pContext, sizeof(nn::friends::CTR::ApproachContext), 3);
    nn::os::detail::SetIpcStaticBuffer(&command[6], pScreenName, screenNameLength * sizeof(u16), 4);
    return Send(command);
}

// 0x0048B54C | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::GetLastResponseResult()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_GET_LAST_RESPONSE_RESULT;
    return Send(command);
}

// 0x0048B57C | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::GetServiceLocatorData(nnfriesndsServiceLocatorData* pData)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_SERVICE_LOCATOR_DATA;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pData, sizeof(nnfriesndsServiceLocatorData), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0048B5CC | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::RequestServiceLocator(nn::Handle event, unsigned int serverId, const char* pKeyHash, const char* pService,
                                                                     unsigned char a, unsigned char b)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_REQUEST_SERVICE_LOCATOR;
    command[1] = serverId;
    memcpy(&command[2], pKeyHash, KEY_HASH_SIZE);
    memcpy(&command[5], pService, SERVICE_SIZE);
    nn::os::detail::SetIpcParameter(&command[7], a);
    nn::os::detail::SetIpcParameter(&command[8], b);
    nn::os::detail::SetIpcProcessId(&command[9]);
    nn::os::detail::SetIpcCopyHandle(&command[11], event, index);
    return Send(command);
}

// 0x0048B650 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::GetGameAuthenticationData(nnfriesndsGameAuthenticationData* pData)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_GET_GAME_AUTHENTICATION_DATA;
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pData, sizeof(nnfriesndsGameAuthenticationData), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0048B6A0 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::RequestGameAuthentication(nn::Handle event, unsigned int serverId, const wchar_t* pName, unsigned char a,
                                                                         unsigned char b)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_REQUEST_GAME_AUTHENTICATION;
    command[1] = serverId;
    memcpy(&command[2], pName, NAME_SIZE);
    nn::os::detail::SetIpcParameter(&command[8], a);
    nn::os::detail::SetIpcParameter(&command[9], b);
    nn::os::detail::SetIpcProcessId(&command[10]);
    nn::os::detail::SetIpcCopyHandle(&command[12], event, index);
    return Send(command);
}

// 0x0048B730 | fefates:callgraph [tier C]
nn::Result nn::friends::CTR::detail::Friends::UnscrambleLocalFriendCode(u64* pFriendCodes, const nn::friends::CTR::ScrambledFriendCode* pScrambled,
                                                                         unsigned int count)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_UNSCRAMBLE_LOCAL_FRIEND_CODE;
    command[1] = count;
    nn::os::detail::SetIpcStaticBuffer(&command[2], pScrambled, count * sizeof(nn::friends::CTR::ScrambledFriendCode), 1);
    nn::Result result;
    {
        nn::os::detail::IpcReceiveBuffers<1> receiveBuffers;
        receiveBuffers.Set(0, pFriendCodes, count * sizeof(u64), index);
        result = nn::svc::SendSyncRequest(s_Session);
    }
    if (result.IsFailure()) {
        return result;
    }
    return nn::Result(command[1]);
}

// 0x0048B7A4 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::Login(nn::Handle event)
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    nn::os::detail::IpcIndex index;
    command[0] = COMMAND_LOGIN;
    nn::os::detail::SetIpcCopyHandle(&command[1], event, index);
    return Send(command);
}

// 0x0048B7E4 | fefates:bytes [tier B]
nn::Result nn::friends::CTR::detail::Friends::Logout()
{
    bit32* command = nn::os::detail::GetIpcCommandBuffer();
    command[0] = COMMAND_LOGOUT;
    return Send(command);
}
} // namespace detail
} // namespace CTR
} // namespace friends
} // namespace nn
