// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Persistent.h"

// Monad
#include "Exceptions/Exceptions.h"
#include "State.h"
#include "Jingle.h"
#include "Threads/__MonadThread.h"

using namespace std;

namespace Monad
{
    using namespace Exceptions;
    using namespace Kernel;

    namespace Audio
    {
#pragma region PersistentAudio
        PersistentAudio::PersistentAudio(
            bool const& config,
            InitializerListQueues queues) : c_me(this, g_persistentAudio),
                                            m_config{config},
                                            m_threadPoolStreams{Threads::THREAD_NAME_AUDIO_STREAM_POOL},
                                            m_voicesVolumesCache{
                                                ranges::to<std::flat_map<Queue, float>>(
                                                    views::transform(
                                                        queues,
                                                        [](Queue const& queue)
                                                        {
                                                            return std::make_pair(queue, VOLUME_MAX);
                                                        }))}
        {
            THROW_EXC_AUDIO(CoCreateInstance(
                                __uuidof(MMDeviceEnumerator),
                                nullptr,
                                CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator),
                                reinterpret_cast<void**>(m_enumerator.GetAddressOf())),
                            L"Enum");
            THROW_EXC_AUDIO(m_enumerator->RegisterEndpointNotificationCallback(&m_clientAuto), L"Reg #2");
            InternalInit();
            MND_LOG(L"Persistent Audio created, name ");
        }

        void PersistentAudio::Shutdown()
        {
            lock_guard const lg(m_lockAudio);
            InternalShutdown();
            MND_LOG(L"Audio destroyed");
        }

        void PersistentAudio::Restart()
        {
            InsertTaskStream(&m_taskRestart);
        }

        /*void PersistentAudio::ShutdownOnError() noexcept
		{
			m_inRestart = true;
			InsertTaskStream(&m_taskShutdown);
		}*/

        inline void PersistentAudio::InsertTaskStream(
            TaskAudioGeneric* const task)
        {
            m_threadPoolStreams.InsertTask(task);
        }

        /*inline bool PersistentAudio::InternalSoundExists(const Cue& filename) const
		{
			return m_buffers.contains(filename);
		}*/

        bool PersistentAudio::InternalIsPlaying(
            Queue const& queue) const noexcept
        {
            if (IsReady())
                return m_xAudioState->operator[](queue).IsPlaying();
            else
                return false;
        }

        PersistentAudio::~PersistentAudio()
        {
            m_enumerator->UnregisterEndpointNotificationCallback(&m_clientAuto);
            Shutdown(); // Must be locked (implicit dtor is not enough)
        }

        void PersistentAudio::CreateSound(
            Cue const& filename,
            VectorBytes const& blob)
        {
            VectorBytes newBuf(
                &blob[sizeof WAVEFORMATEX],
                blob.data() + blob.size());
            lock_guard const lg(m_lockAudio);
            InsertOrAssignPreparedSound(
                filename,
                reinterpret_cast<WAVEFORMATEX const*>(blob.data()),
                move(newBuf));
        }

        PtrWaveBuffer PersistentAudio::GetPreparedSound(
            WAVEFORMATEX const* const waveFornatEx,
            VectorBytes&& buffer)
        {
            PtrWaveBuffer newReferenceWaveBuffer;
            newReferenceWaveBuffer.Attach(new WaveBuffer(
                *waveFornatEx,
                move(buffer),
                m_formatSignatures));
            return newReferenceWaveBuffer;
        }

        void PersistentAudio::TryEmplacePreparedSound(
            Cue const& filename,
            WAVEFORMATEX const* const waveFornatEx,
            VectorBytes&& buffer)
        {
            m_waveBuffers.try_emplace(
                filename,
                GetPreparedSound(
                    waveFornatEx,
                    move(buffer)));
        }

        void PersistentAudio::InsertOrAssignPreparedSound(
            Cue const& filename,
            WAVEFORMATEX const* const waveFornatEx,
            VectorBytes&& buffer)
        {
            m_waveBuffers.insert_or_assign(
                filename,
                GetPreparedSound(
                    waveFornatEx,
                    move(buffer)));
        }

        PtrWaveBuffer PersistentAudio::GetSound(
            Cue const& filename)
        {
            if (auto const waveBuffer(m_waveBuffers.find(filename)); m_waveBuffers.cend() != waveBuffer)
                return waveBuffer->second;
            else
                return nullptr;
        }

        void PersistentAudio::CreateStream(
            Cue const& filename,
            IStream* const stream)
        {
            lock_guard const lg(m_lockAudio);
            m_streams.emplace(filename, stream);
            m_streamsNames.emplace_back(filename);
        }

        void PersistentAudio::SetMasterVoiceVolume(
            float const volume)
        {
            lock_guard const lg(m_lockAudio);
            if (IsReady())
                m_xAudioState->SetMasterVoiceVolume(volume);
        }

