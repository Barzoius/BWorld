#pragma once

enum class WindowSystem
{
    Win32,
    X11,
    Wayland
};

struct NativeWindowHandle
{
    WindowSystem system;

    union
    {
        struct
        {
            void* hwnd;
        } win32;

        struct
        {
            void* display;
            unsigned long window;
        } x11;

        struct
        {
            void* display;
            void* surface;
        } wayland;
    };
};