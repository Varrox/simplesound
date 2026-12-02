#include "media_controller.h"

using namespace godot;

void MediaController::_bind_methods() {

}

MediaController::MediaController() {}
MediaController::~MediaController() {}

void MediaController::_ready() {}

bool MediaController::get_muted() const {}
void MediaController::set_muted(bool p_muted) {}

Button* MediaController::get_play_button() const {}
void MediaController::set_play_button(Button* p_button) {}

Button* MediaController::get_next_button() const {}
void MediaController::set_next_button(Button* p_button) {}

Button* MediaController::get_back_button() const{}
void MediaController::set_back_button(Button* p_button) {}

Button* MediaController::get_loop_button() const{}
void MediaController::set_loop_button(Button* p_button) {}

Button* MediaController::get_shuffle_button() const{}
void MediaController::set_shuffle_button(Button* p_button) {}

Slider* MediaController::get_progress_slider() const{}
void MediaController::set_progress_slider(Slider* p_slider) {}

Slider* MediaController::get_volume_slider() const{}
void MediaController::set_volume_slider(Slider* p_slider) {}

Button* MediaController::get_mute_button() const{}
void MediaController::set_mute_button(Button* p_button) {}