#pragma once

#include "Core/RefCounted.hpp"

struct RHIBuffer {};
struct RHITexture {};

template<class T>
class RHIResource : public RefCount
{

};