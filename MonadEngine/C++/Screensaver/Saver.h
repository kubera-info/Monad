// ############################################################################
// ### Copyright © 2016–2024 by Włodzimierz O. Kubera. All rights reserved. ###
// ############################################################################
//
//-----------------------------------------------------------------------------
// File: D3DSaver.h
//
// Description:
//   Framework support for Direct3D-based Windows screen savers.
//   Provides runtime mode detection and initialization parameters.
//
//   Based on legacy DirectX screen saver model.
//
//-----------------------------------------------------------------------------

#pragma once

// Platform
#include <windows.h>

namespace Monad::Screensaver
{
    /// <summary>
    /// Supported execution modes of the screen saver.
    /// </summary>
    enum class SCREENSAVER_MODE
    {
        CONFIGURATION_DIALOG,
        PREVIEW, // Preview window inside Display Properties
        FULL,
        TEST,
        EXECUTION_ERROR // Legacy password mode or invalid state
    };

    /// <summary>
    /// Encapsulates runtime parameters of the screen saver.
    /// </summary>
    struct ScreensaverParameters final
    {
        friend ScreensaverParameters GetScreensaverParameters() noexcept;

    private:
        /// <summary>
        /// Constructs a screen saver parameter set.
        /// </summary>
        /// <param name="saverMode">Detected execution mode</param>
        /// <param name="wndParent">Parent window (used in preview/config mode)</param>
        ScreensaverParameters(
            SCREENSAVER_MODE const saverMode,
            HWND const wndParent = nullptr) noexcept;

    public:
        /// <summary>
        /// Returns true if the screen saver is running in fullscreen mode.
        /// </summary>
        bool IsFullScreen() const noexcept;

        /// <summary>
        /// Current screen saver mode.
        /// </summary>
        SCREENSAVER_MODE const c_screensaverMode;

        /// <summary>
        /// Parent window handle (used for preview/config modes).
        /// </summary>
        HWND const c_hWndParent;
    };

    /// <summary>
    /// Detects and returns screen saver execution parameters.
    /// </summary>
    ScreensaverParameters const GetScreensaverParameters() noexcept;
} // namespace Monad::Screensaver
