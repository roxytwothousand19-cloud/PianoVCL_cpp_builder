#include <vcl.h>
#pragma hdrstop

#include "ScopeBridge.h"

#pragma package(smart_init)

__fastcall ScopeBridge::ScopeBridge()
	: TAutoObject()
{
}

__fastcall ScopeBridge::~ScopeBridge()
{
}

UnicodeString ScopeBridge::getPathData()
{
    UnicodeString path;

    const int points = 500;
    const double width = 1000.0;
    const double centerY = 100.0;
    const double amplitude = 80.0;

    for (int i = 0; i < points; ++i)
    {
        double x = (double)i / (points - 1) * width;

        // 2 volledige sinusgolven
        double y = centerY -
                   amplitude * std::sin(4.0 * M_PI * i / (points - 1));

        if (i == 0)
            path = "M " + FloatToStr(x) + " " + FloatToStr(y);
        else
            path += " L " + FloatToStr(x) + " " + FloatToStr(y);
    }

    return path;
}
