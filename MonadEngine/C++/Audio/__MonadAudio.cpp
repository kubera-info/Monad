// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "__MonadAudio.h"

namespace Monad::Audio
{
    Queue const
        STREAM = "stream"_queue,
        DESCRIBE = "describe"_queue,
        JINGLE = "jingle"_queue;

    FnDestroyVoice DestroyVoice = [](IXAudio2Voice* const voice) noexcept
    {
        if (voice)
            voice->DestroyVoice();
    };
    FnDestroyVoice DestroySourceVoice = [](IXAudio2Voice* const voice) noexcept
    {
        if (voice)
        {
            static_cast<IXAudio2SourceVoice*>(voice)->Stop();
            voice->DestroyVoice();
        }
    };
} // namespace Monad::Audio

Cue operator""_cue(char const* literal, std::size_t sizeOfString)
{
    return Cue{{literal, sizeOfString}};
}

Queue operator""_queue(char const* literal, std::size_t sizeOfString)
{
    return Queue{{literal, sizeOfString}};
}