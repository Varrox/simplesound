#include "media_controller.h"

using namespace godot;

void MediaController::_bind_methods() {
    ADD_SIGNAL(MethodInfo("back"));
    ADD_SIGNAL(MethodInfo("next"));

    ADD_SIGNAL(MethodInfo("shuffle_changed", PropertyInfo(Variant::BOOL, "shuffle")));
    ADD_SIGNAL(MethodInfo("loop_changed", PropertyInfo(Variant::BOOL, "loop")));

    ADD_SIGNAL(MethodInfo("playing_changed", PropertyInfo(Variant::BOOL, "playing")));

    ADD_SIGNAL(MethodInfo("progress_changed", PropertyInfo(Variant::FLOAT, "progress")));
}

MediaController::MediaController() {
}

MediaController::~MediaController() {}

void MediaController::_ready() {}

Button* MediaController::get_play_button() const {
    return _play_button;
}

void MediaController::set_play_button(Button* p_button) {
    _play_button = p_button;
}

Button* MediaController::get_next_button() const {
    return _next_button;
}

void MediaController::set_next_button(Button* p_button) {
    _next_button = p_button;
}

Button* MediaController::get_back_button() const {
    return _back_button;
}

void MediaController::set_back_button(Button* p_button) {
    _back_button = p_button;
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

Slider* MediaController::get_progress_slider() const {
    return _progress_slider;
}

void MediaController::set_progress_slider(Slider* p_slider) {
    _progress_slider = p_slider;
}