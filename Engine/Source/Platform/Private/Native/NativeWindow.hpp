#pragma once

#include "../../Public/NativeWindowHandle.hpp"

// dont forget
// if i add SDL i will have to create a separate fucntion for each platform


struct GLFWwindow;

NativeWindowHandle GetNativeWindowHandle(GLFWwindow* window);