// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "__MonadFont.h"
#include "Core/DXSample.h"
#include "GUI/GUIMath.h"
#include "I18N/I18N.h"
#include "EmojiBuilder.h"
#include "Renderer/MeshCore.h"

namespace Monad
{
    namespace GUI
    {
        struct DialogGeneric;
    }
    namespace Fonts
    {
        struct FontStyle
        {
            FONT_STYLES const c_style;
            DirectX::XMFLOAT2 const c_fontSize;
            DirectX::XMFLOAT3 const c_color;
        };
        inline constexpr FontStyle
            FONT_STYLE_OF_DIALOG_TITLE{
                FONT_STYLES::BOLD,
                {1.5f, 1.75f},
                {.025f, .025f, 1.0f}},
            INNER_FONT_STYLE{
                FONT_STYLES::ITALIC,
                {2.5f, 2.5f * 1.25f},
                {.75f, 0.0f, .1f}},
            REPORT_FONT_STYLE{
                FONT_STYLES::NORMAL,
                {1.0f, 1.25f},
                {.125f, .05f, .0f}};

        struct ForecolorGeneric final : Renderer::CB::ForecolorInstance
        {
            ForecolorGeneric(
                ConstantBufferName const& counter) noexcept;

        private:
            Kernel::Me<ForecolorGeneric> const c_me;
        } extern* g_forecolorFontGeneric;

        using TexGUI = Renderer::ShaderTextured<Renderer::ShaderNoLight>;

        /// <summary>
        /// Class responsible for text rendering, generating a custom mesh using font data.
        /// </summary>
        struct Text2Mesh final : TexGUI, Kernel::EventLanguageChangeFontStub
        {
            using OptionalCarriage = std::optional<DirectX::XMFLOAT2>;
            Text2Mesh(
                GUI::DialogGeneric& ownerDialog,
                ShaderResourceName const& fontName);
            void AddRenderedText(
                FontStyle const& style,
                OptionalCarriage const& origin,
                I18N::I18NString const& renderedText,
                std::wstring const parameters = L"");
            float GetLinesHeight(
                float fontSize) const noexcept;
            ///<summary>
            /// Generates a combined mesh for all written text elements.
            /// </summary>
            void Commit();

        private:
            /// <summary>
            /// Regenerates font and emoji meshes to update text rendering.
            /// </summary>
            /// <returns></returns>
            bool OnLanguageChangeFontStub() final;
            void OnComputePerWorldFrame(
                DirectX::XMFLOAT4X4 const& modelSpaceMatrix) final;
            struct RenderingRecorderAtom
            {
                FontStyle const m_style;
                OptionalCarriage const m_origin;
                I18N::I18NString const m_renderedText;
            };
            /// <summary>
            /// Adds a string for future rendering.
            /// </summary>
            /// <param name="atom">A simple text to render</param>
            inline void RenderText(
                RenderingRecorderAtom const& atom);

            GUI::DialogGeneric& m_ownerDialog;
            Font const& c_fontMeta;
            Renderer::InputLayout::MeshBuilderFont m_textToRender;
            std::vector<RenderingRecorderAtom> m_recorders;
            std::wstring m_parameter;
        };
    } // namespace Fonts
} // namespace Monad
