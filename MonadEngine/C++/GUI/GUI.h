// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "Audio/Jingle.h"
#include "Pages/Page.h"
#include "GUIMath.h"
#include "Renderer/Shader.h"
#include "Renderer/ShaderMatrix.h"

namespace Monad::GUI
{
#pragma region Interfaces
    /// <summary>
    /// Interface defining click-handling behavior for UI elements.
    /// Supports input from various pointing devices, including the Xbox controller.
    /// </summary>
    struct Clickable : Kernel::EventPointerDownStub
    {
        Clickable(
            std::string const& pageNo,
            Audio::RandomJingle const& clicksSounds);

    protected:
        virtual void OnClick() = 0;
        virtual bool OnRegion() const noexcept = 0;
        inline bool IsInRegion() const noexcept { return c_pageNo == Pages::g_currentPage && OnRegion(); }
        inline void PlayClickJingle() const { c_clicksSounds.PlayJingle(); }

    private:
        bool OnPointerDownStub() final;

        /// <summary>
        /// Plays randomly selected jingles to enhance variability in audio feedback.
        /// </summary>
        Audio::RandomJingle const c_clicksSounds;
        std::string const c_pageNo;
    };
#pragma endregion Interfaces

#pragma region Primitives
    /// <summary>
    /// Abstract base class for renderable UI elements.
    /// </summary>
    struct Pane : Renderer::CalculatePosition<
                      Renderer::Shader>
    {
        Pane(
            DirectX::XMFLOAT4 const& positionOfCenter,
            TechniqueName const& technique,
            VectorResourceNames const& textureFilenames,
            MeshName const& meshFilename);
        using Super = Renderer::CalculatePosition<
            Renderer::Shader>;
        DirectX::XMFLOAT2 const GetPos() const noexcept;

    protected:
        void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;

        DirectX::XMFLOAT4 const m_positionOfCenter;
        VectorResourceNames const& m_textureFilenames;
    };
#pragma endregion Primitives
} // namespace Monad::GUI
