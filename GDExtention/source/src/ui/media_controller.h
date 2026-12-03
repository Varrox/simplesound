#pragma once

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/slider.hpp>

namespace godot {
    class MediaController : Control {
        GDCLASS(MediaController, Control);
    
    private:
        Button* _play_button;
        
        Button* _next_button;
        Button* _back_button;

        Button* _loop_button;
        Button* _shuffle_button;

        Slider* _progress_slider;
    protected:
        static void _bind_methods();
    public:
        MediaController();
        ~MediaController();

        void _ready() override;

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
    };
};