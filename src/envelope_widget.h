/**
 * File name: envelope_widget.h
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

#ifndef GEONKICK_ENVELOPE_WIDGET_H
#define GEONKICK_ENVELOPE_WIDGET_H

#include "geonkick_widget.h"
#include "DspProxy.h"
#include "envelope.h"

class RkContainer;
class EnvelopeWidgetDrawingArea;
class GeonkickButton;
class GeonkickModel;
class OscillatorModel;
class RkLabel;

class EnvelopeWidget : public GeonkickWidget
{
public:
        explicit EnvelopeWidget(GeonkickWidget *parent, GeonkickModel *model);
        ~EnvelopeWidget();
        void hideEnvelope(bool b);
        void showEnvelope(Envelope::Category category = Envelope::Category::InstrumentGlobal,
                          Envelope::Type type = Envelope::Type::Amplitude);
        void updateGui();
        RK_DECL_ACT(envelopeTypeSelected,
                    envelopeTypeSelected(Envelope::Type type),
                    RK_ARG_TYPE(Envelope::Type),
                    RK_ARG_VAL(type));
        OscillatorModel* getCurrentOscillator() const;
        void setPointEditingMode(bool b = true);

protected:
        Envelope* getEnvelope(Envelope::Category category);
        void updateInstrumentWaveform(std::shared_ptr<RkImage> waveformImage);
        void createLeftButtomMenu();
        void createRightButtomMenu();
        void createBezierModeControls(GeonkickWidget* widget, RkContainer *container);
#ifndef GEONKICK_BASIC_VERSION
        void createLayersControls(GeonkickWidget* widget,
                                  RkContainer *container);
#endif // GEONKICK_BASIC_VERSION
        void createSnapModeControls(GeonkickWidget* widget, RkContainer *container);
        void createGridModeControls(GeonkickWidget* widget, RkContainer *container);
        void createZoomInfoLabel();
        void createPointInfoLabel();
        void enableBezierMode(bool b = true);

private:
        void onGridModeChanged(bool tempoMode);
        void onSnapModeChanged(bool enabled);
        void onTempoChanged(double tempo);
        void updateGridModeControls();

        std::unordered_map<int, std::unique_ptr<Envelope>> envelopes;
        EnvelopeWidgetDrawingArea *drawArea;
        GeonkickButton *bezierModeButton;
        GeonkickButton *snapModeButton;
        GeonkickButton *gridModeButton;
        RkLabel *envelopePathLabel;
        GeonkickModel *geonkickModel;
        DspProxy *dspProxy;
        const std::vector<OscillatorModel*>& oscillators;
};

#endif
