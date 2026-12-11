// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Platform
#include <DirectXMath.h>

// Monad
#include "Kernel/Patterns.h"
#include "Renderer/HDR.h"
#include "Audio/Jingle.h"

namespace Monad::GUI
{
    struct MeshStyle final
    {
        /// <summary>
        /// Function signature used to test hit detection for mouse or other pointing devices.
        /// </summary>
        using FnOnRegion = bool (*)(DirectX::XMFLOAT4 const& positionOfCenter);

        /// <summary>
        /// Evaluates whether the object is currently targeted by a pointing device.
        /// </summary>
        FnOnRegion const c_onRegionFun;
        MeshName const c_meshFilename;
        TechniqueName const c_technique;
    };

    struct IconicStyleGeneric
    {
        IconicStyleGeneric(
            MeshStyle const& style,
            DirectX::XMFLOAT3 const& rgb,
            Audio::RandomJingle const& clicksSounds,
            VectorResourceNames const& icons);

        MeshStyle const& c_style;
        Renderer::HDR::PowerFloat4 const c_rgb;
        /// <summary>
        /// Manages randomized jingle playback for non-deterministic audio behavior.
        /// </summary>
        Audio::RandomJingle const c_clicksSounds;
        VectorResourceNames const c_icons;
    };

    /// <summary>
    /// Icon-based GUI style definition.
    /// Wraps visual appearance, interaction behavior,
    /// and optional sound feedback for UI elements.
    /// </summary>
    struct IconicStyle : GUI::IconicStyleGeneric
    {
        /// <summary>
        /// Creates an icon style using a custom color, sound set and icon list.
        /// </summary>
        IconicStyle(
            DirectX::XMFLOAT3 const& rgb,
            Audio::RandomJingle const& clicksSounds,
            VectorResourceNames const& icons);

        /// <summary>
        /// Creates an icon style using a custom mesh style.
        /// </summary>
        IconicStyle(
            GUI::MeshStyle const& style,
            Audio::RandomJingle const& clicksSounds,
            VectorResourceNames const& icons);

        /// <summary>
        /// Creates an icon style with a given color and default sound.
        /// </summary>
        IconicStyle(
            DirectX::XMFLOAT3 const& rgb,
            VectorResourceNames const& icons);

        /// <summary>
        /// Creates an icon style using default color and no sound.
        /// </summary>
        IconicStyle(
            VectorResourceNames const& icons);

        /// <summary>
        /// Creates an icon style for a language or flag icon.
        /// </summary>
        IconicStyle(
            ShaderResourceName const& flag);
    };

    /// <summary>
    /// Generic rectangular button style using a single color.
    /// </summary>
    extern GUI::MeshStyle const ONE_COLOR_STYLE;
} // namespace Monad::GUI
