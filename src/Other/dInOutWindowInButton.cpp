#include "Other/dInOutWindowInButton.h"

// The instances of InOutWindowInButton (ContentList: 4 buttons, ChangeMenuWindow: 3 buttons). The finalizer of the
// 3 buttons lies in front of InOutWindow::Finalize and falls into it.

// 0x007D28C0
template void InOutWindowInButton<3u>::SetupExtra(const InOutWindow::InitArg& arg);
// 0x007D2A70
template void InOutWindowInButton<3u>::SetupButtons();
// 0x001CBD24
template bool InOutWindowInButton<3u>::Finalize();
// 0x007D2AB4
// 0x007D2A74 (deleting dtor)
template InOutWindowInButton<3u>::~InOutWindowInButton();

// 0x007D2AF0
template void InOutWindowInButton<4u>::SetupExtra(const InOutWindow::InitArg& arg);
// 0x007D2CA0
template void InOutWindowInButton<4u>::SetupButtons();
// 0x007D2CA4
template bool InOutWindowInButton<4u>::Finalize();
// 0x007D2D08
// 0x007D2CC8 (deleting dtor)
template InOutWindowInButton<4u>::~InOutWindowInButton();
