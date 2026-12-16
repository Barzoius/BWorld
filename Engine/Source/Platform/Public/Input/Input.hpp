#pragma once

#include "Keyboard.hpp"
#include "Mouse.hpp"

class Input
{
public:
    virtual ~Input() = default;

    virtual Keyboard& get_keyboard()         = 0;
    virtual Mouse&    get_mouse()            = 0;
    virtual void      update()               = 0;
    virtual Key       translate_key(int key) = 0;
};