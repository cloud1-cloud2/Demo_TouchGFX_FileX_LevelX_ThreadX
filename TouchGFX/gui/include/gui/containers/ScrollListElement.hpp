#ifndef SCROLLLISTELEMENT_HPP
#define SCROLLLISTELEMENT_HPP

#include "touchgfx/Unicode.hpp"
#include <gui_generated/containers/ScrollListElementBase.hpp>
#include <touchgfx/Color.hpp>

class ScrollListElement : public ScrollListElementBase
{
public:
    ScrollListElement();
    virtual ~ScrollListElement() {}

    virtual void initialize();
    void setText(Unicode::UnicodeChar *text);
    void setHighlight(bool highlight)
    {
        if (highlight)
        {
            textArea.setColor(touchgfx::Color::getColorFromRGB(255,136,0)); //橙色
        }
        else
        {
            textArea.setColor(touchgfx::Color::getColorFromRGB(0,204,255)); //蓝色
        }
    }
protected:
};

#endif // SCROLLLISTELEMENT_HPP
