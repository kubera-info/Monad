// ##########################################################################
// ### Copyright © 2016–2026 by Wlodzimierz O. Kubera. All rights reserved. ###
// ##########################################################################

#pragma once

namespace Monad::Input
{
    /// <summary>
    /// Manages the system Sticky Keys feature during application runtime.
    /// </summary>
    struct StickyKeys
    {
        /// <summary>
        /// Initializes Sticky Keys handling.
        /// </summary>
        StickyKeys() noexcept;

        /// <summary>
        /// Restores the original Sticky Keys state.
        /// </summary>
        ~StickyKeys();

        StickyKeys(StickyKeys const&) = delete;
        StickyKeys& operator=(StickyKeys const&) = delete;
        StickyKeys(StickyKeys&&) = delete;
        StickyKeys& operator=(StickyKeys&&) = delete;

    private:
        /// <summary>
        /// Enables or disables shortcut key behavior.
        /// </summary>
        /// <param name="allowKeys">True to allow shortcut keys; false to disable them.</param>
        void AllowShortcutKeys(
            bool allowKeys) noexcept;
    };
} // namespace Monad::Input
