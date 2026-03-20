#include <gui/containers/ScrollListElement.hpp>

ScrollListElement::ScrollListElement()
{

}

void ScrollListElement::initialize()
{
    ScrollListElementBase::initialize();
}

void ScrollListElement::setText(Unicode::UnicodeChar *text)
{
    Unicode::snprintf(textAreaBuffer, TEXTAREA_SIZE, "%s", text);
    textArea.invalidate();
}