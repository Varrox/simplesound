#pragma once

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/slider.hpp>

namespace godot {
    class MediaController : Control {
        GDCLASS(MediaController, Control);
    
    private:
        bool _muted;
        double _muted_volume;

        Button* _play_button;
        Button* _next_button;
        Button* _back_button;
        Button* _loop_button;
        Button* _shuffle_button;

        Slider* _progress_slider;

        Slider* _volume_slider;
        Button* _mute_button;
    protected:
        static void _bind_methods();
    public:
        MediaController();
        ~MediaController();

        void _ready() override;

        bool get_muted() const;
        void set_muted(bool p_muted);

        Button* get_play_button() const;
        void set_play_button(Button* p_button);

        Button* get_next_button() const;
        void set_next_button(Button* p_button);

        Button* get_back_button() const;
        void set_back_button(Button* p_button);

        Button* get_loop_button() const;
        void set_loop_button(Button* p_button);

        Button* get_shuffle_button() const;
        void set_shuffle_button(Button* p_button);

        Slider* get_progress_slider() const;
        void set_progress_slider(Slider* p_slider);

        Slider* get_volume_slider() const;
        void set_volume_slider(Slider* p_slider);

        Button* get_mute_button() const;
        void set_mute_button(Button* p_button);

        const float MINIMUM_VOLUME = -50.0f;
        const float MAXIUMUM_VOLUME = 0.0f;
        const float MUTED_VOLUME = -80.0f;
        const float VOLUME_STEP = 0.01f;
    };
};