#include "media_controller.h"

using namespace godot;

void MediaController::_bind_methods() {
    ClassDB::bind_method(D_METHOD("play"), &MediaController::play);
    ClassDB::bind_method(D_METHOD("pause"), &MediaController::pause);

    ClassDB::bind_method(D_METHOD("toggle_playing_state"), &MediaController::toggle_playing_state);

    ClassDB::bind_method(D_METHOD("get_playing"), &MediaController::get_playing);
    ClassDB::bind_method(D_METHOD("set_playing", "p_playing"), &MediaController::set_playing);
    
    ClassDB::bind_method(D_METHOD("back"), &MediaController::back);
    ClassDB::bind_method(D_METHOD("next"), &MediaController::next);

    ClassDB::bind_method(D_METHOD("toggle_shuffle"), &MediaController::toggle_shuffle);

    ClassDB::bind_method(D_METHOD("get_shuffled"), &MediaController::get_shuffled);
    ClassDB::bind_method(D_METHOD("set_shuffled", "p_shuffled"), &MediaController::set_shuffled);
    
    ClassDB::bind_method(D_METHOD("toggle_loop"), &MediaController::toggle_loop);
    
    ClassDB::bind_method(D_METHOD("get_loop"), &MediaController::get_loop);
    ClassDB::bind_method(D_METHOD("set_loop", "p_loop"), &MediaController::set_loop);
    
    ClassDB::bind_method(D_METHOD("get_time"), &MediaController::get_time);
    ClassDB::bind_method(D_METHOD("set_time", "p_time"), &MediaController::set_time);
    
    ClassDB::bind_method(D_METHOD("get_total_time"), &MediaController::get_total_time);
    ClassDB::bind_method(D_METHOD("set_total_time", "p_total_time"), &MediaController::set_total_time);
    
    ClassDB::bind_method(D_METHOD("get_play_button"), &MediaController::get_play_button);
    ClassDB::bind_method(D_METHOD("set_play_button", "p_button"), &MediaController::set_play_button);
    
    ClassDB::bind_method(D_METHOD("get_back_button"), &MediaController::get_back_button);
    ClassDB::bind_method(D_METHOD("set_back_button", "p_button"), &MediaController::set_back_button);
    
    ClassDB::bind_method(D_METHOD("get_next_button"), &MediaController::get_next_button);
    ClassDB::bind_method(D_METHOD("set_next_button", "p_button"), &MediaController::set_next_button);
    
    ClassDB::bind_method(D_METHOD("get_loop_button"), &MediaController::get_loop_button);
    ClassDB::bind_method(D_METHOD("set_loop_button", "p_button"), &MediaController::set_loop_button);
    
    ClassDB::bind_method(D_METHOD("get_shuffle_button"), &MediaController::get_shuffle_button);
    ClassDB::bind_method(D_METHOD("set_shuffle_button", "p_button"), &MediaController::set_shuffle_button);
    
    ClassDB::bind_method(D_METHOD("get_progress_slider"), &MediaController::get_progress_slider);
    ClassDB::bind_method(D_METHOD("set_progress_slider", "p_slider"), &MediaController::set_progress_slider);    

    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "play_button", PROPERTY_HINT_RESOURCE_TYPE, Button::get_class_static()), "get_play_button", "set_play_button");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "back_button", PROPERTY_HINT_RESOURCE_TYPE, Button::get_class_static()), "get_back_button", "set_back_button");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "next_button", PROPERTY_HINT_RESOURCE_TYPE, Button::get_class_static()), "get_next_button", "set_next_button");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "loop_button", PROPERTY_HINT_RESOURCE_TYPE, Button::get_class_static()), "get_loop_button", "set_loop_button");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "shuffle_button", PROPERTY_HINT_RESOURCE_TYPE, Button::get_class_static()), "get_shuffle_button", "set_shuffle_button");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "progress_slider", PROPERTY_HINT_RESOURCE_TYPE, HSlider::get_class_static()), "get_progress_slider", "set_progress_slider");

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