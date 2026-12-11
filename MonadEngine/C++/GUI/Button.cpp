// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

// Me
#include "stdafx.h"
#include "Button.h"

// Monad
#include "Fonts/__MonadFont.h"
#include "Core/Win32ApplicationGeneric.h"
#include "Kernel/Format.h"
#include "Dialog.h"
#include "Repository/Repo.h"

using namespace DirectX;

namespace Monad
{
    using namespace Fonts;
    using namespace Kernel;
    using namespace Renderer;
    using namespace Repositories;

    namespace GUI
    {
        ForceConstForecolorType ForceConstForecolor;
        Button::Button(
            std::string const& pageNo,
            XMFLOAT4 const& positionOfCenter,
            IconicStyleGeneric const& style) : Pane{positionOfCenter, style.c_style.c_technique, style.c_icons, style.c_style.c_meshFilename},
                                               Clickable{pageNo, style.c_clicksSounds},
                                               m_forecolor{"forecolor"_constantBuffer},
                                               c_fnOnRegion{style.c_style.c_onRegionFun}
        {
            m_forecolor.GetBuffer() = style.c_rgb.GetFloatSRGB();
        }

        Button::Button(
            ForceConstForecolorType,
            std::string const& pageNo,
            XMFLOAT4 const& positionOfCenter,
            IconicStyleGeneric const& style) : Pane{positionOfCenter, style.c_style.c_technique, style.c_icons, style.c_style.c_meshFilename},
                                               Clickable{pageNo, style.c_clicksSounds},
                                               m_forecolor{"forecolor"_constantBuffer, style.c_rgb.GetFloatSRGB()},
                                               c_fnOnRegion{style.c_style.c_onRegionFun}
        {
            if (!m_textureFilenames.empty())
                m_shaderConfig.at(STAGE_MODE_WORLD).m_textures.emplace(T2_ART, Repositories::g_repositoryGeneric->m_shaderResources.GetMember(m_textureFilenames[0]));
        }

        bool Button::OnRegion() const noexcept
        {
            return c_fnOnRegion(m_positionOfCenter) && IsVisible() && !Monad::Pages::g_MorphingDecay->IsWorking();
        }

        void Button::OnComputePerWorldFrame(DirectX::XMFLOAT4X4 const& modelSpaceMatrix)
        {
            Pane::OnComputePerWorldFrame(modelSpaceMatrix);

            m_forecolor.SetMe(GetCurrentConfig().m_config);
        }

        TwoStateButton::TwoStateButton(
            std::string const& pageNo,
            XMFLOAT2 const& positionOfCenter,
            IconicStyleGeneric const& style) : Button{pageNo, {positionOfCenter.x, positionOfCenter.y, ICON_RADIUS, ICON_RADIUS}, style},
                                               c_rgbBackup{style.c_rgb.GetFloatSRGB()}
        {}

        void TwoStateButton::OnComputePerWorldFrame(
            XMFLOAT4X4 const& modelSpaceMatrix)
        {
            if (IsSelected())
                m_forecolor.GetBuffer() = c_rgbBackup;
            else
            {
                constexpr float deselectedGrey = 0.075f;
                m_forecolor.GetBuffer() = {deselectedGrey, deselectedGrey, deselectedGrey};
            }
            Button::OnComputePerWorldFrame(modelSpaceMatrix);
        }

        void TwoStateButton::SetIcon() noexcept
        {
            switch (m_textureFilenames.size())
            {
            case 0:
                break;
            case 1:
                m_shaderConfig.at(STAGE_MODE_WORLD).m_textures[T2_ART] =
                    Repositories::g_repositoryGeneric->m_shaderResources.GetMember(m_textureFilenames[0]);
                break;
            default:
                m_shaderConfig.at(STAGE_MODE_WORLD).m_textures[T2_ART] =
                    Repositories::g_repositoryGeneric->m_shaderResources.GetMember(m_textureFilenames[IsSelected() ? 0 : 1]);
            }
        }

        Checkbox::Checkbox(
            std::string const& pageNo,
            XMFLOAT2 const& positionOfCenter,
            IconicStyleGeneric const& style,
            bool& isSelected) : TwoStateButton{
                                    pageNo,
                                    positionOfCenter,
                                    style},
                                m_isSelected{isSelected}
        {
            SetIcon();
        }

        bool Checkbox::IsSelected() const noexcept
        {
            return m_isSelected;
        }

        void Checkbox::OnClick()
        {
            m_isSelected = !m_isSelected;
            SetIcon();
        }

        ManagerRadioButton::RadioButton::RadioButton(
            std::string const& pageNo,
            uint32_t const pos,
            XMFLOAT2 const& positionOfCenter,
            ManagerRadioButton& manager,
            IconicStyleGeneric const& style,
            OptionalI18NString const label) : TwoStateButton{
                                                  pageNo,
                                                  positionOfCenter,
                                                  style},
                                              c_pos{pos},
                                              m_manager{manager}
        {
            if (label)
                m_manager.LabelRadioButton(
                    *this,
                    *label);
            else
                m_manager.NoLabelRadioButton(*this);
            SetIcon();
        }

        bool ManagerRadioButton::RadioButton::IsSelected() const noexcept
        {
            return m_manager.GetSelected() == this;
        }

        void ManagerRadioButton::RadioButton::OnClick()
        {
            m_manager.SetSelected(this);
        }

        ManagerRadioButton::ManagerRadioButton(
            DialogGeneric& parent,
            uint32_t& radioSelected) noexcept : m_parent{parent},
                                                m_radioSelected{radioSelected}
        {}

        void ManagerRadioButton::SetSelectedRaw(
            RadioButton const* radioButton) noexcept
        {
            m_radioSelected = radioButton->c_pos;
        }

        void ManagerRadioButton::SetSelected(
            RadioButton const* radioButton) noexcept
        {
            auto radio = std::ranges::find_if(
                m_radioStates,
                [=](RadioButton const* radioToCheck) noexcept
                {
                    return radioToCheck == radioButton;
                });
            if (radio != m_radioStates.cend())
            {
                m_radioSelected = radioButton->c_pos;
                for (auto& eachRadioButton : m_radioStates)
                    eachRadioButton->SetIcon();
                return;
            }
            assert(false);
        }

        ManagerRadioButton::RadioButton* ManagerRadioButton::GetSelected() noexcept
        {
            auto radio = std::ranges::find_if(
                m_radioStates,
                [=](RadioButton const* radioToCheck) noexcept
                {
                    return radioToCheck->c_pos == m_radioSelected;
                });
            if (m_radioStates.cend() != radio)
                return *radio;
            return nullptr;
        }

        void ManagerRadioButton::LabelRadioButton(
            RadioButton& radioButton,
            I18N::I18NString const& title)
        {
            m_parent.LabelRadioButton(
                radioButton,
                title);
            m_radioStates.push_back(&radioButton);
        }

        void ManagerRadioButton::NoLabelRadioButton(
            RadioButton& radioButton)
        {
            m_parent.AddRenderedObject(&radioButton);
            m_radioStates.push_back(&radioButton);
        }

        ButtonOneToolbarGeneric::ButtonOneToolbarGeneric(
            std::string const& pageNo,
            XMFLOAT2 const& positionOfCenter,
            IconicStyleGeneric const& style) : Button{
                                                   ForceConstForecolor,
                                                   pageNo,
                                                   {positionOfCenter.x, positionOfCenter.y, ICON_RADIUS, ICON_RADIUS},
                                                   style}
        {}
    } // namespace GUI
} // namespace Monad
