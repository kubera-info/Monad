// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Changed.h"

// Monad
#include "Exceptions/Exceptions.h"
#include "Persistent.h"

namespace Monad::Audio
{
    HRESULT STDMETHODCALLTYPE MMNotificationClient::OnDefaultDeviceChanged(
        EDataFlow,
        ERole,
        LPCWSTR)
    {
        //if ((eRender == flow || eAll == flow) && eConsole == role /* && !Audio::g_persistentAudio->m_xAudioState */)
        try
        {
            g_persistentAudio->Restart();
        }
        MONAD_CATCH;

        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE MMNotificationClient::OnDeviceAdded(
        wchar_t const*)
    {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE MMNotificationClient::OnDeviceRemoved(
        wchar_t const*)
    {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE MMNotificationClient::OnDeviceStateChanged(
        wchar_t const*,
        DWORD)
    {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE MMNotificationClient::OnPropertyValueChanged(
        wchar_t const*,
        PROPERTYKEY const)
    {
        return S_OK;
    }
} // namespace Monad::Audio