#pragma once

#include "decomp.h"
#include "nn/Handle.h"
#include "nn/Result.h"
#include "nn/boss/boss_Types.h"

namespace nn {
namespace boss {
class TaskOption;
class TaskPolicy;
namespace detail {
class IpcManager;
class Privileged;
class User;

bool CheckTaskIdOk(const char* pTaskId); // 0x0046DA44 | nintendogs:bytes [tier A]
bool IsFgOnlyTaskId(const char* pTaskId); // 0x0046DA5C | nintendogs:bytes [tier A]
nn::Result FinalizeUserIpc(); // 0x0046DA94 | nintendogs:callgraph [tier A]
// (the spelling is the one of the symbols)
nn::Result InitilizeUserIpc(); // 0x0046DAA0 | nintendogs:callgraph [tier A]
// the session objects; a failure (result 43) when the session is not open
nn::Result GetUserIpcInstance(nn::boss::detail::User*& pUser); // 0x0046DAAC | nintendogs:bytes [tier A]
nn::Result GetPrivilegedIpcInstance(nn::boss::detail::Privileged*& pPrivileged); // 0x0046E108 | nintendogs:bytes [tier A]
// send / read the properties of a task; the first failure is kept in s_PropertyResult
nn::Result SendUserTaskAction(nn::boss::TaskActionConfig* pConfig); // 0x0046DAE0 | nintendogs:bytes-fuzzy [tier A]
nn::Result SendUserTaskOption(nn::boss::TaskOptionConfig* pConfig); // 0x0046DCB4 | nintendogs:bytes [tier A]
nn::Result SendUserTaskPolicy(nn::boss::TaskPolicyConfig* pConfig); // 0x0046DD24 | nintendogs:bytes [tier A]
nn::Result ReceiveUserTaskStatus(nn::boss::TaskStatusInfo* pInfo); // 0x0046DDA0 | fefates:bytes-fuzzy [tier B]
nn::Result VerifyTaskActionConfig(nn::boss::TaskActionConfig* pConfig); // 0x0046DEF0 | nintendogs:callgraph [tier A]
nn::Result VerifyTaskOptionConfig(nn::boss::TaskOption* pOption); // 0x0046DFE4 | nintendogs:bytes [tier A]
nn::Result VerifyTaskPolicyConfig(nn::boss::TaskPolicy* pPolicy); // 0x0046E00C | nintendogs:bytes [tier A]
nn::Result SendPropertyUserInternal(nn::boss::PropertyType type, nn::Handle handle); // 0x0046E13C | fefates:bytes [tier B]
nn::Result SendPropertyUserInternal(nn::boss::PropertyType type, unsigned char* pValue, unsigned int size); // 0x0046E1E8 | fefates:bytes [tier B]
nn::Result ReceivePropertyUserInternal(nn::boss::PropertyType type, unsigned char* pValue, unsigned int size); // 0x0046E860 (name is ours)
// the result of a code of the service (module 62); unknown codes give 77
// the result of a code without a result of its own (77; name is ours)
const bit32 RESULT_UNKNOWN = 0xC960F84D;

// 0x0046E2A0 | nintendogs:bytes [tier A]
inline nn::Result ChangeBossRetCodeToResult(nn::boss::ResultCode code)
{
    switch (code) {
    case RESULT_CODE_SUCCESS:
        return nn::Result();
    case 1:
        return nn::Result(0xD8E0F801);
    case 2:
        return nn::Result(0xD8E0F802);
    case 3:
        return nn::Result(0xD8E0F803);
    case 4:
        return nn::Result(0xD8E0F804);
    case 5:
        return nn::Result(0xD8E0F805);
    case 6:
        return nn::Result(0xD8E0F806);
    case 7:
        return nn::Result(0xD8E0F807);
    case 8:
        return nn::Result(0xC8A0F808);
    case 9:
        return nn::Result(0xD8E0F809);
    case 10:
        return nn::Result(0xD8E0F80A);
    case 11:
        return nn::Result(0xD8E0F80B);
    case 12:
        return nn::Result(0xD8E0F80C);
    case 13:
        return nn::Result(0xC8A0F80D);
    case 14:
        return nn::Result(0xD8E0F80E);
    case 15:
        return nn::Result(0xD8E0F80F);
    case 16:
        return nn::Result(0xD8E0F810);
    case 17:
        return nn::Result(0xD8E0F811);
    case 18:
        return nn::Result(0xD8E0F812);
    case 19:
        return nn::Result(0xD8E0F813);
    case 20:
        return nn::Result(0xD8E0F814);
    case 21:
        return nn::Result(0xD8E0F815);
    case 26:
        return nn::Result(0xD8E0F81A);
    case 27:
        return nn::Result(0xD8E0F81B);
    case 28:
        return nn::Result(0xD8E0F81C);
    case 29:
        return nn::Result(0xD8E0F81D);
    case 30:
        return nn::Result(0xD8E0F81E);
    case 31:
        return nn::Result(0xD8E0F81F);
    case 32:
        return nn::Result(0xD8E0F820);
    case 33:
        return nn::Result(0xD8E0F821);
    case 34:
        return nn::Result(0xD8E0F822);
    case 35:
        return nn::Result(0xD860F823);
    case 36:
        return nn::Result(0xD860F824);
    case 37:
        return nn::Result(0xD860F825);
    case 38:
        return nn::Result(0xD8E0F826);
    case 39:
        return nn::Result(0xD8E0F827);
    case 40:
        return nn::Result(0xD8E0F828);
    case 41:
        return nn::Result(0xD840F829);
    case 42:
        return nn::Result(0xD840F82A);
    case 43:
        return nn::Result(0xC8A0F82B);
    case 44:
        return nn::Result(0xD860F82C);
    case 45:
        return nn::Result(0xD860F82D);
    case 46:
        return nn::Result(0xC8A0F82E);
    case 47:
        return nn::Result(0xD860F82F);
    case 48:
        return nn::Result(0xD860F830);
    case 49:
        return nn::Result(0xD860F831);
    case 50:
        return nn::Result(0xC8A0F832);
    case 51:
        return nn::Result(0xC8A0F833);
    case 52:
        return nn::Result(0xC8A0F834);
    case 53:
        return nn::Result(0xC8A0F835);
    case 54:
        return nn::Result(0xC8A0F836);
    case 55:
        return nn::Result(0xC8A0F837);
    case 56:
        return nn::Result(0xC8A0F838);
    case 57:
        return nn::Result(0xC8A0F839);
    case 58:
        return nn::Result(0xC8A0F83A);
    case 59:
        return nn::Result(0xC8A0F83B);
    case 60:
        return nn::Result(0xC8A0F83C);
    case 61:
        return nn::Result(0xC8A0F83D);
    case 62:
        return nn::Result(0xC8A0F83E);
    case 63:
        return nn::Result(0xC8A0F83F);
    case 64:
        return nn::Result(0xC8A0F840);
    case 65:
        return nn::Result(0xC8A0F841);
    case 66:
        return nn::Result(0xC8A0F842);
    case 67:
        return nn::Result(0xC8A0F843);
    case 68:
        return nn::Result(0xC960F844);
    case 69:
        return nn::Result(0xD840F845);
    case 70:
        return nn::Result(0xD840F846);
    case 71:
        return nn::Result(0xC8A0F847);
    case 72:
        return nn::Result(0xC8A0F848);
    case 73:
        return nn::Result(0xC8A0F849);
    case 74:
        return nn::Result(0xC960F84A);
    case 75:
        return nn::Result(0xC960F84B);
    case 76:
        return nn::Result(0xC960F84C);
    case 192:
        return nn::Result(0xD8E0F8C0);
    case 193:
        return nn::Result(0xD8E0F8C1);
    case 194:
        return nn::Result(0xD860F8C2);
    case 195:
        return nn::Result(0xD860F8C3);
    case 196:
        return nn::Result(0xD860F8C4);
    case 197:
        return nn::Result(0xC8A0F8C5);
    case 198:
        return nn::Result(0xC8A0F8C6);
    case 1004:
        return nn::Result(0xD8E0FBEC);
    case 1014:
        return nn::Result(0xD8E0FBF6);
    case 1018:
        return nn::Result(0xC8A0FBFA);
    case 1020:
        return nn::Result(0xC8A0FBFC);
    case 1021:
        return nn::Result(0xD8E0FBFD);
    default:
        return nn::Result(RESULT_UNKNOWN);
    }
}

size_t strnlen(const char* pString, unsigned maxLength); // 0x0046F134 | nintendogs:bytes [tier A]
size_t wcsnlen(const wchar_t* pString, unsigned int maxLength); // 0x0046F154 | fefates:bytes [tier B]

// the sessions (0x00AF6190)
extern nn::boss::detail::IpcManager s_IpcManager;
} // namespace detail
} // namespace boss
} // namespace nn
