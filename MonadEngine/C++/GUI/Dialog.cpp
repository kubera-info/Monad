// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Dialog.h"

// Monad
#include "Globals/__MonadGlobals.h"
#include "Fonts/FontBuilder.h"
#include "Kernel/Format.h"
#include "Frame.h"
#include "Pages/Page.h"
#include "I18N/I18N.h"

using namespace DirectX;

namespace Monad
{
    namespace GUI
    {
        using namespace Fonts;
        using namespace I18N;
        using namespace Kernel;
        using namespace Renderer;
        using namespace Repositories;

        namespace
        {
            constexpr XMFLOAT4 MAX_DIALOG{-1.0f, -1.0f, 1.0f, 1.0f};
            constexpr float LEFT_PADDING = 0.04f;
            I18NString const HORIZONTAL_ELLIPSIS{L"\x2026"_en_US};
        } // namespace
        DialogGeneric::DialogGeneric(
            std::string const& pageNo,
            XMFLOAT4 const& dialogFrame,
            I18N::I18NString const& title) : c_pageNo{pageNo},
                                             c_dlgRect{
                                                 dialogFrame.x,
                                                 dialogFrame.y * LANDSCAPE_RATIO,
                                                 dialogFrame.z,
                                                 dialogFrame.w * LANDSCAPE_RATIO},
                                             m_hr{dialogFrame},
                                             m_border{dialogFrame}
        {
            AddRenderedObjects({&m_hr,
                                &m_border,
                                &m_guiEmoji});
            auto& text = GetFont(FONT_CENTURY_GOTHIC);
            text.AddRenderedText(
                Fonts::FONT_STYLE_OF_DIALOG_TITLE,
                XMFLOAT2{
                    -dialogFrame.z + LEFT_PADDING,
                    dialogFrame.w - 0.048f},
                title);
        }

        Text2Mesh& DialogGeneric::GetFont(
            ShaderResourceName const& fontName)
        {
            return m_guiText.GetFont(
                *this,
                fontName);
        }

        DialogGeneric::HR::HR(XMFLOAT4 const& dialogFrame) : ShaderMetallic{
                                                                 "metallic_hr"_technique,
                                                                 "hr"_mesh,
                                                                 Globals::g_hrColors,
                                                                 {abs(dialogFrame.x - dialogFrame.z) / 2.0f,
                                                                  dialogFrame.w - MOVE_HR,
                                                                  dialogFrame.x + abs(dialogFrame.x - dialogFrame.z) / 2.0f,
                                                                  abs(dialogFrame.x - dialogFrame.z)}}
        {}

        DialogGeneric::Border::Border(
            XMFLOAT4 const& dialogFrame) : ShaderMetallic{
                                               "metallic_border"_technique,
                                               DialogBorderMesh(dialogFrame),
                                               Globals::g_borderColors,
                                               dialogFrame}
        {}

        XMFLOAT4 DialogGeneric::GetInternalRect() const noexcept
        {
            return {
                c_dlgRect.x + SCALE,
                c_dlgRect.y + SCALE,
                c_dlgRect.z - SCALE,
                c_dlgRect.w - MOVE_HR * LANDSCAPE_RATIO};
        }

        struct FontStyle2 : FontStyle
        {
            constexpr FontStyle2(XMFLOAT3 const& color) noexcept : FontStyle{
                                                                       Fonts::FONT_STYLES::BOLD,
                                                                       {1.275f, 1.4f},
                                                                       {color}}
            {}
        } const FONT_STYLE_CHECKBOX{
            {.04f, .1f, .3f}},
            FONT_STYLE_RADIO_BUTTON{{.28f, .1f, .17f}};

        void DialogGeneric::OnNewMatrix(
            XMFLOAT4X4& matrixToAlter) const noexcept
        {
            XMStoreFloat4x4(
                &matrixToAlter,
                XMLoadFloat4x4(Renderer::g_dataMorphingMatrix) * XMLoadFloat4x4(&matrixToAlter));
        }

        void DialogGeneric::LabelTwoStatesButton(
            TwoStateButton& labeledTwoStatesButton,
            I18N::I18NString const& label,
            Fonts::FontStyle const& style)
        {
            AddRenderedObject(&labeledTwoStatesButton);
            GetFont(FONT_TIMES_NEW_ROMAN).AddRenderedText(style, labeledTwoStatesButton.GetPos(), label);
        }

        bool DialogGeneric::IsVisible() const noexcept
        {
            return c_pageNo == Pages::g_currentPage;
        }

        void DialogGeneric::LabelCheckbox(
            Checkbox& checkbox,
            I18N::I18NString const& label)
        {
            LabelTwoStatesButton(
                checkbox,
                label,
                FONT_STYLE_CHECKBOX);
        }

        void DialogGeneric::LabelRadioButton(
            ManagerRadioButton::RadioButton& radioButton,
            I18N::I18NString const& label)
        {
            LabelTwoStatesButton(
                radioButton,
                label,
                FONT_STYLE_RADIO_BUTTON);
        }

        DialogFullScreenGeneric::DialogFullScreenGeneric(
            std::string const& pageNo,
            I18N::I18NString const& title) : DialogGeneric{
                                                 pageNo,
                                                 MAX_DIALOG,
                                                 title}
        {}

        DialogFullScreenGeneric::DialogFullScreenGeneric(
            std::string const& pageNo,
            I18N::I18NString const& title,
            I18N::I18NString const& message) : DialogFullScreenGeneric{
                                                   pageNo,
                                                   title}
        {
            auto& text = GetFont(FONT_CENTURY_GOTHIC);
            text.AddRenderedText(
                INNER_FONT_STYLE,
                std::make_optional<XMFLOAT2>(
                    -1.0f + LEFT_PADDING,
                    .75f),
                message);
            if (!message.GetVal().contains(L"?"))
                text.AddRenderedText(
                    INNER_FONT_STYLE,
                    {},
                    HORIZONTAL_ELLIPSIS);
        }
    } // namespace GUI
} // namespace Monad