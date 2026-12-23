#pragma once

#include "decomp.h"

namespace nn {
namespace nex {
// The codes of qResult: 0x80000000 (failure) | module << 16 | number. The names are ours, after
// the places that make them.
enum ResultCode
{
    RESULT_SUCCESS = 0x00010001, // (the same as qResult::SUCCESS)

    // module 0x01
    RESULT_FAILURE = static_cast<int>(0x80010001), // (the same as qResult::FAILURE)
    RESULT_NOT_IMPLEMENTED = static_cast<int>(0x80010002),
    RESULT_CANCELLED = static_cast<int>(0x80010004), // also: a call is still in progress
    RESULT_INVALID_ARGUMENT = static_cast<int>(0x8001000A),
    RESULT_TIMEOUT = static_cast<int>(0x8001000B),
    RESULT_REQUEST_FAILED = static_cast<int>(0x8001000C), // also: there is no URL
    RESULT_CALL_FAILED = static_cast<int>(0x8001000D),
    RESULT_ALREADY_REGISTERED = static_cast<int>(0x8001000E),
    RESULT_BUFFER_TOO_SMALL = static_cast<int>(0x8001000F), // also: the response could not be read
    RESULT_PROGRESS_SCORE_TOO_EARLY = static_cast<int>(0x80010011), // updated less than 30 seconds ago

    // module 0x03
    RESULT_CONNECTION_FAILURE = static_cast<int>(0x80030001), // the secure stream has credentials already
    RESULT_INVALID_USERNAME = static_cast<int>(0x80030064),
    RESULT_INVALID_PASSWORD = static_cast<int>(0x80030065), // the password is missing or its key is wrong
    RESULT_INVALID_TICKET = static_cast<int>(0x8003006A),
    RESULT_GATHERING_FULL = static_cast<int>(0x80030070),
    RESULT_NOT_CONNECTED = static_cast<int>(0x800300D2),
    RESULT_GATHERING_UNAVAILABLE = static_cast<int>(0x800300DE),

    // module 0x05
    RESULT_TRANSPORT_FAILURE = static_cast<int>(0x80050001), // also: not supported by the stream
    RESULT_TRANSPORT_CLOSED = static_cast<int>(0x80050002),
    RESULT_INVALID_URL = static_cast<int>(0x80050003),
    RESULT_CONNECTION_ABORTED = static_cast<int>(0x80050007),
    RESULT_TRANSPORT_TIMEOUT = static_cast<int>(0x80050008),
    RESULT_HTTP_TIMEOUT = static_cast<int>(0x80050009),
    RESULT_INVALID_REPLY = static_cast<int>(0x8005000A), // the reply of the connection has another number
    RESULT_REQUEST_ERROR = static_cast<int>(0x8005000B), // also: the response has no status
    RESULT_WINDOW_FULL = static_cast<int>(0x8005000D),
    RESULT_NAME_RESOLUTION_FAILED = static_cast<int>(0x80050014),
    RESULT_HTTP_0x15 = static_cast<int>(0x80050015),
    RESULT_WAITING = static_cast<int>(0x80050016), // the listener did not take the data yet
    RESULT_TRANSPORT_BUFFER_TOO_SMALL = static_cast<int>(0x80050017),
    RESULT_TOO_MANY_RETRIES = static_cast<int>(0x80050019),
    RESULT_HTTP_ERROR = static_cast<int>(0x8005001A),
    RESULT_SERVICE_UNAVAILABLE = static_cast<int>(0x8005001B),
    RESULT_OUT_OF_MEMORY = static_cast<int>(0x8005001F), // the packet could not be made

    // module 0x65
    RESULT_NOT_INITIALIZED = static_cast<int>(0x80650000),
    RESULT_NOT_LOGGED_IN = static_cast<int>(0x80650002),
    RESULT_OTHER_PRINCIPAL = static_cast<int>(0x80650009),
    RESULT_RESTRICTED = static_cast<int>(0x80650013),

    // module 0x68
    RESULT_AUTHENTICATION_REJECTED = static_cast<int>(0x80680001),
    RESULT_FRIENDS_SERVER_ERROR = static_cast<int>(0x80680003),
    RESULT_FRIENDS_SERVER_ERROR_260 = static_cast<int>(0x80680004),
    RESULT_FRIENDS_SERVER_ERROR_261 = static_cast<int>(0x80680005),
    RESULT_CONNECTION_REFUSED = static_cast<int>(0x8068000B), // fault error 8 of the end point

    // module 0x69
    RESULT_INVALID_SIZE = static_cast<int>(0x80690001), // also: the results do not fit the request
    RESULT_NOT_FOUND = static_cast<int>(0x80690004),
    RESULT_INVALID_STATE = static_cast<int>(0x80690008),
    RESULT_NO_ROOT_CA = static_cast<int>(0x80690009),
    RESULT_NO_META_BINARY = static_cast<int>(0x8069000B)
};
} // namespace nex
} // namespace nn
