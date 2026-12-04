#pragma once

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/h_slider.hpp>

namespace godot {
    class MediaController : Control {
        GDCLASS(MediaController, Control);
    
    private:
        bool _playing;

        bool _shuffle;
        bool _loop;

        float _time;
        float _total_time;

        Button* _play_button;

        Button* _back_button;
        Button* _next_button;

        Button* _loop_button;
        Button* _shuffle_button;

        HSlider* _progress_slider;
    protected:
        static void _bind_methods();
    public:
        MediaController();
        ~MediaController();

        void _ready() override;
        void _process(double p_delta) override;

        void play();
        void pause();

        void toggle_playing_state();

        bool get_playing() const;
        void set_playing(bool p_playing);

        void back();
        void next();

        void toggle_shuffle();

        bool get_shuffled() const;
        void set_shuffled(bool p_shuffled);

        void toggle_loop();

        bool get_loop() const;
        void set_loop(bool p_loop);

        float get_time() const;
        void set_time(float p_time);

        float get_total_time() const;
        void set_total_time(float p_total_time);

        Button* get_play_button() const;
        void set_play_button(Button* p_button);
        
        Button* get_back_button() const;
        void set_back_button(Button* p_button);

        Button* get_next_button() const;
        void set_next_button(Button* p_button);

        Button* get_loop_button() const;
        void set_loop_button(Button* p_button);

        Button* get_shuffle_button() const;
        void set_shuffle_button(Button* p_button);

        HSlider* get_progress_slider() const;
        void set_progress_slider(HSlider* p_slider);
    };
};