// srv_ApiEntry.cpp (file name is ours): what the startup code (nninitSetup) calls to start the
// notifications. It was a file of its own: nninitSetup calls this function and not
// StartNotification, and armlink put it right in front of StartNotification, so only a nop is
// left of it.
#include "nn/srv/srv_Api.h"

namespace nn {
namespace srv {

// 0x0011E348 (name is ours)
nn::Result StartNotificationEntry()
{
    return StartNotification();
}

} // namespace srv
} // namespace nn