        void PersistentAudio::SetVoiceVolumeGeneric(
            float const volume,
            Queue const& queue)
        {
            lock_guard const lg(m_lockAudio);
            if (InternalReadyContainsQueue(STREAM))
                m_xAudioState->operator[](queue).SetVoiceVolumeGeneric(volume);
        }

        void PersistentAudio::ResetQueue(
            Queue const& queue)
        {
            lock_guard const lg(m_lockAudio);
            InternalResetQueue(queue);
        }

        void PersistentAudio::ResetQueueDescribe()
        {
            lock_guard const lg(m_lockAudio);
            InternalResetQueue(DESCRIBE);
            OnDescVolumes();
        }

        void PersistentAudio::EnqueueSound(
            Cue const& filename,
            Queue const& queue,
            IWaveCallback* const callback)
        {
            lock_guard const lg(m_lockAudio);
            InternalEnqueueSound(
                filename,
                queue,
                callback);
        }

        void PersistentAudio::PlayImmediate(
            Cue const& filename,
            Queue const& queue,
            IWaveCallback* const callback)
        {
            lock_guard const lg(m_lockAudio);
            if (IsReady())
            {
                InternalResetQueue(queue);
                InternalEnqueueSound(filename, queue, callback);
            }
        }

        bool const PersistentAudio::IsEnabled() const noexcept
        {
            return m_config;
        }

        void PersistentAudio::PlayJingle(
            Cue const& filename)
        {
            if (IsEnabled())
                PlayImmediate(
                    filename,
                    JINGLE);
        }

        void PersistentAudio::Describe(
            VectorCue const& filenames,
            bool const resetQueue)
        {
            lock_guard const lg(m_lockAudio);
            if (IsReady())
            {
                SetVoiceVolumeGeneric(
                    VOLUME_SILENT,
                    STREAM);
                if (resetQueue)
                    InternalResetQueue(DESCRIBE);
                for (auto itInnner = filenames.cbegin(); filenames.cend() != itInnner; ++itInnner)
                {
                    if (filenames.cend() - 1 == itInnner)
                        EnqueueSound(*itInnner, DESCRIBE, &g_persistentAudio->m_stopDescribe);
                    else
                        EnqueueSound(*itInnner, DESCRIBE);
                }
            }
        }

        void PersistentAudio::InternalAfterWave(
            Queue const& queue)
        {
#if MONAD_HARDWARE_EXCEPTIONS == 1
            __try
            {
#endif
                if (IsReady())
                    m_xAudioState->operator[](queue).OnAfterWave();
#if MONAD_HARDWARE_EXCEPTIONS == 1
            }
            __except (Exceptions::filter(
                GetExceptionCode(),
                GetExceptionInformation()))
            {
            }
#endif
        }

        void PersistentAudio::InternalInit()
        {
            m_inRestart = true;
            /*size_t SleepMe(1);
			while (1024 > SleepMe && !IsDefaultAudioDevice())
			{
				Sleep(SleepMe);
				SleepMe <<= 1;
			}*/
            m_xAudioState = make_unique<XAudioState>();
            if (FAILED(m_xAudioState->Initialize()))
                m_xAudioState.reset();
            m_inRestart = false;
            MND_LOG(L"Audio created");
        }

        void PersistentAudio::InternalShutdown() noexcept
        {
            m_xAudioState.reset();
            m_inRestart = false;
        }

        /*void PersistentAudio::InternalSetMasterVolume(float volume)
		{
			m_masterVolume = volume;
			if (IsReady())
				m_xAudioState->SetMasterVolume(volume);
		}*/

        void PersistentAudio::InternalSetVoiceVolume(
            float const volume,
            Queue const& queue)
        {
            if (InternalContainsQueue(queue))
            {
                m_voicesVolumesCache[queue] = volume;
                InternalSetVoiceVolumeXAudio2(
                    volume,
                    queue);
            }
        }

        void PersistentAudio::InternalSetVoiceVolumeXAudio2(
            float const volume,
            Queue const& queue)
        {
            if (InternalReadyContainsQueue(queue))
                m_xAudioState->operator[](queue).SetVoiceVolume(volume);
        }

        bool PersistentAudio::InternalContainsQueue(
            Queue const& queue) const noexcept
        {
            return m_voicesVolumesCache.contains(queue);
        }

        bool PersistentAudio::InternalReadyContainsQueue(
            Queue const& queue) const noexcept
        {
            return IsReady() && InternalContainsQueue(queue);
        }

        void PersistentAudio::InternalResetQueue(
            Queue const& queue)
        {
            if (InternalReadyContainsQueue(queue))
                m_xAudioState->operator[](queue).ResetManager();
        }

