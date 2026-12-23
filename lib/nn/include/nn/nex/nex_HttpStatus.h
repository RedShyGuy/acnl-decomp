#pragma once

#include "decomp.h"

namespace nn {
namespace nex {
// The HTTP status codes that nex looks at (the names are ours).
enum HttpStatus
{
    HTTP_STATUS_OK = 200,
    HTTP_STATUS_TEMPORARY_REDIRECT = 307,
    HTTP_STATUS_BAD_REQUEST = 400,
    HTTP_STATUS_FORBIDDEN = 403,
    HTTP_STATUS_NOT_FOUND = 404,
    HTTP_STATUS_CONFLICT = 409,
    HTTP_STATUS_REQUEST_ENTITY_TOO_LARGE = 413,
    HTTP_STATUS_INTERNAL_SERVER_ERROR = 500,
    HTTP_STATUS_SERVICE_UNAVAILABLE = 503
};

// the requests of a redirect
const u32 HTTP_MAX_REDIRECT_COUNT = 5;

// (inline) the status code is not an error
inline bool IsHttpSuccess(int statusCode)
{
    return static_cast<u32>(statusCode - 1) < 299;
}
} // namespace nex
} // namespace nn
