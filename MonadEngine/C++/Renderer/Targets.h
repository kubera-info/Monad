// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "Tex.h"

namespace Monad::Renderer
{
    struct RenderTargetDepthStencilGeneric
    {
    protected:
        RenderTargetDepthStencilGeneric() = default;

    public:
        void Reset() noexcept;
        struct PassIDs
        {
            int32_t const c_typeID;
            OptionalUInt const m_texID;
            D3D12_RESOURCE_STATES const c_resourceState;
        };
        struct PassIDsRenderTarget : PassIDs
        {
            PassIDsRenderTarget(
                int32_t const renderTargetID,
                FormatAndClearRenderTarget const& viewDesc,
                OptionalUInt const texID = std::nullopt,
                D3D12_RESOURCE_STATES const resourceState = D3D12_RESOURCE_STATE_RESOLVE_SOURCE) noexcept;

            FormatAndClearRenderTarget const& c_viewDesc;
        };
        struct PassIDsDepthStencil : PassIDs
        {
            PassIDsDepthStencil(
                int32_t const depthStencilID,
                FormatAndClearDepthStencil const& viewDesc,
                D3D12_RESOURCE_STATES const resourceState = D3D12_RESOURCE_STATE_DEPTH_WRITE) noexcept;

            FormatAndClearDepthStencil const& c_viewDesc;
        };

    protected:
        using OptionalPassIDsRenderTarget = std::optional<PassIDsRenderTarget>;
        using OptionalPassIDsDepthStencil = std::optional<PassIDsDepthStencil>;
        void CreateTargetDepthStencilGeneric(
#if defined _DEBUG
            std::wstring name,
#endif
            OptionalPassIDsRenderTarget const& renderTarget,
            OptionalPassIDsDepthStencil const& depthStencil,
            long dx,
            long dy,
            uint32_t sampleCount = 1);
        RenderTargetDepthStencilGeneric(RenderTargetDepthStencilGeneric const&) = delete;
        RenderTargetDepthStencilGeneric& operator=(RenderTargetDepthStencilGeneric const&) = delete;
        RenderTargetDepthStencilGeneric(RenderTargetDepthStencilGeneric&&) = delete;
        RenderTargetDepthStencilGeneric& operator=(RenderTargetDepthStencilGeneric&&) = delete;

    public:
        void SetMe() noexcept;

        Textures::Texture& GetRtTexture() noexcept;
        ID3D12Resource* GetRtResource() noexcept;
        D3D12_CLEAR_VALUE const& GetRtClearValue() const noexcept;

        Textures::Texture& GetDsTexture() noexcept;
        ID3D12Resource* GetDsResource() noexcept;

    private:
        struct OneRes
        {
            inline OneRes(
                int32_t id,
                long dx,
                long dy,
                DXGI_FORMAT format,
                D3D12_RESOURCE_FLAGS flags,
                OptionalUInt resID,
                uint32_t sampleCount,
                D3D12_RESOURCE_STATES state,
                D3D12_CLEAR_VALUE clearValue);

            int32_t m_onHeapID;
            D3D12_CLEAR_VALUE c_clearValue;
            Textures::Texture m_texture;
        };
        std::optional<OneRes> c_renderTarget, c_depthStencil;
        D3D12_RECT m_scissorRect;
        D3D12_VIEWPORT m_viewPort;
    };

    struct RenderTarget final : RenderTargetDepthStencilGeneric
    {
        RenderTarget();
        void CreateRenderTarget(
#if defined _DEBUG
            std::wstring name,
#endif
            PassIDsRenderTarget const& renderTarget,
            long dx,
            long dy,
            uint32_t sampleCount = 1);

        DirectX::XMFLOAT4 m_clearColor;
    };

    struct DepthStencil : RenderTargetDepthStencilGeneric
    {
        DepthStencil();
        void CreateDepthStencil(
#if defined _DEBUG
            std::wstring name,
#endif
            PassIDsDepthStencil const& depthStencil,
            long dx,
            long dy,
            uint32_t sampleCount = 1);
    };

    struct RenderTargetDepthStencil : RenderTargetDepthStencilGeneric
    {
        RenderTargetDepthStencil();
        void CreateRenderTargetDepthStencil(
#if defined _DEBUG
            std::wstring name,
#endif
            PassIDsRenderTarget const& renderTarget,
            PassIDsDepthStencil const& depthStencil,
            long dx,
            long dy,
            uint32_t sampleCount = 1);
    };
} // namespace Monad::Renderer