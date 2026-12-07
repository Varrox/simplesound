#pragma once

#include <godot_cpp/classes/h_slider.hpp>
#include <godot_cpp/classes/button.hpp>

namespace godot {
    class AudioSlider : public HSlider {
        GDCLASS(AudioSlider, HSlider);

    private:
        bool _muted;
        double _muted_volume;

        Button* _mute_button;

        void _update_muted_volume();
        void _update_mute_button_icon();
    protected:
        static void _bind_methods();
    public:
        AudioSlider();
        ~AudioSlider();

        bool get_muted() const;
        void set_muted(bool p_muted);

        Button* get_mute_button() const;
        void set_mute_button(Button* p_button);

        void mute();
        void unmute();
        void toggle_mute();

        float get_volume() const;
        void set_volume(double p_value);

        const float MAXIUMUM_VOLUME = 0.0f;
        const float MINIMUM_VOLUME = -50.0f;
        const float MUTED_VOLUME = -80.0f;

        const float VOLUME_STEP = 0.01f;
    };
};