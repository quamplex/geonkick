/**
 * File name: envelope_widget.cpp
 * Project: Geonkick (A percussive synthesizer)
 *
 * Copyright (C) 2017 Iurie Nistor
 *
 * This file is part of Geonkick.
 *
 * GeonKick is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#include "envelope_widget.h"
#include "general_envelope.h"
#include "oscillator_envelope.h"
#include "envelope_draw_area.h"
#include "geonkick_button.h"
#include "ViewState.h"
#include "GeonkickModel.h"
#include "OscillatorModel.h"
#include "GeonkickConfig.h"
#include "LayerModel.h"
#include "LayersModel.h"

#include "RkImage.h"
#include "RkContainer.h"
#include "RkLabel.h"

#include <algorithm>

RK_DECLARE_IMAGE_RC(separator);
RK_DECLARE_IMAGE_RC(bezier_mode_button);
RK_DECLARE_IMAGE_RC(bezier_mode_button_on);
RK_DECLARE_IMAGE_RC(bezier_mode_button_hover);
RK_DECLARE_IMAGE_RC(copy_button_small);
RK_DECLARE_IMAGE_RC(copy_button_small_hover);
RK_DECLARE_IMAGE_RC(copy_button_small_on);
RK_DECLARE_IMAGE_RC(paste_button_small);
RK_DECLARE_IMAGE_RC(paste_button_small_hover);
RK_DECLARE_IMAGE_RC(paste_button_small_on);
#ifndef GEONKICK_BASIC_VERSION
RK_DECLARE_IMAGE_RC(layer1_button);
RK_DECLARE_IMAGE_RC(layer1_button_hover);
RK_DECLARE_IMAGE_RC(layer1_button_on);
RK_DECLARE_IMAGE_RC(layer2_button);
RK_DECLARE_IMAGE_RC(layer2_button_hover);
RK_DECLARE_IMAGE_RC(layer2_button_on);
RK_DECLARE_IMAGE_RC(layer3_button);
RK_DECLARE_IMAGE_RC(layer3_button_hover);
RK_DECLARE_IMAGE_RC(layer3_button_on);
#endif // GEONKICK_BASIC_VERSION

EnvelopeWidget::EnvelopeWidget(GeonkickWidget *parent, GeonkickModel *model)
        : GeonkickWidget(parent)
        , drawArea{nullptr}
        , bezierModeButton {nullptr}
        , geonkickModel{model}
        , dspProxy{geonkickModel->getDspProxy()}
        , oscillators{geonkickModel->getOscillatorModels()}
{
        setSize(850, 305);

        // Create drawing area.
        drawArea = new EnvelopeWidgetDrawingArea(this, dspProxy);
        auto rect = drawArea->getDrawingArea();

        // Oscillator1 envelope
        auto oscillator = oscillators[static_cast<int>(OscillatorModel::Type::Oscillator1)];
        auto envelope = std::make_unique<OscillatorEnvelope>(oscillator, rect);
        envelope->setCategory(Envelope::Category::Oscillator1);
        envelopes.insert({static_cast<int>(Envelope::Category::Oscillator1),
                        std::move(envelope)});

        // Oscillator2 envelope
        oscillator = oscillators[static_cast<int>(OscillatorModel::Type::Oscillator2)];
        envelope = std::make_unique<OscillatorEnvelope>(oscillator, rect);
        envelope->setCategory(Envelope::Category::Oscillator2);
        envelopes.insert({static_cast<int>(Envelope::Category::Oscillator2),
                        std::move(envelope)});

        // Oscillator3 envelope
        oscillator = oscillators[static_cast<int>(OscillatorModel::Type::Oscillator3)];
        envelope = std::make_unique<OscillatorEnvelope>(oscillator, rect);
        envelope->setCategory(Envelope::Category::Oscillator3);
        envelopes.insert({static_cast<int>(Envelope::Category::Oscillator3),
                        std::move(envelope)});

        // General envelope
        auto generalEnvelope = std::make_unique<GeneralEnvelope>(dspProxy, rect);
        generalEnvelope->setCategory(Envelope::Category::InstrumentGlobal);
        envelopes.insert({static_cast<int>(Envelope::Category::InstrumentGlobal),
                        std::move(generalEnvelope)});
        createButtomMenu();
        showEnvelope(Envelope::Category::InstrumentGlobal, Envelope::Type::Amplitude);
        RK_ACT_BIND(viewState(), envelopeChanged,
                    RK_ACT_ARGS(Envelope::Category category, Envelope::Type envelope),
                    this, showEnvelope(category, envelope));

        createZoomInfoLabel();
        createPointInfoLabel();
        drawArea->show();
}

void EnvelopeWidget::createButtomMenu()
{
        auto buttomAreaWidget = new GeonkickWidget(drawArea);
        buttomAreaWidget->setBackgroundColor(40, 40, 40);
#ifndef GEONKICK_BASIC_VERSION
        const auto layerCount = geonkickModel->layers()->layers().size();
        buttomAreaWidget->setFixedSize(24 * (1 + layerCount) + 2 * 22 + 10
                                       + 2 * (layerCount + 5), 20);
#else
        buttomAreaWidget->setFixedSize(25, 20);
#endif // GEONKICK_BASIC_VERSION
        buttomAreaWidget->setPosition(55 + drawArea->x(),
                                      drawArea->y() + drawArea->height() - buttomAreaWidget->height() - 6);

        auto menuContainer = new RkContainer(buttomAreaWidget);
        menuContainer->setSpacing(2);
        createBezierModeControls(buttomAreaWidget, menuContainer);
#ifndef GEONKICK_BASIC_VERSION
        createLayersControls(buttomAreaWidget, menuContainer);
#endif // GEONKICK_BASIC_VERSION
        buttomAreaWidget->show();
}

void EnvelopeWidget::createBezierModeControls(GeonkickWidget* widget, RkContainer *container)
{
        const bool bezierMode = GeonkickConfig().isBezierMode();
        drawArea->setBezierMode(bezierMode);

        bezierModeButton = new GeonkickButton(widget);
        bezierModeButton->setSize(24, 18);
        bezierModeButton->setCheckable(true);
        bezierModeButton->setPressed(bezierMode);
        bezierModeButton->setImage(RK_RC_IMAGE(bezier_mode_button),
                                  RkButton::State::Unpressed);
        bezierModeButton->setImage(RK_RC_IMAGE(bezier_mode_button_on),
                                  RkButton::State::Pressed);
        bezierModeButton->setImage(RK_RC_IMAGE(bezier_mode_button_hover),
                                  RkButton::State::UnpressedHover);
        bezierModeButton->setImage(RK_RC_IMAGE(bezier_mode_button_hover),
                                  RkButton::State::PressedHover);
        RK_ACT_BIND(bezierModeButton,
                    toggled,
                    RK_ACT_ARGS(bool pressed),
                    this,
                    enableBezierMode(pressed));

        container->addWidget(bezierModeButton);
}

#ifndef GEONKICK_BASIC_VERSION
void EnvelopeWidget::createLayersControls(GeonkickWidget* widget,
                                          RkContainer *container)
{
        struct ButtonImage {
                RkImage normal;
                RkImage hover;
                RkImage pressed;
        };

        const std::vector<ButtonImage> buttonImages {
                {RK_RC_IMAGE(layer1_button),
                 RK_RC_IMAGE(layer1_button_hover),
                 RK_RC_IMAGE(layer1_button_on)},
                {RK_RC_IMAGE(layer2_button),
                 RK_RC_IMAGE(layer2_button_hover),
                 RK_RC_IMAGE(layer2_button_on)},
                {RK_RC_IMAGE(layer3_button),
                 RK_RC_IMAGE(layer3_button_hover),
                 RK_RC_IMAGE(layer3_button_on)}};

        auto* layersModel = geonkickModel->layers();
        const auto layerCount = std::min(buttonImages.size(),
                                         layersModel->layers().size());

        container->addSpace(5);
        for (size_t i = 0; i < layerCount; i++) {
                auto layerButton = new GeonkickButton(widget);
                layerButton->setSize(24, 18);
                layerButton->setPressed(layersModel->currentLayer() == i);
                const auto& buttonImage = buttonImages[i];
                layerButton->setImage(buttonImage.normal,
                                      RkButton::State::Unpressed);
                layerButton->setImage(buttonImage.hover,
                                      RkButton::State::UnpressedHover);
                layerButton->setImage(buttonImage.pressed,
                                      RkButton::State::Pressed);
                container->addWidget(layerButton);
                RK_ACT_BIND(layerButton,
                            pressed,
                            RK_ACT_ARGS(),
                            layersModel,
                            setCurrentLayer(i));
                RK_ACT_BIND(layersModel->layers()[i],
                            activated,
                            RK_ACT_ARGS(bool b),
                            layerButton,
                            setPressed(b));
        }

        container->addSpace(5);

        auto copyLayerButton = new GeonkickButton(widget);
        copyLayerButton->setType(RkButton::ButtonType::ButtonPush);
        copyLayerButton->setFixedSize(22, 13);
        copyLayerButton->setImage(RK_RC_IMAGE(copy_button_small),
                                  RkButton::State::Unpressed);
        copyLayerButton->setImage(RK_RC_IMAGE(copy_button_small_hover),
                                  RkButton::State::UnpressedHover);
        copyLayerButton->setImage(RK_RC_IMAGE(copy_button_small_hover),
                                  RkButton::State::PressedHover);
        copyLayerButton->setImage(RK_RC_IMAGE(copy_button_small_on),
                                  RkButton::State::Pressed);
        container->addWidget(copyLayerButton);
        RK_ACT_BIND(copyLayerButton,
                    pressed,
                    RK_ACT_ARGS(),
                    dspProxy,
                    copyLayer());

        auto pasteLayerButton = new GeonkickButton(widget);
        pasteLayerButton->setType(RkButton::ButtonType::ButtonPush);
        pasteLayerButton->setFixedSize(22, 13);
        pasteLayerButton->setImage(RK_RC_IMAGE(paste_button_small),
                                   RkButton::State::Unpressed);
        pasteLayerButton->setImage(RK_RC_IMAGE(paste_button_small_hover),
                                   RkButton::State::UnpressedHover);
        pasteLayerButton->setImage(RK_RC_IMAGE(paste_button_small_hover),
                                   RkButton::State::PressedHover);
        pasteLayerButton->setImage(RK_RC_IMAGE(paste_button_small_on),
                                   RkButton::State::Pressed);
        container->addWidget(pasteLayerButton);
        RK_ACT_BIND(pasteLayerButton,
                    pressed,
                    RK_ACT_ARGS(),
                    dspProxy,
                    pasteLayer());
}
#endif // GEONKICK_BASIC_VERSION

void EnvelopeWidget::createPointInfoLabel()
{
        auto pointInfoLabel = new RkLabel(drawArea);
        pointInfoLabel->setBackgroundColor(drawArea->background());
        pointInfoLabel->setTextColor({200, 200, 200});
        pointInfoLabel->setFixedSize(150, 16);
        pointInfoLabel->setPosition(drawArea->width() - 160, drawArea->height() - pointInfoLabel->height() - 7);
        pointInfoLabel->show();
        RK_ACT_BIND(drawArea, isOverPoint,
                    RK_ACT_ARGS(const std::string &info),
                    pointInfoLabel, setText(info));
}

void EnvelopeWidget::createZoomInfoLabel()
{
        auto zoomInfo = "1:" + Geonkick::doubleToStr(drawArea->getEnvelope()->getZoom(), 0);
        auto zoomInfoLabel = new RkLabel(drawArea, zoomInfo);
        zoomInfoLabel->setBackgroundColor(drawArea->background());
        zoomInfoLabel->setTextColor({180, 180, 180});
        zoomInfoLabel->setFixedSize(30, 16);
        zoomInfoLabel->setPosition(10, drawArea->height() - zoomInfoLabel->height() - 8);
        RK_ACT_BIND(drawArea, zoomUpdated,
                    RK_ACT_ARGS(const std::string &info),
                    zoomInfoLabel, setText("1:" + info));
}

void EnvelopeWidget::updateInstrumentWaveform(std::shared_ptr<RkImage> waveformImage)
{
        if (waveformImage && !waveformImage->isNull())
                drawArea->updateInstrumentWaveform(waveformImage);
}

Envelope* EnvelopeWidget::getEnvelope(Envelope::Category category)
{
        if (auto res = envelopes.find(static_cast<int>(category)); res != envelopes.end())
                return res->second.get();
        return nullptr;
}

void EnvelopeWidget::showEnvelope(Envelope::Category category, Envelope::Type type)
{
        if (auto envelope = getEnvelope(category); envelope) {
                envelope->setType(type);
                drawArea->setEnvelope(envelope);
        }
}

void EnvelopeWidget::hideEnvelope(bool b)
{
        drawArea->setHideEnvelope(b);
}

void EnvelopeWidget::updateGui()
{
        for (const auto &envelope: envelopes)
                envelope.second->updateEnvelope();
        drawArea->update();
}

OscillatorModel* EnvelopeWidget::getCurrentOscillator() const
{
        if (auto envelope = drawArea->getEnvelope(); envelope)
                return static_cast<OscillatorEnvelope*>(envelope)->getOscillator();
        return nullptr;
}

void EnvelopeWidget::setPointEditingMode(bool b)
{
        drawArea->setPointEditingMode(b);
}

void EnvelopeWidget::enableBezierMode(bool b)
{
        GeonkickConfig().setBezierMode(b);
        drawArea->setBezierMode(b);
}
