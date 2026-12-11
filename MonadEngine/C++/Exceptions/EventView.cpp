// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "EventView.h"

// Platform
#pragma comment(lib, "Advapi32.lib")

// STD
#include <ranges>

using namespace std;

namespace Monad::Exceptions
{
    constexpr uint16_t MAXUINTSTRINGS = 256;

    EventLog::EventLog(
        wstring const& sourceName) noexcept : SmartHandleGeneric(RegisterEventSourceW(nullptr,
                                                                                      sourceName.data()))
    {
        if (operator bool())
            OutputDebugStringW(
                L"RegisterEventSourceW() failed");
    }

    void EventLog::Close() noexcept
    {
        if (!operator bool())
            OutputDebugStringW(
                L"EventLog not registered, failed");
        else if (FALSE == DeregisterEventSource(m_handle))
            OutputDebugStringW(
                L"DeregisterEventSource() failed");
    }

    EventLog::~EventLog()
    {
        Close();
    }

    void EventLog::ReportEventGeneric(
        uint16_t const type,
        wstring const& strings) const noexcept
    {
        if (*this)
        {
            try
            {
                vector<wstring> parts;
                wstringstream wss(strings);
                for (wstring currentRow; getline(wss, currentRow);)
                {
                    if (!currentRow.empty() && currentRow.back() == L'\r')
                        currentRow.pop_back();
                    parts.emplace_back(currentRow);
                }
                auto stringZRows(
                    ranges::views::transform(
                        parts,
                        [](auto const& str) noexcept
                        { return str.c_str(); }) |
                    ranges::to<vector<wchar_t const*>>());
                if (stringZRows.size() > MAXUINTSTRINGS)
                    OutputDebugStringW(
                        L"EventLog::ReportEventGeneric() may fail with: too many strings");
                else if (FALSE == ReportEventW(
                                      m_handle,
                                      type,
                                      0,
                                      0,
                                      nullptr,
                                      static_cast<WORD>(stringZRows.size()),
                                      0,
                                      stringZRows.data(),
                                      nullptr))
                    OutputDebugStringW(
                        L"ReportEventW() failed");
            }
            catch (...)
            {
                OutputDebugStringW(
                    L"EventLog::ReportEventGeneric() failed with unknown exception");
            }
        }
    }

    void EventLog::ReportInformationEvent(
        wstring const& strings) const noexcept
    {
        ReportEventGeneric(
            EVENTLOG_INFORMATION_TYPE,
            strings);
    }

    void EventLog::ReportErrorEvent(
        wstring const& strings) const noexcept
    {
        ReportEventGeneric(
            EVENTLOG_ERROR_TYPE,
            strings);
    }
} // namespace Monad::Exceptions