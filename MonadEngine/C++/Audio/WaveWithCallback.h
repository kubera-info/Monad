// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "WaveBuffer.h"

namespace Monad::Audio
{
    struct PersistentAudio;

    /// <summary>
    /// This struct can be implemented to play WAV audio, for example, to support automatic streaming.
    /// </summary>
    struct IWaveCallback
    {
        virtual void OnAfterWave() noexcept = 0;
    };

    /// <summary>
    /// Encapsulates Wave PCM data and a callback within one object, able to handle both existing and incoming WAV buffers.
    /// </summary>
    struct WaveToPlayWithCallback final
    {
        WaveToPlayWithCallback() noexcept;
        WaveToPlayWithCallback(
            std::string const& filename,
            IWaveCallback* const callback,
            PtrWaveBuffer const& waveBuffer);

        bool IsCallback() const noexcept;
        std::string const& GetFilename() const noexcept;
        bool empty() const noexcept;
        // void BeforeWave();
        void OnAfterWave() noexcept;
        PtrWaveBuffer const& data() const noexcept;
        bool IfPlay() const noexcept;
        void InvalidatePlayOption() noexcept;
        // Checks whether both buffers are compatible with the same voice.
        bool IsCompatible(
            WaveToPlayWithCallback const& toCompare) const noexcept;

    private:
        std::string m_filename;
        IWaveCallback* m_callback;
        PtrWaveBuffer m_waveBuffer;
        bool m_ifEnqueAndInvalidate;
    };
} // namespace Monad::Audio
