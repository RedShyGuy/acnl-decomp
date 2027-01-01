#include "net/dScanBufBase.h"
#include "Other/dMigrationReceiver_ScanBuf.h"

// ctor candidate(s) 0x002CFA68 (unverified)
MigrationReceiver::ScanBuf::ScanBuf()
{
}

// 0x002CFA90 slot 0x00
// 0x002CFA8C (deleting dtor)
MigrationReceiver::ScanBuf::~ScanBuf()
{
}

// 0x002CFA60 slot 0x08
void* MigrationReceiver::ScanBuf::GetBuffer()
{
    return m_Buffer;
}

// 0x0071FF74 slot 0x0C
u32 MigrationReceiver::ScanBuf::GetBufferSize()
{
    return 512;
}

