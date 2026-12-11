// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "I18N.h"

namespace Monad::I18N
{
    wchar_t const* I18NString::ToLPCWSTR() const noexcept
    {
        return GetVal().data();
    }
} // namespace Monad::I18N