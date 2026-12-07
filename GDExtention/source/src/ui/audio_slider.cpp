#include "audio_slider.h"

#include <godot_cpp/classes/audio_server.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;

void AudioSlider::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_muted"), &AudioSlider::get_muted);
    ClassDB::bind_method(D_METHOD("set_muted", "p_muted"), &AudioSlider::set_muted);

    ClassDB::bind_method(D_METHOD("get_mute_button"), &AudioSlider::get_mute_button);
    ClassDB::bind_method(D_METHOD("set_mute_button", "p_button"), &AudioSlider::set_mute_button);

    ClassDB::bind_method(D_METHOD("mute"), &AudioSlider::mute);
    ClassDB::bind_method(D_METHOD("unmute"), &AudioSlider::unmute);
    ClassDB::bind_method(D_METHOD("toggle_mute"), &AudioSlider::toggle_mute);

    ClassDB::bind_method(D_METHOD("get_volume"), &AudioSlider::get_volume);
    ClassDB::bind_method(D_METHOD("set_volume", "p_value"), &AudioSlider::set_volume);

    ADD_SIGNAL(MethodInfo("muted"));
    ADD_SIGNAL(MethodInfo("unmuted"));

    ADD_SIGNAL(MethodInfo("volume_changed", PropertyInfo(Variant::FLOAT, "new_volume")));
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

void AudioSlider::_update_muted_volume() {
    _muted_volume = Math::max(get_value(), MINIMUM_VOLUME + 1.0);
}

bool AudioSlider::get_muted() const {
    return _muted;
}

void AudioSlider::set_muted(bool p_muted) {
    if (_muted == p_muted) return;
    else if (!_muted) {
        _update_muted_volume();
    }

    _muted = p_muted;

    float volume = p_muted ? MUTED_VOLUME : (float)_muted_volume;
    
    set_value(volume);

    AudioServer::get_singleton()->set_bus_volume_db(0, volume);
    AudioServer::get_singleton()->set_bus_mute(0, p_muted);

    _update_mute_button_icon();

    emit_signal(p_muted ? "muted" : "unmuted");
    emit_signal("volume_changed", get_value());
}

Button* AudioSlider::get_mute_button() const {
    return _mute_button;
}

void AudioSlider::set_mute_button(Button* p_button) {
    _mute_button = p_button;
}

void AudioSlider::mute() {
    set_muted(true);
}

void AudioSlider::unmute() {
    set_muted(false);
}

void AudioSlider::toggle_mute() {
    set_muted(!_muted);
}

float AudioSlider::get_volume() const {
    return _muted ? MUTED_VOLUME : get_value();
}

void AudioSlider::set_volume(double p_value) {
    if(p_value <= MINIMUM_VOLUME) {
        mute();
        return;
    }
    else if(_muted) {
        unmute();
    }
    
    AudioServer::get_singleton()->set_bus_volume_db(0, p_value);
    set_value(p_value);

    _update_muted_volume();

    emit_signal("volume_changed", p_value);
}