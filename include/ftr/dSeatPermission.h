#pragma once

namespace ftr {
// the answer to lying down / getting up / sitting down / standing up (the byte at the start of State; names are ours
// after what the player does)
enum SeatPermission
{
    SEAT_PERMISSION_WAIT = 0,    // the player waits
    SEAT_PERMISSION_ALLOWED = 1, // the player lies down / gets up / sits down / stands up
    SEAT_PERMISSION_DENIED = 2,
        // the player gives up (sitting down: rests, StartIdleOrRetrieveTool) or stays (in bed / seated)
};
} // namespace ftr
