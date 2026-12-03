#include "audio_slider.h"

#include <godot_cpp/classes/audio_server.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void AudioSlider::_bind_methods() {
    ADD_SIGNAL(MethodInfo("muted"));
    ADD_SIGNAL(MethodInfo("unmuted"));
}

AudioSlider::AudioSlider() {
    set_min(MINIMUM_VOLUME);
    set_max(MAXIUMUM_VOLUME);
    set_step(VOLUME_STEP);

    connect("drag_started", callable_mp(this, &AudioSlider::unmute));
    connect("value_changed", callable_mp(this, &AudioSlider::set_volume));
}

AudioSlider::~AudioSlider() {

}

bool AudioSlider::is_muted() const {
    return _muted;
}

Button* AudioSlider::get_mute_button() const {
    return _mute_button;
}

void AudioSlider::set_mute_button(Button* p_button) {
    _mute_button = p_button;
}

void AudioSlider::mute() {
    _muted = true;

    set_value(MINIMUM_VOLUME);

    AudioServer::get_singleton()->set_bus_volume_db(0, MUTED_VOLUME);
    AudioServer::get_singleton()->set_bus_mute(0, true);

    _update_mute_button_icon();
}

void AudioSlider::unmute() {
    _muted = false;

    set_value(_muted_volume);

    AudioServer::get_singleton()->set_bus_volume_db(0, (float)_muted_volume);
    AudioServer::get_singleton()->set_bus_mute(0, false);

    _update_mute_button_icon();
}

void AudioSlider::toggle_mute() {
    if (_muted) {
        unmute();
    }
    else {
        mute();
    }
}

void AudioSlider::set_volume(double p_value) {
    if(p_value <= MINIMUM_VOLUME) {
        mute();
    }
    else if(_muted) {
        unmute();
    }
    else {
        AudioServer::get_singleton()->set_bus_volume_db(0, p_value);
        set_value(p_value);

        _muted_volume = Math::max(get_value(), MINIMUM_VOLUME + 1.0);
    }
}