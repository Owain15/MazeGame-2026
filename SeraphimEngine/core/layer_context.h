
#pragma once

#include "renderer_structs.h"

namespace SeraphimEngine
{
    struct LayerContext
    {
        Camera2D& Camera;

        struct
        {

            float Width;
            float Height;
       
        } Viewport;
    };


}

