// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

#include "GUI/Dialog.h"

namespace Monad::Dev
{
    struct DialogFullScreenDev final : GUI::DialogFullScreenGeneric
    {
        DialogFullScreenDev();
        void AppendOutputString(std::wstring logString);
        void AppendOutputI18NString(I18N::I18NString const& logString);
        void AppendNewLine();
        void AppendCurrentTime();
        void AppendTime(SYSTEMTIME timestamp);
        void AppendAppVersionAndArch();
        void ClearString() noexcept;

    private:
        std::wstring m_currentLog;
    };
} // namespace Monad::Dev