#include "PluginEditor.h"

using namespace juce;

const Colour MixAuraLookAndFeel::accent { 0xff35b9ff };
const Colour MixAuraLookAndFeel::panel { 0xff121923 };
const Colour MixAuraLookAndFeel::background { 0xff070a0e };
const Colour MixAuraLookAndFeel::text { 0xffedf5fb };

MixAuraLookAndFeel::MixAuraLookAndFeel() {
    setColour(ComboBox::backgroundColourId, Colour(0xff0c1118));
    setColour(ComboBox::outlineColourId, Colour(0xff314456));
    setColour(ComboBox::textColourId, text);
    setColour(ComboBox::arrowColourId, text);
    setColour(PopupMenu::backgroundColourId, Colour(0xff0c1118));
    setColour(PopupMenu::highlightedBackgroundColourId, accent.withAlpha(0.35f));
    setColour(Slider::textBoxTextColourId, text);
    setColour(Slider::textBoxBackgroundColourId, Colour(0xff0c1118));
    setColour(Slider::textBoxOutlineColourId, Colour(0xff26313f));
    setColour(Label::textColourId, text);
    setColour(TextButton::buttonColourId, Colour(0xff121a24));
    setColour(TextButton::buttonOnColourId, accent.withAlpha(0.88f));
    setColour(TextButton::textColourOffId, text);
    setColour(TextButton::textColourOnId, Colours::white);
}

void MixAuraLookAndFeel::drawRotarySlider(Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, Slider&) {
    auto b = Rectangle<float>((float) x, (float) y, (float) w, (float) h).reduced(4.0f);
    const float r = jmin(b.getWidth(), b.getHeight()) * 0.5f;
    const auto c = b.getCentre();
    const float ang = a0 + pos * (a1 - a0);

    Path track, value;
    track.addCentredArc(c.x, c.y, r - 3, r - 3, 0, a0, a1, true);
    value.addCentredArc(c.x, c.y, r - 3, r - 3, 0, a0, ang, true);
    g.setColour(Colour(0xff03070b));
    g.fillEllipse(c.x - r - 2.0f, c.y - r + 3.0f, (r + 2.0f) * 2.0f, (r + 2.0f) * 2.0f);
    g.setColour(Colour(0xff26384a));
    g.strokePath(track, PathStrokeType(5.0f, PathStrokeType::curved, PathStrokeType::rounded));
    g.setColour(accent.withAlpha(0.22f));
    g.strokePath(value, PathStrokeType(10.0f, PathStrokeType::curved, PathStrokeType::rounded));
    g.setColour(accent);
    g.strokePath(value, PathStrokeType(3.0f, PathStrokeType::curved, PathStrokeType::rounded));

    const float kr = r * 0.64f;
    g.setColour(Colour(0xff020408).withAlpha(0.75f));
    g.fillEllipse(c.x - kr + 2.0f, c.y - kr + 4.0f, kr * 2.0f, kr * 2.0f);
    g.setGradientFill(ColourGradient(Colour(0xff6f8799), c.x - kr * 0.45f, c.y - kr,
                                     Colour(0xff253441), c.x + kr * 0.35f, c.y + kr * 0.35f, false));
    g.fillEllipse(c.x - kr, c.y - kr, kr * 2, kr * 2);
    g.setGradientFill(ColourGradient(Colour(0xff1a2631), c.x - kr, c.y - kr,
                                     Colour(0xff080b10), c.x + kr, c.y + kr, false));
    g.fillEllipse(c.x - kr * 0.78f, c.y - kr * 0.78f, kr * 1.56f, kr * 1.56f);
    g.setColour(Colour(0xff829ba9).withAlpha(0.72f));
    g.drawEllipse(c.x - kr, c.y - kr, kr * 2.0f, kr * 2.0f, 1.0f);
    g.setColour(accent.withAlpha(0.28f));
    g.drawEllipse(c.x - kr * 0.82f, c.y - kr * 0.82f, kr * 1.64f, kr * 1.64f, 0.8f);
    Path ptr;
    ptr.addRoundedRectangle(-1.8f, -kr + 5.0f, 3.6f, kr * 0.48f, 1.8f);
    g.setColour(accent);
    g.fillPath(ptr, AffineTransform::rotation(ang).translated(c.x, c.y));
}

void MixAuraLookAndFeel::drawComboBox(Graphics& g, int width, int height, bool,
                                      int, int, int, int, ComboBox&) {
    const auto r = Rectangle<float>(0.0f, 0.0f, (float) width, (float) height);
    g.setColour(Colour(0xff070b10));
    g.fillRoundedRectangle(r.reduced(1.0f), 5.0f);
    g.setColour(Colour(0xff314456));
    g.drawRoundedRectangle(r.reduced(1.0f), 5.0f, 1.0f);
    const float cx = r.getRight() - 14.0f, cy = r.getCentreY();
    Path arrow;
    arrow.addTriangle(cx - 4.0f, cy - 2.0f, cx + 4.0f, cy - 2.0f, cx, cy + 3.0f);
    g.setColour(accent);
    g.fillPath(arrow);
}

