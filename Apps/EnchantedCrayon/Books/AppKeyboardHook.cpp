// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "AppKeyboardHook.h"

namespace Monad
{
    namespace App
    {
        namespace
        {
            HHOOK g_hKeyboardHook = nullptr;

            LRESULT CALLBACK LowLevelKeyboardProc(
                int32_t nCode,
                WPARAM wParam,
                LPARAM lParam) noexcept
            {
                if (HC_ACTION == nCode)
                    if (KBDLLHOOKSTRUCT const* const p = reinterpret_cast<KBDLLHOOKSTRUCT const*>(lParam); p->vkCode == VK_LWIN || p->vkCode == VK_RWIN)
                        if (WM_KEYDOWN == wParam || WM_KEYUP == wParam)
                            return 1;
                return CallNextHookEx(g_hKeyboardHook, nCode, wParam, lParam);
            }
        } // namespace

        KeyboardHookNoWinKey::KeyboardHookNoWinKey() : Hook(
                                                           g_hKeyboardHook,
                                                           WH_KEYBOARD_LL,
                                                           LowLevelKeyboardProc)
        {}
    } // namespace App
} // namespace Monad