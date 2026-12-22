#pragma once
#include "Colors.h"
#include <juce_audio_processors/juce_audio_processors.h>

class OutGainLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override
    {
        juce::ignoreUnused (slider);

        CustomColors cc;
        const auto trackColour = cc.Get ("element1", true);
        const auto accentColour = cc.Get ("control1", true);

        const auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (6.0f);
        const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        const auto centre = bounds.getCentre();
        const float toAngle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        const float arcThickness = 5.0f;
        const float arcRadius = radius - arcThickness * 0.5f;

        // Background arc
        juce::Path bgArc;
        bgArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
        g.setColour (trackColour.withAlpha (0.55f));
        g.strokePath (bgArc, juce::PathStrokeType (arcThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Active value arc
        if (sliderPosProportional > 0.0f)
        {
            juce::Path valueArc;
            valueArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, toAngle, true);
            g.setColour (accentColour);
            g.strokePath (valueArc, juce::PathStrokeType (arcThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        // Inner knob body
        const float bodyRadius = arcRadius - arcThickness - 4.0f;
        if (bodyRadius > 4.0f)
        {
            const auto bodyBounds = juce::Rectangle<float> (bodyRadius * 2.0f, bodyRadius * 2.0f).withCentre (centre);
            g.setColour (juce::Colour (0xff15171c));
            g.fillEllipse (bodyBounds);

            g.setColour (juce::Colours::white.withAlpha (0.14f));
            g.drawEllipse (bodyBounds, 1.0f);

            // Pointer indicator
            juce::Path pointer;
            const float pointerLength = bodyRadius * 0.65f;
            const float pointerThickness = 3.0f;
            pointer.addRoundedRectangle (-pointerThickness * 0.5f, -bodyRadius + 4.0f, pointerThickness, pointerLength, 1.5f);
            pointer.applyTransform (juce::AffineTransform::rotation (toAngle).translated (centre.x, centre.y));

            g.setColour (accentColour);
            g.fillPath (pointer);
        }

        // Bottom label
        g.setColour (juce::Colour (0xff15171c).withAlpha (0.75f));
        g.setFont (juce::FontOptions (10.0f).withStyle ("Bold"));
        g.drawText ("OUTPUT",
                    juce::Rectangle<float> (bounds.getX(), centre.y + radius * 0.75f, bounds.getWidth(), 14.0f),
                    juce::Justification::centred,
                    false);
    }
};

class OutGainKnob : public juce::Component
{
public:
    OutGainKnob (juce::AudioProcessorValueTreeState& apvts)
        : attach (apvts, "outGain", knob)
    {
        knob.setLookAndFeel (&lnf);
        knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        knob.setPopupDisplayEnabled (true, false, nullptr);

        knob.textFromValueFunction = [] (double v) {
            return "+ " + juce::String ((float) v, 2) + " DB Out gain";
        };
        knob.valueFromTextFunction = [] (const juce::String& t) {
            return t.getDoubleValue();
        };

        addAndMakeVisible (knob);
    }

    ~OutGainKnob() override
    {
        knob.setLookAndFeel (nullptr);
    }

    void resized() override { knob.setBounds (getLocalBounds()); }

    float getGain() const { return (float) knob.getValue(); }

private:
    OutGainLookAndFeel lnf;
    juce::Slider knob;
    juce::AudioProcessorValueTreeState::SliderAttachment attach;
};