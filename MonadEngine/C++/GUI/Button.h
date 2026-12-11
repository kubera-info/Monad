// ##########################################################################
// ### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
// ##########################################################################

#pragma once

// STD
#include <variant>

// Monad
#include "GUI.h"
#include "LookAndFeel.h"
#include "I18N/I18N.h"
#include "Renderer/ShaderMatrix.h"

namespace Monad::GUI
{
    struct ForceConstForecolorType
    {
    } extern ForceConstForecolor;

    /// <summary>
    /// Abstract base class representing a generic button.
    /// </summary>
    struct Button : Pane, Clickable
    {
        Button(
            std::string const& pageNo,
            DirectX::XMFLOAT4 const& positionOfCenter,
            IconicStyleGeneric const& style);

        Button(
            ForceConstForecolorType force,
            std::string const& pageNo,
            DirectX::XMFLOAT4 const& positionOfCenter,
            IconicStyleGeneric const& style);

    protected:
        void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) override;

        Renderer::CB::ForecolorInstance m_forecolor;

    private:
        bool OnRegion() const noexcept final;

        MeshStyle::FnOnRegion const c_fnOnRegion;
    };

    /// <summary>
    /// Abstract base class shared by checkbox and radio button controls.
    /// </summary>
    struct TwoStateButton : Button
    {
        TwoStateButton(
            std::string const& pageNo,
            DirectX::XMFLOAT2 const& positionOfCenter,
            IconicStyleGeneric const& style);

    protected:
        void OnComputePerWorldFrame(
            DirectX::XMFLOAT4X4 const& modelSpaceMatrix) final;
        virtual bool IsSelected() const noexcept = 0;
        void SetIcon() noexcept;

    private:
        DirectX::XMFLOAT3 const c_rgbBackup;
    };

    struct Checkbox : TwoStateButton
    {
        Checkbox(
            std::string const& pageNo,
            DirectX::XMFLOAT2 const& positionOfCenter,
            IconicStyleGeneric const& style,
            bool& isSelected);

    protected:
        void OnClick() override;

    private:
        bool IsSelected() const noexcept final;

        bool& m_isSelected;
    };

    struct DialogGeneric;
    /// <summary>
    /// Controller class responsible for coordinating a set of radio buttons.
    /// </summary>
    struct ManagerRadioButton
    {
        struct RadioButton : TwoStateButton
        {
            friend ManagerRadioButton;

            using OptionalI18NString = std::optional<I18N::I18NString const>;
            RadioButton(
                std::string const& pageNo,
                uint32_t const pos,
                DirectX::XMFLOAT2 const& positionOfCenter,
                ManagerRadioButton& manager,
                IconicStyleGeneric const& style,
                OptionalI18NString const label = std::nullopt);

        private:
            bool IsSelected() const noexcept final;

        protected:
            void OnClick() override;

            uint32_t const c_pos;

        protected:
            ManagerRadioButton& m_manager;
        };

    public:
        ManagerRadioButton(
            DialogGeneric& parent,
            uint32_t& radioSelected) noexcept;
        void SetSelectedRaw(
            RadioButton const* radioButton) noexcept;
        void SetSelected(
            RadioButton const* radioButton) noexcept;
        void LabelRadioButton(
            RadioButton& radioButton,
            I18N::I18NString const& title);
        void NoLabelRadioButton(RadioButton& radioButton);
        RadioButton* GetSelected() noexcept;

    private:
        DialogGeneric& m_parent;
        uint32_t& m_radioSelected;
        Kernel::VectorNoCtor<RadioButton*> m_radioStates;
    };

    struct ButtonOneToolbarGeneric : Button
    {
    protected:
        ButtonOneToolbarGeneric(
            std::string const& pageNo,
            DirectX::XMFLOAT2 const& positionOfCenter,
            IconicStyleGeneric const& style);
    };
} // namespace Monad::GUI
