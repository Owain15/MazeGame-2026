
#include "object.h"

namespace SeraphimEngine
{

	Object::Object()
	{};

    Object::Object(Rect rect, Color color)
        : m_Rect(rect), m_Color(color)
    {
    }


}

