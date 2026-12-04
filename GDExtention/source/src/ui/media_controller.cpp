#include "media_controller.h"

using namespace godot;

void MediaController::_bind_methods() {
    ADD_SIGNAL(MethodInfo("back_pressed"));
    ADD_SIGNAL(MethodInfo("next_pressed"));

    ADD_SIGNAL(MethodInfo("shuffle_changed", PropertyInfo(Variant::BOOL, "shuffle")));
    ADD_SIGNAL(MethodInfo("loop_changed", PropertyInfo(Variant::BOOL, "loop")));
    
    ADD_SIGNAL(MethodInfo("play_pressed"));
    ADD_SIGNAL(MethodInfo("pause_pressed"));
    
    ADD_SIGNAL(MethodInfo("playing_state_changed", PropertyInfo(Variant::BOOL, "playing")));

    ADD_SIGNAL(MethodInfo("progress_changed", PropertyInfo(Variant::FLOAT, "progress")));
}

MediaController::MediaController() {
}

MediaController::~MediaController() {}

void MediaController::_ready() {
    if (_play_button != nullptr) {
        _play_button->connect("button_up", callable_mp(this, &MediaController::toggle_playing_state));
    }

    if (_back_button != nullptr) {
        _back_button->connect("button_up", callable_mp(this, &MediaController::back));
    }

    if (_next_button != nullptr) {
        _next_button->connect("button_up", callable_mp(this, &MediaController::next));
    }
}

void MediaController::_process(double p_delta) {

}

void MediaController::play() {
    set_playing(true);
}

void MediaController::pause() {
    set_playing(false);
}

void MediaController::toggle_playing_state() {
    set_playing(!_playing);
}

bool MediaController::get_playing() const {
    return _playing;
}

void MediaController::set_playing(bool p_playing) {
    if (_playing == p_playing) return;

    _playing = p_playing;
    emit_signal(_playing ? "play_pressed" : "pause_pressed");
    emit_signal("playing_state_changed", _playing);
}

void MediaController::back() {
    emit_signal("back_pressed");
}

void MediaController::next() {
    emit_signal("next_pressed");
}

void MediaController::toggle_shuffle() {
    set_shuffled(!_shuffle);
}

bool MediaController::get_shuffled() const {
    return _shuffle;
}

void MediaController::set_shuffled(bool p_shuffled) {
    if(_shuffle == p_shuffled) return;

    _shuffle = p_shuffled;

    emit_signal("shuffle_changed", _shuffle);
}

void MediaController::toggle_loop() {
    set_loop(!_loop);
}

bool MediaController::get_loop() const {
    return _loop;
}

void MediaController::set_loop(bool p_loop) {
    if(_loop == p_loop) return;

    _loop = p_loop;

    emit_signal("loop_changed", _loop);
}

float MediaController::get_time() const {
    return _time;
}

void MediaController::set_time(float p_time) {
    if(_time == p_time) return;

    _time = p_time;

    if (_progress_slider != nullptr) {
        _progress_slider->set_value_no_signal(_time);
    }

    emit_signal("progress_changed", p_time);
}

float MediaController::get_total_time() const {
    return _total_time;
}

void MediaController::set_total_time(float p_total_time) {
    if(_total_time == p_total_time) return;

    _total_time = p_total_time;

    if (_progress_slider != nullptr) {
        _progress_slider->set_max(_total_time);
    }
}

Button* MediaController::get_play_button() const {
    return _play_button;
}

void MediaController::set_play_button(Button* p_button) {
    _play_button = p_button;
}

Button* MediaController::get_back_button() const {
    return _back_button;
}

void MediaController::set_back_button(Button* p_button) {
    _back_button = p_button;
}

Button* MediaController::get_next_button() const {
    return _next_button;
}

void MediaController::set_next_button(Button* p_button) {
    _next_button = p_button;
}

Button* MediaController::get_loop_button() const {
    return _loop_button;
}

void MediaController::set_loop_button(Button* p_button) {
    _loop_button = p_button;
}

Button* MediaController::get_shuffle_button() const {
    return _shuffle_button;
}

void MediaController::set_shuffle_button(Button* p_button) {
    _shuffle_button = p_button;
}

HSlider* MediaController::get_progress_slider() const {
    return _progress_slider;
}

void MediaController::set_progress_slider(HSlider* p_slider) {
    _progress_slider = p_slider;
}