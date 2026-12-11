// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// Monad
#include "Fonts/EmojiManager.h"
#include "Fonts/FontManager.h"
#include "Button.h"
#include "Renderer/Metallic.h"

namespace Monad
{
    namespace GUI
    {
        constexpr float
            MOVE_HR = 0.195f,
            SCALE = 0.065f / 2.0f,
            SCALE_DIV2 = SCALE / 2.0f;

        /// <summary>
        /// Base dialog structure containing the minimal required elements.
        /// </summary>
        struct DialogGeneric : Renderer::Combine
        {
            friend Fonts::Text2Mesh;
            friend ManagerRadioButton;

            explicit DialogGeneric(
                std::string const& pageNo,
                DirectX::XMFLOAT4 const& dialogFrame,
                I18N::I18NString const& title);

        protected:
            Fonts::Text2Mesh& GetFont(
                ShaderResourceName const& fontName);
            DirectX::XMFLOAT4 GetInternalRect() const noexcept;
            void LabelCheckbox(
                Checkbox& checkbox,
                I18N::I18NString const& label);
            void LabelRadioButton(
                ManagerRadioButton::RadioButton& radioButton,
                I18N::I18NString const& label);

            Fonts::EmojiManager m_guiEmoji;
            struct GridInfo
            {
                DirectX::XMFLOAT4 m_contentMargin;
                float m_contentOffset, m_contentSize, m_contentBlock;
            };

        private:
            void OnNewMatrix(
                DirectX::XMFLOAT4X4& matrixToAlter) const noexcept final;
            void LabelTwoStatesButton(
                TwoStateButton& labeledTwoStatesButton,
                I18N::I18NString const& label,
                Fonts::FontStyle const& style);
            bool IsVisible() const noexcept final;

            Fonts::FontManager m_guiText;
            std::string const c_pageNo;
            DirectX::XMFLOAT4 const c_dlgRect;
            struct Border final : Renderer::ShaderMetallic
            {
                Border(
                    DirectX::XMFLOAT4 const& dialogFrame);
            } m_border;
            struct HR final : Renderer::ShaderMetallic
            {
                HR(
                    DirectX::XMFLOAT4 const& dialogFrame);
            } m_hr;
        };
        struct DialogFullScreenGeneric : DialogGeneric
        {
            explicit DialogFullScreenGeneric(
                std::string const& pageNo,
                I18N::I18NString const& title);
            explicit DialogFullScreenGeneric(
                std::string const& pageNo,
                I18N::I18NString const& title,
                I18N::I18NString const& message);
        };
    } // namespace GUI
} // namespace Monad