        void PersistentAudio::InternalEnqueueSound(
            Cue const& filename,
            Queue const& queue,
            IWaveCallback* const callback)
        {
            if (InternalReadyContainsQueue(queue))
                if (auto snd = GetSound(filename); snd)
                    m_xAudioState->operator[](queue).AudioEnqueueSound({filename,
                                                                        callback,
                                                                        snd});
        }

        void PersistentAudio::InternalEnqueueStream(
            Cue const& filename)
        {
            InternalEnqueueSound(
                filename,
                STREAM,
                &m_nextWave);
        }

        void PersistentAudio::InternalRestart()
        {
            InternalInit();
            InternalSetStream();
        }

        bool PersistentAudio::IsPlaying(
            Queue const& queue) noexcept
        {
            if (InternalReadyContainsQueue(queue))
                return InternalIsPlaying(queue);
            else
                return false;
        }

        void PersistentAudio::StreamWave::OnAfterWave() noexcept
        {
            try
            {
                g_persistentAudio->InternalSetStream();
            }
            MONAD_CATCH;
        }

        void PersistentAudio::StopDescribe::OnAfterWave() noexcept
        {
            g_persistentAudio->SetVoiceVolumeGeneric(
                VOLUME_MAX,
                STREAM);
        }

        void PersistentAudio::InternalClearCurrentStream()
        {
            for (auto const& streamName : m_streamsNames)
                if (auto const itForRemoval = m_waveBuffers.find(streamName);
                    m_waveBuffers.cend() != itForRemoval)
                    m_waveBuffers.erase(itForRemoval);
        }

        bool PersistentAudio::InternalIsReadyAndIsEnabled() const noexcept
        {
            return IsReady() && IsEnabled();
        }

        void PersistentAudio::InternalStartStream()
        {
            if (!m_xAudioState || m_streamsNames.empty())
                return;
            OnDescVolumes();
            if (InternalIsReadyAndIsEnabled())
            {
                auto const& mediaStreamer = m_streams.find(
                    Cue{m_streamsNames.GetRandomString()});
                THROW_EXC_ONEND(
                    m_streams,
                    mediaStreamer,
                    L"Find Stream");
                auto newWaveBuf = mediaStreamer->second.ReadAll();
                if (InternalIsReadyAndIsEnabled())
                {
                    lock_guard const lg(m_lockAudio);
                    InternalClearCurrentStream();
                    TryEmplacePreparedSound(
                        mediaStreamer->first,
                        &mediaStreamer->second.GetOutputWaveFormatEx(),
                        move(newWaveBuf));
                    InternalEnqueueStream(mediaStreamer->first);
                }
            }
        }

        void PersistentAudio::SetStream()
        {
            lock_guard const lg(m_lockAudio);
            InternalSetStream();
        }

        void PersistentAudio::Mute()
        {
            lock_guard const lg(m_lockAudio);
            if (IsReady())
                m_xAudioState->Mute();
        }

        void PersistentAudio::OnDescVolumes()
        {
            if (InternalReadyContainsQueue(STREAM))
                m_xAudioState->operator[](STREAM)
                    .SetVoiceVolumeGeneric(
                        m_xAudioState->operator[](DESCRIBE).IsPlaying()
                            ? VOLUME_SILENT
                            : VOLUME_MAX);
        }

        float PersistentAudio::GetVolume(
            Queue const& queue) const noexcept
        {
            if (
                auto itVolume = m_voicesVolumesCache.find(queue);
                m_voicesVolumesCache.cend() != itVolume)
                return itVolume->second;
            return .0f;
        }

        /*bool PersistentAudio::IsDefaultAudioDevice() noexcept
		{
			IMMDevice* IMMD = nullptr;
			return S_OK == m_enumerator->
				GetDefaultAudioEndpoint(
					eRender,
					eConsole,
					&IMMD);
		}*/

        void PersistentAudio::InternalSetStream()
        {
            if (IsEnabled())
                InsertTaskStream(&m_taskStartStream);
        }

        void PersistentAudio::SetMuted()
        {
            lock_guard const lg(m_lockAudio);
            InternalSetMuted();
        }

        bool PersistentAudio::IsReady() const noexcept
        {
            return !InAnyCloseReason() && m_xAudioState && !m_inRestart;
        }

        void PersistentAudio::InternalSetMuted()
        {
            if (IsReady())
                if (IsEnabled())
                {
                    InternalSetVoiceVolume(
                        VOLUME_MAX,
                        STREAM);
                    InternalSetVoiceVolume(
                        VOLUME_MAX,
                        JINGLE);
                    InternalSetStream();
                }
                else
                    m_xAudioState->Mute();
        }
#pragma endregion

        PersistentAudio* g_persistentAudio = nullptr;
    } // namespace Audio
} // namespace Monad