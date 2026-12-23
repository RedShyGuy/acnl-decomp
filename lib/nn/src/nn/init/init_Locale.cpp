#include "nn/init/init_Api.h"
#include "nn/dbg/dbg_ApiUsage.h"
#include "clib/clib_Locale.h"

// The locale of the C library at the start of the program (see clib_Locale.h).

extern "C" {
// (the class of EOF is in front of the characters)
// 0x0011CCB8 | fefates:bytes [tier B]
void nninitLocale()
{
    nn::dbg::detail::RecordApiUsage(0, nn::dbg::detail::API_USAGE_INIT_LOCALE_1);
    nn::dbg::detail::RecordApiUsage(0, nn::dbg::detail::API_USAGE_INIT_LOCALE_2);
    clib::CLibraryLocale* pLocale = GetCLibraryLocale();
    pLocale->m_pCtypeClasses = GetCtypeLocale(0, NULL) + 1;
    pLocale->m_pNumeric = GetNumericLocale(0, NULL);
}
} // extern "C"