void MixAuraLookAndFeel::drawButtonBackground(Graphics& g, Button& b,
                                               const Colour&, bool highlighted, bool isDown) {
    const auto r = b.getLocalBounds().toFloat().reduced(1.0f);
    const bool on = b.getToggleState();
    const Colour base = on ? accent.withAlpha(isDown ? 0.95f : 0.82f)
                           : (highlighted ? Colour(0xff1b2a38) : Colour(0xff101720));
    g.setColour(Colour(0xff05080c).withAlpha(0.9f));
    g.fillRoundedRectangle(r.translated(0.0f, 2.0f), 6.0f);
    g.setGradientFill(ColourGradient(base.brighter(on ? 0.12f : 0.18f), r.getX(), r.getY(),
                                     base.darker(on ? 0.08f : 0.18f), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle(r, 6.0f);
    g.setColour(on ? accent.brighter(0.25f) : Colour(0xff344656));
    g.drawRoundedRectangle(r, 6.0f, on ? 1.2f : 0.8f);
}

void MixAuraLookAndFeel::drawButtonText(Graphics& g, TextButton& b,
                                        bool, bool) {
    g.setColour(b.getToggleState() ? Colours::white : text.withAlpha(b.isEnabled() ? 0.92f : 0.45f));
    g.setFont(Font(FontOptions(11.5f, Font::bold)));
    g.drawText(b.getButtonText(), b.getLocalBounds(), Justification::centred);
}

AutoTuneEditor::AutoTuneEditor(AutoTuneProcessor& p) : AudioProcessorEditor(p), proc(p) {
    setLookAndFeel(&lnf);
    setupCombo(key, ParamIDs::key, "Key");
    setupCombo(scale, ParamIDs::scale, "Scale");
    setupCombo(mode, ParamIDs::mode, "Mode");
    setupCombo(autoKey, ParamIDs::autoKey, "Auto-Key");
    setupKnob(retune, ParamIDs::retune, "Retune Speed");
    setupKnob(humanize, ParamIDs::humanize, "Humanize");
    setupKnob(flex, ParamIDs::flex, "Flex Tune");
    setupKnob(vibrato, ParamIDs::vibrato, "Natural Vibrato");
    setupKnob(tracking, ParamIDs::tracking, "Tracking");
    setupKnob(amount, ParamIDs::amount, "Amount");

    bypassBtn.setClickingTogglesState(true);
    addAndMakeVisible(bypassBtn);
    bypassAtt = std::make_unique<ButtonAtt>(proc.apvts, ParamIDs::bypass, bypassBtn);

    for (int i = 0; i < 12; ++i) {
        auto& b = noteBtns[(size_t) i];
        b.setButtonText(mixaura::kNoteNames[i]);
        b.setClickingTogglesState(true);
        b.setTooltip("Habilita/desabilita a nota como destino de correcao");
        addAndMakeVisible(b);
        noteAtts[(size_t) i] = std::make_unique<ButtonAtt>(proc.apvts, ParamIDs::note(i), b);
    }

    autoKeyBtn.setClickingTogglesState(true);
    autoKeyBtn.setTooltip("Auto-Key atual acompanha uma linha melodica predominante e estima tonalidade maior/menor; nao e um detector polifonico de acordes. Use uma entrada melodica limpa, sem bateria ou acordes sobrepostos. A deteccao exige evidencia suficiente e confirmacao antes de aplicar a correcao.");
    autoKeyBtn.onClick = [this] {
        auto* autoKeyParam = proc.apvts.getParameter(ParamIDs::autoKey);
        const int next = autoKeyBtn.getToggleState() ? 1 : 0;
        autoKeyParam->beginChangeGesture(); autoKeyParam->setValueNotifyingHost(autoKeyParam->convertTo0to1((float) next)); autoKeyParam->endChangeGesture();
        auto* confirmed = proc.apvts.getParameter(ParamIDs::scaleConfirmed);
        confirmed->beginChangeGesture(); confirmed->setValueNotifyingHost(0.0f); confirmed->endChangeGesture();
        confirmScaleBtn.setEnabled(false);
    };
    addAndMakeVisible(autoKeyBtn);
    confirmScaleBtn.onClick = [this] { proc.confirmDetectedScale(); };
    addAndMakeVisible(confirmScaleBtn);

    // Um unico botao alterna o mesmo plugin entre baixa latencia e qualidade maxima.
    liveBtn.setClickingTogglesState(true);
    liveBtn.setTooltip("MODO AO VIVO: menor latencia (24,9 ms). Notas abaixo de 80,5 Hz passam sem correcao. A troca e aplicada com o transporte parado e apos 100 ms de silencio na entrada; isso evita reiniciar o historico PSOLA durante uma frase. Clique novamente para QUALIDADE MAXIMA (34,9 ms).");
    liveBtn.onClick = [this] {
        const int nextQuality = liveBtn.getToggleState() ? 0 : 1;
        auto* q = proc.apvts.getParameter(ParamIDs::quality);
        q->beginChangeGesture();
        q->setValueNotifyingHost(q->convertTo0to1((float) nextQuality));
        q->endChangeGesture();
        liveBtn.setToggleState(nextQuality == 0, dontSendNotification);
    };
    liveBtn.setColour(TextButton::buttonOnColourId, MixAuraLookAndFeel::accent);
    addAndMakeVisible(liveBtn);
    modeHint.setText("UM BOTAO: AO VIVO = MENOR LATENCIA  |  DESLIGADO = QUALIDADE MAXIMA", dontSendNotification);
    modeHint.setJustificationType(Justification::centred);
    modeHint.setFont(Font(FontOptions(10.5f, Font::bold)));
    modeHint.setColour(Label::textColourId, MixAuraLookAndFeel::text.withAlpha(0.78f));
    addAndMakeVisible(modeHint);
    keyStatus.setJustificationType(Justification::centredLeft);
    keyStatus.setFont(Font(FontOptions(13.0f)));
    addAndMakeVisible(keyStatus);

    juce::String lastCategory;
    for (int i = 0; i < (int) mixaura::kPresets.size(); ++i) {
        const juce::String cat = mixaura::kPresets[(size_t) i].category;
        if (cat != lastCategory) { presetBox.addSectionHeading(cat == "Estilos" ? "Inspirados em estilos (nao oficiais)" : cat); lastCategory = cat; }
        presetBox.addItem(proc.getProgramName(i), i + 1);
    }
    presetBox.setSelectedId(proc.getCurrentProgram() + 1, dontSendNotification);
    presetBox.onChange = [this] { proc.setCurrentProgram(presetBox.getSelectedId() - 1); };
    licenseEmail.setTextToShowWhenEmpty("Seu Gmail", Colour(0xff7f8b99));
    licenseEmail.setInputRestrictions(254, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@._+-");
    licenseCode.setTextToShowWhenEmpty("Código de ativação fornecido pelo painel", Colour(0xff7f8b99));
    licenseCode.setInputRestrictions(80, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-");
    addAndMakeVisible(licenseEmail);
    addAndMakeVisible(licenseCode);
    addAndMakeVisible(requestLicenseBtn);
    addAndMakeVisible(activateLicenseBtn);
    licenseStatus.setText("Ative sua licença para liberar o processamento de áudio.", dontSendNotification);
    licenseStatus.setJustificationType(Justification::centred);
    licenseStatus.setColour(Label::textColourId, Colour(0xffdfe6ee));
    addAndMakeVisible(licenseStatus);
    requestLicenseBtn.onClick = [this] {
        juce::String message;
        const bool sent = proc.requestLicenseApproval(licenseEmail.getText(), message);
        licenseStatus.setText(message, dontSendNotification);
        if (sent) licenseCode.grabKeyboardFocus();
    };
    activateLicenseBtn.onClick = [this] {
        juce::String message;
        if (proc.activateLicense(licenseEmail.getText(), licenseCode.getText(), message)) {
            licenseTokenPresent = true;
            licenseCheckDone = true;
            licenseCheckTicks = 0;
            licenseStatus.setText(message, dontSendNotification);
            setProcessingUiVisible(true);
            repaint();
        } else licenseStatus.setText(message, dontSendNotification);
    };

    presetLabel.setText("Preset", dontSendNotification);
    presetLabel.setFont(Font(FontOptions(14.0f, Font::bold)));
    addAndMakeVisible(presetBox);
    addAndMakeVisible(presetLabel);

    inHist.fill(-1.0f);
    outHist.fill(-1.0f);
    setSize(900, 580);
    licenseTokenPresent = proc.hasStoredLicenseToken();
    setProcessingUiVisible(proc.isLicensed());
    startTimerHz(30);
}

AutoTuneEditor::~AutoTuneEditor() {
    stopTimer();
    if (licenseThread.joinable()) licenseThread.join();
    setLookAndFeel(nullptr);
}

void AutoTuneEditor::setProcessingUiVisible(bool visible) {
    juce::Component* components[] = { &key.box, &key.label, &scale.box, &scale.label,
        &mode.box, &mode.label, &autoKey.box, &autoKey.label, &retune.slider, &retune.label,
        &humanize.slider, &humanize.label, &flex.slider, &flex.label, &vibrato.slider, &vibrato.label,
        &tracking.slider, &tracking.label, &amount.slider, &amount.label, &bypassBtn, &autoKeyBtn,
        &confirmScaleBtn, &liveBtn, &modeHint, &keyStatus, &presetBox, &presetLabel };
    for (auto* component : components) component->setVisible(visible);
    for (auto& button : noteBtns) button.setVisible(visible);
    licenseEmail.setVisible(!visible);
    licenseCode.setVisible(!visible);
    requestLicenseBtn.setVisible(!visible);
    activateLicenseBtn.setVisible(!visible);
    licenseStatus.setVisible(!visible);
}

void AutoTuneEditor::setupKnob(Knob& k, const String& id, const String& name) {
    k.slider.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle(Slider::TextBoxBelow, false, 74, 20);
    k.label.setText(name, dontSendNotification);
    k.label.setJustificationType(Justification::centred);
    k.label.setFont(Font(FontOptions(14.0f, Font::bold)));
    addAndMakeVisible(k.slider);
    addAndMakeVisible(k.label);
    k.att = std::make_unique<SliderAtt>(proc.apvts, id, k.slider);
}

void AutoTuneEditor::setupCombo(Combo& c, const String& id, const String& name) {
    auto* param = dynamic_cast<AudioParameterChoice*>(proc.apvts.getParameter(id));
    c.box.addItemList(param->choices, 1);
    c.label.setText(name, dontSendNotification);
    c.label.setFont(Font(FontOptions(14.0f, Font::bold)));
    addAndMakeVisible(c.box);
    addAndMakeVisible(c.label);
    c.att = std::make_unique<ComboAtt>(proc.apvts, id, c.box);
}

void AutoTuneEditor::resized() {
    auto placeCombo = [](Combo& c, int x, int y, int w) {
        c.label.setBounds(x, y, w, 18);
        c.box.setBounds(x, y + 20, w, 26);
    };
    auto placeKnob = [](Knob& k, int x, int y) {
        k.label.setBounds(x - 10, y, 120, 18);
        k.slider.setBounds(x, y + 18, 100, 96);
    };
    placeCombo(key, 24, 140, 96);
    placeCombo(scale, 128, 140, 110);
    placeCombo(mode, 24, 196, 96);
    autoKeyBtn.setBounds(128, 196, 110, 26);
    confirmScaleBtn.setBounds(128, 226, 110, 26);
    modeHint.setBounds(18, 252, 226, 16);
    liveBtn.setBounds(24, 270, 212, 28);
    placeKnob(retune, 26, 308);
    placeKnob(humanize, 134, 308);

    placeKnob(flex, 660, 130);
    placeKnob(vibrato, 660, 248);
    placeKnob(tracking, 660, 366);
    placeKnob(amount, 548, 130);
    amount.slider.setVisible(true);

    dialArea = { 330.0f, 130.0f, 210.0f, 210.0f };
    graphArea = { 250.0f, 360.0f, 395.0f, 120.0f };
    meterArea = { 790.0f, 130.0f, 90.0f, 350.0f };

    presetLabel.setBounds(660, 14, 60, 26);
    presetBox.setBounds(720, 14, 166, 26);
    keyStatus.setBounds(24, 432, 214, 20);


    licenseEmail.setBounds(270, 220, 360, 34);
    licenseCode.setBounds(270, 264, 360, 34);
    requestLicenseBtn.setBounds(270, 310, 174, 36);
    activateLicenseBtn.setBounds(456, 310, 174, 36);
    licenseStatus.setBounds(210, 360, 480, 44);

    bypassBtn.setBounds(20, 512, 90, 34);
    const int noteW = 54, noteX = 124;
    for (int i = 0; i < 12; ++i) noteBtns[(size_t) i].setBounds(noteX + i * (noteW + 4), 512, noteW, 34);
}

void AutoTuneEditor::paint(Graphics& g) {
    g.setGradientFill(ColourGradient(Colour(0xff111923), 0, 0, MixAuraLookAndFeel::background, 0, (float) getHeight(), false));
    g.fillAll();

    // Cabecalho / marca
    g.setGradientFill(ColourGradient(Colour(0xff1b2733), 0, 0,
                                     Colour(0xff070a0e), (float) getWidth(), 112.0f, false));
    g.fillRect(0, 0, getWidth(), 112);
    g.setColour(Colour(0xff78cdfd).withAlpha(0.18f));
    g.fillRect(0, 0, getWidth(), 1);
    g.setColour(MixAuraLookAndFeel::accent.withAlpha(0.72f));
    g.fillRect(0, 111, getWidth(), 1);
    g.setColour(MixAuraLookAndFeel::text);
    g.setFont(Font(FontOptions(34.0f, Font::bold | Font::italic)));
    g.drawText("MixAura", 24, 18, 220, 40, Justification::left);
    g.setColour(MixAuraLookAndFeel::accent);
    g.setFont(Font(FontOptions(20.0f, Font::bold | Font::italic)));
    g.drawText("AudioLab", 110, 56, 140, 26, Justification::left);
    g.setColour(MixAuraLookAndFeel::text.withAlpha(0.8f));
    g.setFont(Font(FontOptions(15.0f)));
    g.drawText("SONIVEX AUDIO LABS", 300, 14, 300, 20, Justification::centred);
    g.setFont(Font(FontOptions(40.0f, Font::bold | Font::italic)));
    g.setColour(MixAuraLookAndFeel::text);
    g.drawText("Auto-Tune", 270, 32, 260, 46, Justification::right);
    g.setColour(MixAuraLookAndFeel::accent);
    g.drawText("007", 536, 32, 100, 46, Justification::left);
    g.setColour(MixAuraLookAndFeel::text.withAlpha(0.7f));
    g.setFont(Font(FontOptions(11.0f)));
    g.drawText("C O R R E C A O   D E   A F I N A C A O   P R O F I S S I O N A L", 230, 80, 440, 16, Justification::centred);

    // Paineis
    g.setColour(MixAuraLookAndFeel::panel);
    g.fillRoundedRectangle(14.0f, 128.0f, 234.0f, 364.0f, 8.0f);
    g.fillRoundedRectangle(782.0f, 124.0f, 104.0f, 368.0f, 8.0f);
    g.fillRoundedRectangle(10.0f, 502.0f, 880.0f, 54.0f, 8.0f);
    g.setColour(Colour(0xff526778).withAlpha(0.48f));
    g.drawRoundedRectangle(14.0f, 128.0f, 234.0f, 364.0f, 8.0f, 0.8f);
    g.drawRoundedRectangle(782.0f, 124.0f, 104.0f, 368.0f, 8.0f, 0.8f);
    g.drawRoundedRectangle(10.0f, 502.0f, 880.0f, 54.0f, 8.0f, 0.8f);

    drawTargetDial(g, dialArea);
    drawGraph(g, graphArea);
    drawMeters(g, meterArea);
    if (!proc.isLicensed()) {
        g.setColour(Colour(0xff080b10).withAlpha(0.97f));
        g.fillRoundedRectangle(150.0f, 150.0f, 600.0f, 300.0f, 14.0f);
        g.setColour(MixAuraLookAndFeel::accent);
        g.drawRoundedRectangle(150.0f, 150.0f, 600.0f, 300.0f, 14.0f, 1.5f);
        g.setColour(MixAuraLookAndFeel::text);
        g.setFont(Font(FontOptions(25.0f, Font::bold)));
        g.drawText("ATIVAÇÃO DO MIXAURA AUTO-TUNE", 180, 170, 540, 36, Justification::centred);
        g.setFont(Font(FontOptions(13.0f)));
        g.drawText("Solicite aprovação do seu Gmail ou informe seu código de ativação.", 180, 198, 540, 20, Justification::centred);
        g.setColour(Colour(0xfff2b84b));
        g.drawText("O processamento de áudio fica bloqueado até a licença ser validada.", 180, 414, 540, 18, Justification::centred);
    }
}

void AutoTuneEditor::drawTargetDial(Graphics& g, Rectangle<float> a) {
    const auto& t = proc.engine.telemetry;
    const auto c = a.getCentre();
    const float r = a.getWidth() * 0.5f;
    const bool voiced = t.voiced.load();
    const float target = t.targetMidi.load();
    const float cents = voiced && target >= 0 ? (t.inputMidi.load() - target) * 100.0f : 0.0f;

    g.setColour(Colour(0xff02050a).withAlpha(0.88f));
    g.fillEllipse(a.expanded(5.0f));
    g.setGradientFill(ColourGradient(Colour(0xff566a78), a.getX(), a.getY(),
                                     Colour(0xff080c11), a.getRight(), a.getBottom(), true));
    g.fillEllipse(a);
    g.setColour(Colour(0xff8db0c4).withAlpha(0.55f));
    g.drawEllipse(a.reduced(2), 1.2f);
    g.setColour(Colour(0xff050910));
    g.fillEllipse(a.reduced(9.0f));
    g.setGradientFill(ColourGradient(Colour(0xff183041), a.getCentreX(), a.getY() + 12.0f,
                                     Colour(0xff06090e), a.getCentreX(), a.getBottom() - 12.0f, false));
    g.fillEllipse(a.reduced(13.0f));

    // Chama circular interna: contida no mostrador, atras das marcas e textos.
    // A animacao e continua, lenta e deterministica; nao usa imagens ou alocacoes por frame.
    drawCircularFlameOverlay(g, a);

    // Escala de desvio: -50 .. +50 cents
    const float a0 = -2.4f, a1 = 2.4f;
    for (int i = 0; i <= 40; ++i) {
        const float ang = a0 + (a1 - a0) * i / 40.0f;
        const float v = -50.0f + i * 2.5f;
        const bool lit = voiced && ((cents >= 0 && v >= 0 && v <= cents) || (cents < 0 && v <= 0 && v >= cents));
        g.setColour(lit ? MixAuraLookAndFeel::accent : Colour(0xff1c2733));
        Line<float> tick(c.getPointOnCircumference(r - 22, ang), c.getPointOnCircumference(r - 8, ang));
        g.drawLine(tick, i == 20 ? 3.0f : 2.0f);
    }

    String name = "--";
    if (target >= 0) name = String(mixaura::kNoteNames[((int) target) % 12]).upToFirstOccurrenceOf("/", false, false) + String((int) target / 12 - 1);
    g.setColour(target >= 0 ? MixAuraLookAndFeel::accent : MixAuraLookAndFeel::text.withAlpha(0.3f));
    g.setFont(Font(FontOptions(52.0f, Font::bold)));
    g.drawText(name, a.withSizeKeepingCentre(r * 1.6f, 60.0f).translated(0, -8), Justification::centred);
    g.setColour(MixAuraLookAndFeel::text.withAlpha(0.8f));
    g.setFont(Font(FontOptions(14.0f)));
    g.drawText(voiced ? String(cents, 1) + " cents" : "Target", a.withSizeKeepingCentre(r, 20.0f).translated(0, 36), Justification::centred);
    if (voiced) {
        const float in = t.inputMidi.load();
        const int n = (int) std::lround(in);
        const String detected = String(mixaura::kNoteNames[((n % 12) + 12) % 12]).upToFirstOccurrenceOf("/", false, false) + String(n / 12 - 1);
        g.setColour(MixAuraLookAndFeel::text.withAlpha(0.55f));
        g.setFont(Font(FontOptions(12.0f)));
        g.drawText("Detectada: " + detected + "  ->  Corrigida", a.withSizeKeepingCentre(r * 1.6f, 16.0f).translated(0, 58), Justification::centred);
    }
}

void AutoTuneEditor::drawCircularFlameOverlay(Graphics& g, Rectangle<float> a) {
    const auto centre = a.getCentre();
    const float radius = a.getWidth() * 0.405f;
    const double seconds = Time::getMillisecondCounterHiRes() * 0.001;
    const float phase = (float) seconds * 0.62f; // movimento lento, continuo e atualizado a 60 Hz

    Graphics::ScopedSaveState state(g);
    g.reduceClipRegion(a.toNearestInt());

    // Halo interno azul discreto, sem invadir a area central de leitura da nota.
    g.setColour(MixAuraLookAndFeel::accent.withAlpha(0.055f));
    g.drawEllipse(centre.x - radius - 5.0f, centre.y - radius - 5.0f,
                  (radius + 5.0f) * 2.0f, (radius + 5.0f) * 2.0f, 7.0f);

    // Tres contornos organicos sobrepostos. As ondas combinadas evitam pulsacao mecanica.
    const int samples = 144;
    for (int layer = 0; layer < 3; ++layer) {
        Path flame;
        const float layerPhase = phase * (0.88f + 0.11f * (float) layer) + (float) layer * 1.73f;
        const float baseRadius = radius + (float) layer * 2.0f;
        const float amplitude = 2.2f + (float) layer * 1.25f;
        for (int i = 0; i <= samples; ++i) {
            const float u = (float) i / (float) samples;
            const float angle = MathConstants<float>::twoPi * u;
            const float drift = angle - layerPhase;
            // Harmônicos com velocidades distintas: evitam repetição regular de um aro senoidal.
            const float broad = std::sin(drift * 5.0f + 0.42f * std::sin(drift * 2.0f - layerPhase * 0.21f));
            const float tongues = std::sin(drift * 11.0f + 0.72f * std::sin(drift * 3.0f + layerPhase * 0.31f));
            const float fine = std::sin(drift * 19.0f - 0.63f * std::sin(drift * 7.0f - layerPhase * 0.17f));
            const float slow = std::sin(drift * 2.0f - layerPhase * 0.43f);
            const float asymmetry = std::sin(angle * 1.7f + layerPhase * 0.13f);
            const float height = amplitude * (0.48f + 0.23f * broad + 0.16f * tongues
                                                + 0.08f * fine + 0.05f * slow + 0.035f * asymmetry);
            const float r = baseRadius + height;
            const auto point = centre.getPointOnCircumference(r, angle);
            if (i == 0) flame.startNewSubPath(point); else flame.lineTo(point);
        }
        const Colour colours[] = { Colour(0xff8edcff), Colour(0xff35b9ff), Colour(0xff167eb3) };
        const float alpha[] = { 0.14f, 0.10f, 0.07f };
        g.setColour(colours[layer].withAlpha(alpha[layer]));
        g.strokePath(flame, PathStrokeType(layer == 0 ? 1.35f : 1.8f,
                                           PathStrokeType::curved, PathStrokeType::rounded));
    }

    // Pequenos reflexos voltados para dentro, com movimento suave ao longo do aro.
    for (int i = 0; i < 36; ++i) {
        const float baseAngle = MathConstants<float>::twoPi * (float) i / 36.0f;
        const float angle = baseAngle + phase * 0.22f;
        const float modulation = 0.5f + 0.5f * std::sin(baseAngle * 5.0f - phase * 0.73f)
                                      * std::sin(baseAngle * 3.0f + phase * 0.29f);
        const float length = 2.0f + 3.2f * modulation;
        const auto root = centre.getPointOnCircumference(radius - 1.0f, angle);
        const auto tip = centre.getPointOnCircumference(radius - length, angle + 0.012f * std::sin(phase + i));
        g.setColour(MixAuraLookAndFeel::accent.withAlpha(0.055f + 0.045f * modulation));
        g.drawLine(root.x, root.y, tip.x, tip.y, 1.15f);
    }
}

void AutoTuneEditor::drawGraph(Graphics& g, Rectangle<float> a) {
    g.setGradientFill(ColourGradient(Colour(0xff111923), a.getX(), a.getY(),
                                     Colour(0xff05080c), a.getX(), a.getBottom(), false));
    g.fillRoundedRectangle(a, 6.0f);
    g.setColour(Colour(0xff405466).withAlpha(0.55f));
    g.drawRoundedRectangle(a.reduced(0.5f), 6.0f, 0.8f);
    g.setColour(Colour(0xff8edcff).withAlpha(0.16f));
    g.drawHorizontalLine((int) a.getY() + 1, a.getX() + 7.0f, a.getRight() - 7.0f);

    float centre = 0.0f;
    int count = 0;
    for (float v : outHist) if (v > 0) { centre += v; ++count; }
    if (count == 0) {
        g.setColour(Colour(0xff17212c));
        for (int i = 0; i <= 6; ++i) {
            const float y = a.getY() + a.getHeight() * (float) i / 6.0f;
            g.drawHorizontalLine((int) y, a.getX(), a.getRight());
        }
        g.setColour(MixAuraLookAndFeel::text.withAlpha(0.48f));
        g.setFont(Font(FontOptions(11.0f)));
        g.drawText("DETETOR DE NOTAS  |  aguardando sinal", a.reduced(8).removeFromTop(16), Justification::left);
        return;
    }
    centre /= (float) count;
    const float range = 6.0f; // +-6 semitons
    auto yFor = [&](float m) { return jlimit(a.getY(), a.getBottom(), a.getCentreY() - (m - centre) / range * a.getHeight() * 0.5f); };

    g.setColour(Colour(0xff17212c).withAlpha(0.9f));
    for (int semitone = -5; semitone <= 5; ++semitone)
        g.drawHorizontalLine((int) yFor(std::round(centre) + semitone), a.getX(), a.getRight());

    auto drawLine = [&](const std::array<float, kHistory>& h, Colour col, float th) {
        Path path;
        bool started = false;
        for (int i = 0; i < kHistory; ++i) {
            const float v = h[(size_t) ((histPos + i) % kHistory)];
            const float x = a.getX() + a.getWidth() * i / (float) (kHistory - 1);
            if (v <= 0) { started = false; continue; }
            if (!started) { path.startNewSubPath(x, yFor(v)); started = true; }
            else path.lineTo(x, yFor(v));
        }
        g.setColour(col.withAlpha(0.18f));
        g.strokePath(path, PathStrokeType(th * 3.2f, PathStrokeType::curved, PathStrokeType::rounded));
        g.setColour(col);
        g.strokePath(path, PathStrokeType(th, PathStrokeType::curved, PathStrokeType::rounded));
    };
    drawLine(inHist, Colour(0xff8b98a7), 1.35f);
    drawLine(outHist, MixAuraLookAndFeel::accent, 2.15f);
    g.setColour(MixAuraLookAndFeel::text.withAlpha(0.72f));
    g.setFont(Font(FontOptions(11.0f)));
    g.drawText("CINZA: VOZ ORIGINAL     AZUL: AFINAÇÃO CORRIGIDA", a.reduced(7).removeFromTop(15), Justification::left);
}

void AutoTuneEditor::drawMeters(Graphics& g, Rectangle<float> a) {
    // Medicao em dBFS: 0 dBFS e o teto digital; acima disso e sobrecarga real,
    // nao uma escala visual arbitraria. Os valores recebidos sao picos lineares.
    auto toDb = [](float v) {
        return v > 1.0e-6f ? 20.0f * std::log10(v) : -120.0f;
    };
    auto bar = [&](Rectangle<float> r, float level, const String& label) {
        const float db = toDb(level);
        const float norm = jlimit(0.0f, 1.0f, (db + 60.0f) / 60.0f);
        const bool over = level > 1.0f;
        g.setColour(Colour(0xff080d13));
        g.fillRoundedRectangle(r, 2.0f);
        auto fill = r.withTop(r.getBottom() - r.getHeight() * norm);
        g.setColour(over ? Colour(0xffff3b30) : (db > -6.0f ? Colour(0xffffb347) : MixAuraLookAndFeel::accent));
        g.fillRect(fill);
        for (int seg = 0; seg < 30; ++seg) {
            const float y = r.getY() + r.getHeight() * seg / 30.0f;
            if (y > fill.getY() && y < r.getBottom()) {
                g.setColour(Colour(0xff070a0e).withAlpha(seg % 5 == 0 ? 0.72f : 0.42f));
                g.drawHorizontalLine((int) y, r.getX(), r.getRight());
            }
        }

        // Marcador de 0 dBFS: a barra nao esconde que um pico passou do teto.
        const float zeroY = r.getY() + r.getHeight() * (1.0f - 1.0f);
        g.setColour(Colour(0xffff5a52).withAlpha(0.9f));
        g.drawHorizontalLine((int) zeroY, r.getX() - 2.0f, r.getRight() + 2.0f);

        g.setColour(MixAuraLookAndFeel::text.withAlpha(0.86f));
        g.setFont(Font(FontOptions(10.5f, Font::bold)));
        g.drawText(label, r.withY(r.getBottom() + 2.0f).withHeight(13.0f), Justification::centred);
        g.setFont(Font(FontOptions(9.5f)));
        g.setColour(over ? Colour(0xffff5a52) : MixAuraLookAndFeel::text.withAlpha(0.72f));
        const String value = level <= 1.0e-6f ? String("-inf dBFS")
                                              : String(db, 1) + " dBFS";
        g.drawText(value, r.withY(r.getBottom() + 15.0f).withHeight(12.0f), Justification::centred);
        if (over) {
            g.setColour(Colour(0xffff3b30));
            g.fillEllipse(r.getCentreX() - 2.5f, r.getY() - 7.0f, 5.0f, 5.0f);
        }
    };

    auto area = a.withTrimmedBottom(30.0f);
    auto inRect = area.removeFromLeft(30.0f).reduced(3.0f, 0.0f);
    area.removeFromLeft(7.0f);
    auto outRect = area.removeFromLeft(30.0f).reduced(3.0f, 0.0f);
    bar(inRect, meterIn, "IN");
    bar(outRect, meterOut, "OUT");

    g.setColour(MixAuraLookAndFeel::text.withAlpha(0.52f));
    g.setFont(Font(FontOptions(9.0f)));
    for (int db : { 0, -12, -24, -36, -48, -60 }) {
        const float norm = (float) (db + 60) / 60.0f;
        const float y = a.getY() + (a.getHeight() - 30.0f) * (1.0f - norm);
        g.drawText(String(db), (int) outRect.getRight() + 5, (int) y - 5, 28, 10, Justification::left);
    }
}

void AutoTuneEditor::timerCallback() {
    if (licenseCheckFinished.exchange(false)) {
        std::string message;
        {
            const std::lock_guard<std::mutex> lock(licenseMessageMutex);
            message = licenseMessage;
        }
        licenseCheckDone = true;
        licenseCheckTicks = 0;
        setProcessingUiVisible(proc.isLicensed());
        licenseStatus.setText(juce::String::fromUTF8(message.c_str()), dontSendNotification);
    }

    if (licenseTokenPresent && (!licenseCheckDone || ++licenseCheckTicks >= 1800)
        && !licenseCheckRunning.exchange(true)) {
        if (licenseThread.joinable()) licenseThread.join();
        licenseThread = std::thread([this] {
            juce::String message;
            proc.validateStoredLicense(message);
            {
                const std::lock_guard<std::mutex> lock(licenseMessageMutex);
                licenseMessage = message.toStdString();
            }
            licenseCheckFinished.store(true);
            licenseCheckRunning.store(false);
        });
    }

    if (!proc.isLicensed()) { repaint(); return; }
    const int requestedQuality = (int) proc.apvts.getRawParameterValue(ParamIDs::quality)->load();
    const int activeQuality = proc.getActiveQuality();
    const bool modePending = requestedQuality != activeQuality;
    liveBtn.setToggleState(requestedQuality == 0, dontSendNotification);
    const double latencyMs = proc.getReportedLatencySamples() * 1000.0 / juce::jmax(1.0, proc.getSampleRate());
    liveBtn.setButtonText(requestedQuality == 0 ? "MODO AO VIVO" : "ATIVAR MODO AO VIVO");
    if (modePending)
        modeHint.setText("MODO PENDENTE — PARE O TRANSPORTE E AGUARDE 100 MS DE SILENCIO PARA APLICAR", dontSendNotification);
    else
        modeHint.setText(activeQuality == 0
            ? "AO VIVO ATIVO  |  LATENCIA REPORTADA: " + juce::String(latencyMs, 2) + " ms"
            : "QUALIDADE MAXIMA  |  LATENCIA REPORTADA: " + juce::String(latencyMs, 2) + " ms",
            dontSendNotification);
    const auto& t = proc.engine.telemetry;
    const bool voiced = t.voiced.load();
    inHist[(size_t) histPos] = voiced ? t.inputMidi.load() : -1.0f;
    outHist[(size_t) histPos] = voiced ? t.outputMidi.load() : -1.0f;
    histPos = (histPos + 1) % kHistory;
    meterIn = jmax(t.inLevel.load(), meterIn * 0.85f);
    meterOut = jmax(t.outLevel.load(), meterOut * 0.85f);

    // Destaca as notas que estao realmente ativas (escala x notas habilitadas x Auto-Key).
    const int mask = t.activeMask.load();
    if (mask != lastMask) {
        lastMask = mask;
        for (int i = 0; i < 12; ++i)
            noteBtns[(size_t) i].setColour(TextButton::buttonOnColourId,
                ((mask >> i) & 1) ? MixAuraLookAndFeel::accent : MixAuraLookAndFeel::accent.withAlpha(0.3f));
    }

    const int autoMode = (int) proc.apvts.getRawParameterValue(ParamIDs::autoKey)->load();
    autoKeyBtn.setToggleState(autoMode != 0, dontSendNotification);
    String status;
    if (autoMode == 0) status = "Auto-Key desligado — selecione Key/Scale manualmente";
    else if (t.keyConfirmed.load()) {
        const int detectedKey = t.detectedKey.load();
        const int detectedScale = t.detectedMinor.load() ? 2 : 1;
        if (detectedKey != lastSyncedKey || detectedScale != lastSyncedScale) {
            if (proc.syncDetectedKeySelection()) {
                lastSyncedKey = detectedKey; lastSyncedScale = detectedScale;
                auto* confirmed = proc.apvts.getParameter(ParamIDs::scaleConfirmed);
                confirmed->beginChangeGesture(); confirmed->setValueNotifyingHost(0.0f); confirmed->endChangeGesture();
            }
        }
        const bool confirmed = proc.apvts.getRawParameterValue(ParamIDs::scaleConfirmed)->load() > 0.5f;
        status = String("Detectado: ") + mixaura::kNoteNames[detectedKey] + (t.detectedMinor.load() ? " menor" : " maior")
               + (confirmed ? "  |  Escala confirmada" : "  |  confirme a escala");
        confirmScaleBtn.setEnabled(!confirmed);
    } else {
        status = "Analisando linha melodica... " + String(t.keyEvidence.load(), 1) + " s de evidencia";
        confirmScaleBtn.setEnabled(false);
    }
    keyStatus.setText(status, dontSendNotification);
    if (autoMode == 0) confirmScaleBtn.setEnabled(false);

    if (proc.getCurrentProgram() != lastPreset) {
        lastPreset = proc.getCurrentProgram();
        presetBox.setSelectedId(lastPreset + 1, dontSendNotification);
    }

    repaint(dialArea.toNearestInt().expanded(4));
    repaint(graphArea.toNearestInt().expanded(4));
    repaint(meterArea.toNearestInt().expanded(4));
}
