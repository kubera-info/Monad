// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <Windows.h>

// STD
#include <stdint.h>
#include <string>

// Monad
#include "System/__MonadSystem.h"

namespace Monad::Exceptions
{
    /// <summary>
    /// This event log functionality does not throw exceptions
    /// </summary>
    struct EventLog : System::SmartHandleGeneric
    {
        /// <summary>
        /// A class boxing Event Viewer app's report
        /// </summary>
        /// <param name="sourceName">An application's title for the header of the Event Viewer</param>
        EventLog(
            std::wstring const& sourceName) noexcept;
        EventLog() = default;
        ~EventLog();
        
        void Close() noexcept final;

        /// <summary>
        /// Reports a generic text to the event log.
        /// </summary>
        /// <param name="type">A kind of report text, for example EVENTLOG_WARNING_TYPE</param>
        /// <param name="strings">Rows separated by CRLF values</param>
        void ReportEventGeneric(
            uint16_t const type,
            std::wstring const& strings) const noexcept;

        /// <summary>
        /// Reports an error to the event log.
        /// </summary>
        /// <param name="strings">Rows separated by CRLF values</param>
        void ReportErrorEvent(
            std::wstring const& strings) const noexcept;

        /// <summary>
        /// Reports an information to the event log.
        /// </summary>
        /// <param name="strings">Rows separated by CRLF values</param>
        void ReportInformationEvent(
            std::wstring const& strings) const noexcept;
    };
} // namespace Monad::Exceptions