#include "imgdb/Crc16Context.h"

namespace imgdb {

// 0x00982ED1
bool imgdb::Crc16Context::s_IsTableReady;
// 0x00AF8008
u16 imgdb::Crc16Context::s_Table[256];

} // namespace imgdb
